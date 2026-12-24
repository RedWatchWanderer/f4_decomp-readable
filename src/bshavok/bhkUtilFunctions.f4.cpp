// Functions of bshavok/bhkUtilFunctions in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141d8c620
namespace ns_bhkUtilFunctions_UpdateBodyVelocities {
// A 3x3 rotation stored as three rows of four floats.  src: modding community (NiMatrix3)
class NiMatrix3 {
public:
    NiMatrix3& operator=(const NiMatrix3& other)
    {
        for (int i = 0; i < 3; ++i) {
            float w = other.entry[i][3];
            float z = other.entry[i][2];
            float y = other.entry[i][1];
            float x = other.entry[i][0];
            entry[i][0] = x;
            entry[i][1] = y;
            entry[i][2] = z;
            entry[i][3] = w;
        }
        return *this;
    }

    float entry[3][4];
};

// Rotation, translation and scale.  src: modding community (NiTransform)
class NiTransform {
public:
    NiTransform() : scale(1.0f) {}
    NiTransform& operator=(const NiTransform& other)
    {
        rotate = other.rotate;
        translate.x = other.translate.x;
        translate.y = other.translate.y;
        translate.z = other.translate.z;
        scale = other.scale;
        return *this;
    }

    NiMatrix3 rotate;
    NiPoint3 translate;
    float scale;
};

void NiTransform_MakeIdentity(NiTransform* transform);

// The scene object; its world transform sits at 0x70.  src: modding community (NiAVObject::world)
class Unknown_Node {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    NiTransform world;
};

class Unknown {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    Unknown_Node* node;
};

class Unknown_Data;
void hknpBSWorld_unmarkForRead(Unknown_Data* data);
void hknpBSWorld_unmarkForWrite(Unknown_Data* data);

// Owns a data block until it is released; the state picks how it is released (2: nothing held).
class Unknown_Holder {
public:
    Unknown_Holder(Unknown_Holder* other) : data(nullptr), state(2)
    {
        if (other && other->data) {
            data = other->data;
            state = other->state;
            other->data = nullptr;
            other->state = 2;
        }
    }
    ~Unknown_Holder()
    {
        if (data) {
            if (state == 0) {
                hknpBSWorld_unmarkForRead(data);
            } else {
                hknpBSWorld_unmarkForWrite(data);
            }
        }
    }

    Unknown_Data* data;
    int state;
};

void TraverseScenegraphUpdateBodyVelocities_NiAVObject_NiTransform_bhkAutoWorldMark(Unknown* object, NiTransform* transform, Unknown_Holder* holder);

// Hands the object, its node's world transform (identity without a node) and the held data on.
void bhkUtilFunctions_UpdateBodyVelocities(Unknown* object, Unknown_Holder* source)
{
    Unknown_Holder holder(source);
    NiTransform transform;
    if (object && object->node) {
        transform = object->node->world;
    } else {
        NiTransform_MakeIdentity(&transform);
    }
    TraverseScenegraphUpdateBodyVelocities_NiAVObject_NiTransform_bhkAutoWorldMark(object, &transform, &holder);
}
}   // namespace ns_bhkUtilFunctions_UpdateBodyVelocities

// @f4 0x141d8c7c0
#pragma push_macro("g_vectorfConstants")
namespace ns_bhkUtilFunctions_CanAddToCombinedShape {
#define g_vectorfConstants g_vectorfConstants_2

struct hknpShapeCollector;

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
    virtual int calcSize() const;
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    virtual void vf0d();
    virtual void vf0e();
    virtual void vf0f();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual int getNextShapeKeys(hknpShapeKey* keysOut, int maxKeys, hknpShapeKey previousKey, hknpShapeKeyIteratorState* state) const;
    virtual int getLeafShapes(const hknpShapeKey* keys, int numKeys, hknpShapeCollector* collector) const;

    hkUint16 m_flags;
    hkReal m_convexRadius;
    hkUlong m_userData;
    void* m_properties;
};

class hknpConvexShape : public hknpShape {
public:
    virtual int calcSize() const;
};

class hknpScaledConvexShapeBase : public hknpShape {
public:
    char m_padding[8];
    const hknpConvexShape* m_childShape;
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
    __forceinline void getAllInstanceIds(hkArray<hknpShapeInstanceId>& instanceIdsOut) const {
        const int capacity = getCapacity();
        instanceIdsOut.reserve(capacity);
        for (int i = 0; i < capacity; ++i) {
            if (isAllocated(hknpShapeInstanceId(i))) {
                instanceIdsOut.pushBackUnchecked(hknpShapeInstanceId(i));
            }
        }
    }
    const hknpShape* getInstanceShape(hknpShapeInstanceId id) const { return m_instances[id.value()].m_shape; }
    hkUint32 m_shapeTagCodecInfo;
    hkAabb m_aabb;
    hkVector4f m_boundingSphere;
    hkArray<hknpShapeInstance> m_instances;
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

    hknpShapeCollector(hknpTriangleShape* prototype) : m_triangleShapePrototype(prototype), m_numShapeTags(0) {}

    __forceinline void reset(const hkTransformf& transform, int numShapes) {
        m_shapeOut = 0;
        m_parentShape = 0;
        m_shapeKeyPath.reset();
        m_transformOut = transform;
        m_scaleOut = hkVector4f::getConstant<HK_QUADREAL_1>();
        m_numShapeTags = 0;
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
        }
        m_shapeTagOut = m_shapeTags[index];
    }

    __forceinline const hknpShape* getShape(int index) {
        if (!m_shapeOut) {
            prepareShape(index);
        }
        return m_shapeOut;
    }

    hkTransformf m_transformOut;
    hkVector4f m_scaleOut;
    hkUint32 m_flags;
    const hknpShape* m_shapeOut;
    hkUint16 m_shapeTagOut;
    hknpTriangleShape* m_triangleShapePrototype;
    const hknpShape* m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    char m_shapeTagPath[0x100];
    int m_numShapeTags;
    hkVector4f m_vertices[40];
    hkUint16 m_shapeTags[10];
    hkUint16 m_trianglesFlags[10];
    hkReal m_convexRadius;
};

struct hknpShapeCollectorWithInplaceTriangle : hknpShapeCollector {
    hknpShapeCollectorWithInplaceTriangle()
        : hknpShapeCollector(reinterpret_cast<hknpTriangleShape*>(&m_inplaceTriangle)), m_inplaceTriangle(0.01f) {}
    char m_leafData[0xc50 - 0x440];
    hknpInplaceTriangleShape m_inplaceTriangle;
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


namespace bhkUtilFunctions {
bool CanAddToCombinedShape(const hknpShape* apShape);
}

// src: PC_PDB_2019 0x141d8c7c0
bool bhkUtilFunctions::CanAddToCombinedShape(const hknpShape* apShape)
{
    bool bResult = true;
    if (apShape) {
        switch (apShape->getType()) {
        case 5: {
            hknpShapeKey shapeKey = 0xffffffff;
            for (int more = apShape->getNextShapeKeys(&shapeKey, 1, 0xffffffff, &hknpShapeKeyIteratorState());
                 more && shapeKey != 0xffffffff && bResult;
                 more = apShape->getNextShapeKeys(&shapeKey, 1, shapeKey, &hknpShapeKeyIteratorState())) {
                hknpShapeCollectorWithInplaceTriangle collector;
                collector.reset(hkTransformf::getIdentity(), 10);
                apShape->getLeafShapes(&shapeKey, 1, &collector);
                bResult = CanAddToCombinedShape(collector.getShape(0));
            }
            break;
        }
        case 7:
        case 8: {
            hkLocalArray<hknpShapeInstanceId> instanceIds(16);
            const hknpCompoundShape* compound = static_cast<const hknpCompoundShape*>(apShape);
            compound->getAllInstanceIds(instanceIds);
            for (int i = 0; i < instanceIds.getSize() && bResult; ++i) {
                bResult = CanAddToCombinedShape(compound->getInstanceShape(instanceIds[i]));
            }
            break;
        }
        case 11:
            bResult = CanAddToCombinedShape(static_cast<const hknpScaledConvexShapeBase*>(apShape)->m_childShape);
            break;
        case 0:
        case 2:
        case 3:
        case 4:
            bResult = apShape->calcSize() <= 0x800;
            break;
        case 1:
            bResult = static_cast<const hknpConvexShape*>(apShape)->hknpConvexShape::calcSize() <= 0x800;
            break;
        }
    }
    return bResult;
}
}   // namespace ns_bhkUtilFunctions_CanAddToCombinedShape
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141d8dca0
namespace ns_bhkUtilFunctions_AttachCollisionObjects {
template <class T> class hkLocalArray : public hkArray<T> {
public:
  __forceinline hkLocalArray(int capacity) {
    m_initialCapacity = capacity;
    this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
    this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
    m_localMemory = this->m_data;
  }
  __forceinline ~hkLocalArray() {
    if (m_localMemory == this->m_data) {
      this->m_size = 0;
    }
    hkDeallocateStack(m_localMemory, m_initialCapacity);
  }

  T *m_localMemory;
  int m_initialCapacity;
};

struct BSTObjectArenaScrapAllocBase {
  void *heap;
  BSTObjectArenaScrapAllocBase();
};
struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {
  void *Allocate(unsigned) const;
};

template <class T, class Alloc, unsigned N>
class BSTObjectArena : public Alloc {
public:
  struct Page {
    T entries[N];
    Page *next;
  };
  struct iterator {
    T *cur;
    Page *page;
    iterator() {}
    iterator(const iterator &it) : cur(it.cur), page(it.page) {}
    iterator(T *c, Page *p) : cur(c), page(p) {}
    bool operator!=(const iterator &o) const { return cur != o.cur; }
    T &operator*() const { return *cur; }
    void operator++() {
      ++cur;
      if (cur >= page->entries + N) {
        page = page->next;
        if (page)
          cur = page->entries;
      }
    }
  };
  Page *head, **tailLink, *tail, *freePages;
  T *write, *read;
  unsigned count;
  BSTObjectArena()
      : head(0), tailLink(&head), tail(0), freePages(0), write(0), read(0),
        count(0) {}
  ~BSTObjectArena();
  T *EndCursor() {
    T *e = write;
    if (tail && e >= tail->entries + N) {
      Page *n = tail->next;
      if (n)
        e = n->entries;
    }
    return e;
  }
  iterator end() { return iterator(EndCursor(), 0); }
  iterator begin() {
    return read == write ? iterator(EndCursor(), 0)
                         : iterator(head ? read : 0, head);
  }
};
struct hknpBodyId
    : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdBaseDiscriminant> {};
typedef hkHandle<unsigned, 0x7fffffff, struct hknpConstraintIdDiscriminant>
    hknpConstraintId;
class hknpThreadSafetyCheck {
public:
  template <int Mode> struct Accessor;
  void acquireReadAccess();
  void releaseReadAccess();
};
template <int Mode> struct hknpThreadSafetyCheck::Accessor {
  hknpThreadSafetyCheck &m_owner;
  Accessor(hknpThreadSafetyCheck &owner) : m_owner(owner) {
    m_owner.acquireReadAccess();
  }
  ~Accessor() { m_owner.releaseReadAccess(); }
};
class hkpConstraintData : public hkReferencedObject {
public:
  virtual int getType() const;
};
class hknpConstraint {
public:
  hknpBodyId m_bodyIdA, m_bodyIdB;
  hkpConstraintData *m_data;
  hknpConstraintId m_id;
  unsigned short m_immediateId;
  unsigned char m_flags, m_type;
  void *m_atoms;
  unsigned short m_sizeOfAtoms, m_sizeOfSchemas;
  unsigned char m_numSolverResults, m_numSolverElemTemps;
  unsigned short m_runtimeSize;
  void *m_runtime;
  hkUlong m_userData;
};

class hknpConstraintManager {
public:
  class Iterator {
  public:
    hknpConstraint *buffer;
    unsigned endIndex;
    hknpConstraintId id;
    Iterator(const hknpConstraintManager &) throw();
    const hknpConstraint &getConstraint() const { return buffer[id.value()]; }
    void next() {
      while (++id.m_value < endIndex)
        if (buffer[id.value()].m_bodyIdA.value() != 0x7fffffff)
          return;
      id.m_value = 0x7fffffff;
    }
  };
};
class hknpBSWorld {
public:
  struct Body {
    char properties[0x68];
    unsigned motionId;
    char dynamics[0x24];
  };
  hknpConstraintManager::Iterator getConstraintIterator() {
    hknpThreadSafetyCheck::Accessor<0> guard(m_threadSafetyCheck);
    return hknpConstraintManager::Iterator(m_constraintManager);
  }
  const Body &getBody(hknpBodyId id) {
    hknpThreadSafetyCheck::Accessor<0> guard(m_threadSafetyCheck);
    return bodies[(int)id.value()];
  }
  char worldHeader[0x20];
  Body *bodies;
  char bodyAndMotionManagers[0xf8];
  hknpConstraintManager m_constraintManager;
  char worldSystems[0x690 - 0x121];
  hknpThreadSafetyCheck m_threadSafetyCheck;
};
class NiAVObject;
class bhkNPCollisionObject {
public:
  hknpBodyId GetBodyId() const throw();
};
typedef BSTObjectArena<bhkNPCollisionObject *, BSTObjectArenaScrapAlloc, 32>
    CollisionArena;
struct CollectObjects {
  CollisionArena *arena;
  explicit CollectObjects(CollisionArena *a) : arena(a) {}
};
extern void BSVisit_TraverseScenegraphNPCollision_lambda_9472f4b7(NiAVObject *, const CollectObjects &) throw();
extern hknpBSWorld *bhkNPCollisionObject_AccessWorld(const bhkNPCollisionObject *) throw();
extern bool bhkNPCollisionObject_IsAddedToWorld(const bhkNPCollisionObject *) throw();
extern void hknpWorld_disableConstraint(hknpBSWorld *, unsigned) throw();
extern void hknpBSWorld_attachBodies(hknpBSWorld *, hknpBodyId, const hknpBodyId *, int, int) throw();
extern float bhkNPCollisionObject_GetMass(const bhkNPCollisionObject *) throw();
extern void hknpWorld_rebuildMotionMassProperties(hknpBSWorld *, unsigned, int) throw();
extern void hknpBSWorld_setBodyMass(hknpBSWorld *, hknpBodyId, float) throw();
namespace bhkUtilFunctions {
namespace AttachCollisionObjectsMassMode {
enum Enum { RebuildMass, CombinedMass, KeepMass };
}
// src: PC_PDB_2019 0x141d8dca0
void AttachCollisionObjects(
    NiAVObject *apObject,
    AttachCollisionObjectsMassMode::Enum aeAttachCollisionObjectsMassMode) {
  CollisionArena collisionObjectsA;
  BSVisit_TraverseScenegraphNPCollision_lambda_9472f4b7(apObject, CollectObjects(&collisionObjectsA));
  if (collisionObjectsA.count > 1) {
    hknpBSWorld *world = bhkNPCollisionObject_AccessWorld(*collisionObjectsA.begin());
    float totalMass = 0.0f;
    hkLocalArray<hknpBodyId> bodiesToAttach(collisionObjectsA.count);
    for (auto object = collisionObjectsA.begin(), end = collisionObjectsA.end();
         object != end; ++object)
      if (bhkNPCollisionObject_IsAddedToWorld(*object)) {
        bodiesToAttach.pushBack((*object)->GetBodyId());
        totalMass += bhkNPCollisionObject_GetMass(*object);
      }
    if (bodiesToAttach.getSize() > 1) {
      hknpConstraintManager::Iterator it = world->getConstraintIterator();
      for (; it.id.value() != 0x7fffffff; it.next()) {
        if (bodiesToAttach.indexOf(it.getConstraint().m_bodyIdA) != -1 &&
            bodiesToAttach.indexOf(it.getConstraint().m_bodyIdB) != -1)
          hknpWorld_disableConstraint(world, it.id.value());
      }
      hknpBSWorld_attachBodies(world, bodiesToAttach[0], bodiesToAttach.begin() + 1,
                    bodiesToAttach.getSize() - 1, 2);
      if (aeAttachCollisionObjectsMassMode != AttachCollisionObjectsMassMode::KeepMass) {
        const hknpBSWorld::Body &body = world->getBody(bodiesToAttach[0]);
        hknpWorld_rebuildMotionMassProperties(world, body.motionId, 0);
        if (aeAttachCollisionObjectsMassMode == AttachCollisionObjectsMassMode::CombinedMass)
          hknpBSWorld_setBodyMass(world, bodiesToAttach[0], totalMass);
      }
    }
  }
}
}
}   // namespace ns_bhkUtilFunctions_AttachCollisionObjects

// @f4 0x141d8e160
namespace ns_bhkUtilFunctions_DetachCollisionObjects {
template <class T> class hkLocalArray : public hkArray<T> {
public:
  __forceinline hkLocalArray(int capacity) {
    m_initialCapacity = capacity;
    this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
    this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
    m_localMemory = this->m_data;
  }
  __forceinline ~hkLocalArray() {
    if (m_localMemory == this->m_data) {
      this->m_size = 0;
    }
    hkDeallocateStack(m_localMemory, m_initialCapacity);
  }

  T *m_localMemory;
  int m_initialCapacity;
};

struct BSTObjectArenaScrapAllocBase {
  void *heap;
  BSTObjectArenaScrapAllocBase();
};
struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {
  void *Allocate(unsigned) const;
};

template <class T, class Alloc, unsigned N>
class BSTObjectArena : public Alloc {
public:
  struct Page {
    T entries[N];
    Page *next;
  };
  struct iterator {
    T *cur;
    Page *page;
    iterator() {}
    iterator(const iterator &it) : cur(it.cur), page(it.page) {}
    iterator(T *c, Page *p) : cur(c), page(p) {}
    bool operator!=(const iterator &o) const { return cur != o.cur; }
    T &operator*() const { return *cur; }
    void operator++() {
      ++cur;
      if (cur >= page->entries + N) {
        page = page->next;
        if (page)
          cur = page->entries;
      }
    }
  };
  Page *head, **tailLink, *tail, *freePages;
  T *write, *read;
  unsigned count;
  BSTObjectArena()
      : head(0), tailLink(&head), tail(0), freePages(0), write(0), read(0),
        count(0) {}
  ~BSTObjectArena();
  T *EndCursor() {
    T *e = write;
    if (tail && e >= tail->entries + N) {
      Page *n = tail->next;
      if (n)
        e = n->entries;
    }
    return e;
  }
  iterator end() { return iterator(EndCursor(), 0); }
  iterator begin() {
    return read == write ? iterator(EndCursor(), 0)
                         : iterator(head ? read : 0, head);
  }
};
struct hknpBodyId
    : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdBaseDiscriminant> {};
typedef hkHandle<unsigned, 0x7fffffff, struct hknpConstraintIdDiscriminant>
    hknpConstraintId;
class hknpThreadSafetyCheck {
public:
  template <int Mode> struct Accessor;
  void acquireReadAccess();
  void releaseReadAccess();
};
template <int Mode> struct hknpThreadSafetyCheck::Accessor {
  hknpThreadSafetyCheck &m_owner;
  Accessor(hknpThreadSafetyCheck &owner) : m_owner(owner) {
    m_owner.acquireReadAccess();
  }
  ~Accessor() { m_owner.releaseReadAccess(); }
};
class hkpConstraintData : public hkReferencedObject {
public:
  virtual int getType() const;
};
class hknpConstraint {
public:
  hknpBodyId m_bodyIdA, m_bodyIdB;
  hkpConstraintData *m_data;
  hknpConstraintId m_id;
  unsigned short m_immediateId;
  unsigned char m_flags, m_type;
  void *m_atoms;
  unsigned short m_sizeOfAtoms, m_sizeOfSchemas;
  unsigned char m_numSolverResults, m_numSolverElemTemps;
  unsigned short m_runtimeSize;
  void *m_runtime;
  hkUlong m_userData;
};

class hknpConstraintManager {
public:
  class Iterator {
  public:
    hknpConstraint *buffer;
    unsigned endIndex;
    hknpConstraintId id;
    Iterator(const hknpConstraintManager &) throw();
    const hknpConstraint &getConstraint() const { return buffer[id.value()]; }
    void next() {
      while (++id.m_value < endIndex)
        if (buffer[id.value()].m_bodyIdA.value() != 0x7fffffff)
          return;
      id.m_value = 0x7fffffff;
    }
  };
};
class hknpBSWorld {
public:
  char bodyAndMotionManagers[0x120];
  hknpConstraintManager m_constraintManager;
  char worldSystems[0x690 - 0x121];
  hknpThreadSafetyCheck m_threadSafetyCheck;
};
class NiAVObject;
class bhkNPCollisionObject {
public:
  hknpBodyId GetBodyId() const throw();
};
typedef BSTObjectArena<bhkNPCollisionObject *, BSTObjectArenaScrapAlloc, 32>
    CollisionArena;
struct CollectObjects {
  CollisionArena *arena;
  explicit CollectObjects(CollisionArena *a) : arena(a) {}
};
extern void BSVisit_TraverseScenegraphNPCollision_lambda_9472f4b7(NiAVObject *, const CollectObjects &) throw();
extern hknpBSWorld *bhkNPCollisionObject_AccessWorld(const bhkNPCollisionObject *) throw();
extern bool bhkNPCollisionObject_IsAddedToWorld(const bhkNPCollisionObject *) throw();
extern void hknpWorld_enableConstraint(hknpBSWorld *, unsigned, int) throw();
extern void hknpBSWorld_detachBodies(hknpBSWorld *, const hknpBodyId *, int, int) throw();
extern bhkNPCollisionObject *bhkNPCollisionObject_Getbhk_hknpBSWorld_hknpBodyId(const hknpBSWorld *,
                                           const hknpBodyId &) throw();
extern float bhkNPCollisionObject_GetMassFromSystemData(const bhkNPCollisionObject *) throw();
extern bool bhkNPCollisionObject_SetMass(bhkNPCollisionObject *, float) throw();
namespace bhkUtilFunctions {
namespace DetachCollisionObjectsMassMode {
enum Enum { RestoreMass };
}
// src: PC_PDB_2019 0x141d8e160
void DetachCollisionObjects(
    NiAVObject *apObject,
    DetachCollisionObjectsMassMode::Enum aeDetachCollisionObjectsMassMode) {
  CollisionArena collisionObjectsA;
  BSVisit_TraverseScenegraphNPCollision_lambda_9472f4b7(apObject, CollectObjects(&collisionObjectsA));
  if (collisionObjectsA.count > 1) {
    hknpBSWorld *world = bhkNPCollisionObject_AccessWorld(*collisionObjectsA.begin());
    hkLocalArray<hknpBodyId> bodiesToDetach(collisionObjectsA.count);
    for (auto object = collisionObjectsA.begin(), end = collisionObjectsA.end();
         object != end; ++object)
      if (bhkNPCollisionObject_IsAddedToWorld(*object))
        bodiesToDetach.pushBack((*object)->GetBodyId());
    if (bodiesToDetach.getSize() > 1) {
      world->m_threadSafetyCheck.acquireReadAccess();
      hknpConstraintManager::Iterator it(world->m_constraintManager);
      world->m_threadSafetyCheck.releaseReadAccess();
      for (; it.id.value() != 0x7fffffff; it.next()) {
        if (bodiesToDetach.indexOf(it.getConstraint().m_bodyIdA) != -1 &&
            bodiesToDetach.indexOf(it.getConstraint().m_bodyIdB) != -1)
          hknpWorld_enableConstraint(world, it.id.value(), 1);
      }
      hknpBSWorld_detachBodies(world, bodiesToDetach.begin(), bodiesToDetach.getSize(), 0);
      if (aeDetachCollisionObjectsMassMode ==
          DetachCollisionObjectsMassMode::RestoreMass) {
        for (auto body = bodiesToDetach.begin(), end = bodiesToDetach.end();
             body != end; ++body) {
          bhkNPCollisionObject *object = bhkNPCollisionObject_Getbhk_hknpBSWorld_hknpBodyId(world, *body);
          if (object)
            bhkNPCollisionObject_SetMass(object, bhkNPCollisionObject_GetMassFromSystemData(object));
        }
      }
    }
  }
}
} // namespace bhkUtilFunctions
}   // namespace ns_bhkUtilFunctions_DetachCollisionObjects

// @f4 0x141d8eae0
namespace ns_bhkUtilFunctions_GatherAttachedAndConstrainedSystemBodies {
class hknpBSWorld;

struct hknpBodyId {
  hkUint32 m_value;
  bool operator==(const hknpBodyId &other) const { return m_value == other.m_value; }
  bool operator<=(const hknpBodyId &other) const { return m_value <= other.m_value; }
};

class BSTObjectArenaScrapAllocBase {
public:
  BSTObjectArenaScrapAllocBase();
  void *pArena;
};

struct BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase {
  void *Allocate(unsigned int auiSize) const;
};

template <class Key> class BSTScrapSet {
public:
  struct Entry {
    Key key;
  };
};

template <class Key, class Value, class Entry, class Allocator, unsigned PageBytes, bool IsMap>
class BSTBTreePolicy;

template <>
class BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, false>
    : public BSTObjectArenaScrapAlloc {
public:
  typedef BSTScrapSet<hknpBodyId>::Entry Entry;
  enum { Capacity = 8 };
  struct Node {
    Entry keys[Capacity];
    Node *children[Capacity + 1];
    unsigned int size;
  };

  BSTBTreePolicy() : uiActiveEntry(0), uiAllocatedSize(Capacity), pRoot(0), pAvailNodes(0) {
    Node *root = static_cast<Node *>(Allocate(128));
    root->size = 0;
    root->children[0] = 0;
    pRoot = root;
  }
  ~BSTBTreePolicy();

  bool SetAtImpl(const hknpBodyId &arKey, const hknpBodyId &arValue);

  bool HasKey(const hknpBodyId &arKey) const {
    if (!pRoot)
      return false;
    Node *node = pRoot;
    do {
      const unsigned int size = node->size;
      unsigned int lo = 0, hi = size;
      while (lo < hi) {
        const unsigned int mid = (lo + hi) >> 1;
        if (arKey <= node->keys[mid].key)
          hi = mid;
        else
          lo = mid + 1;
      }
      if (hi < size && node->keys[hi].key == arKey)
        return true;
      node = node->children[hi];
    } while (node);
    return false;
  }

  unsigned int uiActiveEntry;
  unsigned int uiAllocatedSize;
  Node *pRoot;
  Node *pAvailNodes;
};

extern void GatherConnectedBodies_bhkUtilFunctions(const hknpBSWorld &arWorld, hknpBodyId aBodyId,
                          hkArray<hknpBodyId, hkContainerHeapAllocator> &arAttachedAndConstrainedBodies);

namespace bhkUtilFunctions {
// src: PC_PDB_2019 0x141d8eae0
void GatherAttachedAndConstrainedSystemBodies(const hknpBSWorld &arWorld, hknpBodyId aBodyId,
                                              hkArray<hknpBodyId, hkContainerHeapAllocator> &arAttachedAndConstrainedBodies) {
  GatherConnectedBodies_bhkUtilFunctions(arWorld, aBodyId, arAttachedAndConstrainedBodies);
  BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, false> processedBodies;
  processedBodies.SetAtImpl(aBodyId, aBodyId);
  bool bAdded;
  do {
    bAdded = false;
    for (int i = 0; i < arAttachedAndConstrainedBodies.getSize() && !bAdded; ++i) {
      if (!processedBodies.HasKey(arAttachedAndConstrainedBodies[i])) {
        GatherConnectedBodies_bhkUtilFunctions(arWorld, arAttachedAndConstrainedBodies[i], arAttachedAndConstrainedBodies);
        processedBodies.SetAtImpl(arAttachedAndConstrainedBodies[i], arAttachedAndConstrainedBodies[i]);
        bAdded = true;
      }
    }
  } while (bAdded);
  const int index = arAttachedAndConstrainedBodies.indexOf(aBodyId);
  if (index != -1)
    arAttachedAndConstrainedBodies.removeAt(index);
}
}
}   // namespace ns_bhkUtilFunctions_GatherAttachedAndConstrainedSystemBodies

// @f4 0x141d8eca0
namespace ns_bhkUtilFunctions_ScaleShape {
template <class T>
struct hkLocalArray : hkArray<T> {
    __forceinline hkLocalArray(int capacity) : m_initialCapacity(capacity)
    {
        this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }

    __forceinline ~hkLocalArray()
    {
        if (m_localMemory == this->begin())
            this->clear();
        hkDeallocateStack(m_localMemory, m_initialCapacity);
    }

    __forceinline void appendInstance(const T& instance)
    {
        if (this->m_size == this->getCapacity())
            hkArrayUtil::_reserveMore(hkContainerHeapAllocator().get(this), this, sizeof(T));
        ::new (reinterpret_cast<hkPlacementNewArg*>(this->m_data + this->m_size))
            T(instance.m_transform, instance.m_scale, instance.m_shape,
              instance.m_idA, instance.m_idB, instance.m_padding);
        ++this->m_size;
    }

    T* m_localMemory;
    int m_initialCapacity;
};

extern __declspec(align(16)) const float hkVector4fComparison_maskToComparison_4_bhkUtilFunctions[4];

static inline float GetScaleComponent(const hkVector4f& scale)
{
    __m128 selected = _mm_and_ps(_mm_load_ps(hkVector4fComparison_maskToComparison_4_bhkUtilFunctions), scale.m_quad);
    selected = _mm_or_ps(_mm_shuffle_ps(selected, selected, 0x4e), selected);
    selected = _mm_or_ps(_mm_shuffle_ps(selected, selected, 0xb1), selected);
    return _mm_cvtss_f32(selected);
}

class hknpShape;
class hknpConvexShape;
struct hknpShapeInstance;

void hknpShapeInstance_setShape(hknpShapeInstance* self, const hknpShape* shape);  // hknpShapeInstance::setShape
void hknpShapeInstance_setTransform(hknpShapeInstance* self, const hkTransformf& transform);  // hknpShapeInstance::setTransform
// The scale mode is passed as a 32-bit zero for every instance.
void hknpShapeInstance_setScale(hknpShapeInstance* self, const hkVector4f& scale, int mode);  // hknpShapeInstance::setScale
void* hkString_memSet(void* dst, int value, int n);  // fill

class hknpShape : public hkReferencedObject {
public:
    struct MassConfig;
    virtual int getType() const;
    virtual int calcSize() const;
    virtual void calcAabb() const;
    virtual const void* getMutationSignals() const;

    inline const hknpConvexShape* asConvexShape() const { return (m_flags & 1) ? reinterpret_cast<const hknpConvexShape*>(this) : 0; }
    inline const hknpConvexShape* asConvexPolytopeShape() const { return (m_flags & 2) ? reinterpret_cast<const hknpConvexShape*>(this) : 0; }

    unsigned short m_flags;
    float m_convexRadius;
    unsigned char m_pad[0x18];
};

class hknpConvexShape : public hknpShape {
public:
    struct Vertices {
        unsigned short m_size;
        unsigned short m_offset;
        const hkVector4f* begin() const
        {
            return reinterpret_cast<const hkVector4f*>(reinterpret_cast<hkUlong>(this) + m_offset);
        }
    } m_vertices;
};

class hknpSphereShape : public hknpConvexShape {};

class hknpMaskedShape : public hknpShape {
public:
    const hknpShape* m_childShape;
};

class hknpScaledConvexShape : public hknpShape {
public:
    const hknpShape* m_childShape;
    hkVector4f m_scale;
};

extern const hkTransformf g_vectorfConstants_29_m128_f32_0;
extern const hkVector4f g_vectorfConstants_3_m128_f32_0;

struct hknpShapeInstance {
    __forceinline hknpShapeInstance() : m_shape(0), m_idA(0xffff), m_idB(0xffff)
    {
        m_transform = g_vectorfConstants_29_m128_f32_0;
        m_transform.getColumn(0).m_quad.m128_u32[3] = 0x3f000040;
        m_scale = g_vectorfConstants_3_m128_f32_0;
        hkString_memSet(&m_padding, 0, sizeof(m_padding));
    }

    hknpShapeInstance(const hknpShapeInstance& other);

    struct InstanceData {
        unsigned char m_prefix[4];
        unsigned char m_isFree;
        unsigned char m_tail[25];
    };
    __forceinline hknpShapeInstance(const hkTransformf& transform, const hkVector4f& scale,
                                  const hkRefPtr<hknpShape>& shape, const unsigned short& idA,
                                  const unsigned short& idB, const InstanceData& padding)
        : m_transform(transform), m_scale(scale), m_shape(shape), m_idA(idA), m_idB(idB), m_padding(padding)
    {
    }

    hkTransformf m_transform;
    hkVector4f m_scale;
    hkRefPtr<hknpShape> m_shape;
    unsigned short m_idA;
    unsigned short m_idB;
    InstanceData m_padding;
};

class hknpCompoundShape : public hknpShape {
public:
    unsigned char m_pad2[0x30];
    hkArray<hknpShapeInstance> m_elements;
};

struct hknpCompoundShapeCinfo {
    unsigned char m_prefix[0x10];
    bool m_hasMutationSignals;
    unsigned char m_tail[0x1f];
};

// The allocation address goes in first. The shape constructor calls supply the return pointer directly.
hknpShape* hknpScaledConvexShape_ctor_hknpConvexShape_hkVector4f_hknpShape_ScaleMode(void* self, const hknpConvexShape* shape, const hkVector4f& scale, int mode);  // hknpScaledConvexShape
hknpShape* hknpMaskedShape_ctor_hknpShape(void* self, const hknpShape* shape);  // hknpMaskedShape
void hknpCompoundShapeCinfo_ctor_hknpShapeInstance_int_hknpShape_MassConfig(hknpCompoundShapeCinfo* self, const hknpShapeInstance* instances, int num, const hknpShape::MassConfig* massConfig);  // hknpCompoundShapeCinfo
hknpShape* hknpStaticCompoundShape_ctor_hknpCompoundShapeCinfo(void* self, const hknpCompoundShapeCinfo& cinfo);  // hknpStaticCompoundShape
hknpShape* hknpDynamicCompoundShape_ctor_hknpCompoundShapeCinfo(void* self, const hknpCompoundShapeCinfo& cinfo);  // hknpDynamicCompoundShape
hknpSphereShape* hknpSphereShape_createSphereShape(const hkVector4f& center, float radius);  // createSphereShape

static inline void* HeapAlloc(int numBytes) { return hkMemoryRouter::getInstance().heap().blockAlloc(numBytes); }

struct InstanceIterator {
    InstanceIterator(const hknpCompoundShape& shape) : m_shape(shape), m_index(-1) { next(); }
    void next()
    {
        const int max = m_shape.m_elements.getSize();
        while (++m_index < max) {
            if (m_shape.m_elements[(short)m_index].m_padding.m_isFree == 0)
                return;
        }
        m_index = -1;
    }
    bool isValid() const { return m_index != -1; }
    const hknpShapeInstance& getValue() const { return m_shape.m_elements[(short)m_index]; }

    const hknpCompoundShape& m_shape;
    int m_index;
};

namespace bhkUtilFunctions {
hknpShape* ScaleShape(const hknpShape& arOldShape, const hkVector4f& aScale);
}

// src: PC_PDB_2019 0x141d8eca0
hknpShape* bhkUtilFunctions::ScaleShape(const hknpShape& arOldShape, const hkVector4f& aScale)
{
    int type = arOldShape.getType();
    hknpShape* newShape = 0;
    if (type == 11) {
        const hknpScaledConvexShape& scaled = static_cast<const hknpScaledConvexShape&>(arOldShape);
        hkVector4f newScale;
        newScale.setMul(scaled.m_scale, aScale);
        void* mem = HeapAlloc(0x70);
        newShape = mem ? hknpScaledConvexShape_ctor_hknpConvexShape_hkVector4f_hknpShape_ScaleMode(mem, scaled.m_childShape->asConvexShape(), newScale, 0) : 0;
    } else if (arOldShape.m_flags & 1) {
        if (type == 2) {
            const hknpConvexShape& convex = static_cast<const hknpConvexShape&>(arOldShape);
            const hkVector4f* vertices = convex.m_vertices.begin();
            float radius = GetScaleComponent(aScale) * convex.m_convexRadius;
            newShape = hknpSphereShape_createSphereShape(*vertices, radius);
        } else {
            void* mem = HeapAlloc(0x70);
            newShape = mem ? hknpScaledConvexShape_ctor_hknpConvexShape_hkVector4f_hknpShape_ScaleMode(mem, arOldShape.asConvexShape(), aScale, 0) : 0;
        }
    } else if (arOldShape.m_flags & 2) {
        void* mem = HeapAlloc(0x70);
        newShape = mem ? hknpScaledConvexShape_ctor_hknpConvexShape_hkVector4f_hknpShape_ScaleMode(mem, arOldShape.asConvexPolytopeShape(), aScale, 0) : 0;
    } else if (type == 12) {
        const hknpMaskedShape& masked = static_cast<const hknpMaskedShape&>(arOldShape);
        newShape = ScaleShape(*masked.m_childShape, aScale);
        void* mem = HeapAlloc(0x70);
        newShape = mem ? hknpMaskedShape_ctor_hknpShape(mem, newShape) : 0;
    } else if (type == 5) {
        hknpShapeInstance instance;
        hknpShapeInstance_setShape(&instance, &arOldShape);
        hknpShapeInstance_setTransform(&instance, g_vectorfConstants_29_m128_f32_0);
        hknpShapeInstance_setScale(&instance, aScale, 0);
        hknpCompoundShapeCinfo csCinfo;
        hknpCompoundShapeCinfo_ctor_hknpShapeInstance_int_hknpShape_MassConfig(&csCinfo, &instance, 1, 0);
        void* mem = HeapAlloc(0xd0);
        newShape = mem ? hknpStaticCompoundShape_ctor_hknpCompoundShapeCinfo(mem, csCinfo) : 0;
    } else if (type == 7 || type == 8) {
        bool isDynamic = type == 8;
        hkLocalArray<hknpShapeInstance> scaledInstanceA(10);
        const hknpCompoundShape& compound = static_cast<const hknpCompoundShape&>(arOldShape);
        for (InstanceIterator it(compound); it.isValid(); it.next()) {
            const hknpShapeInstance& instance = it.getValue();
            hknpShapeInstance scaledInst(instance);
            const hkMxVectorf<1> origin(scaledInst.m_transform.getTranslation());
            hkVector4f factors;
            factors.setMul(instance.m_scale, aScale);
            const hkMxVectorf<1> newScale(factors);
            hkTransformf scaledTransf = scaledInst.m_transform;
            hkMxVectorf<1> translation;
            translation.setMul(newScale, origin);
            scaledTransf.setTranslation(translation.getVector<0>());
            hknpShapeInstance_setTransform(&scaledInst, scaledTransf);
            hknpShapeInstance_setScale(&scaledInst, newScale.getVector<0>(), 0);
            scaledInstanceA.appendInstance(scaledInst);
        }
        hknpCompoundShapeCinfo csCinfo;
        hknpCompoundShapeCinfo_ctor_hknpShapeInstance_int_hknpShape_MassConfig(&csCinfo, scaledInstanceA.begin(), scaledInstanceA.getSize(), 0);
        csCinfo.m_hasMutationSignals = arOldShape.getMutationSignals() != 0;
        void* mem = HeapAlloc(0xd0);
        if (isDynamic) {
            newShape = mem ? hknpDynamicCompoundShape_ctor_hknpCompoundShapeCinfo(mem, csCinfo) : 0;
        } else {
            newShape = mem ? hknpStaticCompoundShape_ctor_hknpCompoundShapeCinfo(mem, csCinfo) : 0;
        }
    }
    return newShape;
}
}   // namespace ns_bhkUtilFunctions_ScaleShape

// @f4 0x141d93ed0
namespace ns_CombinedData_AddShape {
struct hknpShapeCollector;

typedef hkUint32 hknpShapeKey;

struct hknpShapeKeyPath {
    hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}
    void reset() {
        m_key = 0xffffffff;
        m_size = 0;
    }
    hknpShapeKey m_key;
    int m_size;
};

struct hknpShapeKeyIteratorState {
    hknpShapeKeyIteratorState() : m_path(), m_node(0), m_index(0) {}
    hknpShapeKeyPath m_path;
    const void *m_node;
    int m_index;
};

template <class T> class hkRelArray {
  public:
    T *begin() { return reinterpret_cast<T *>(reinterpret_cast<char *>(this) + m_offset); }
    const T *begin() const {
        return reinterpret_cast<const T *>(reinterpret_cast<const char *>(this) + m_offset);
    }
    hkUint16 m_size;
    hkUint16 m_offset;
};

class hknpShape : public hkReferencedObject {
  public:
    virtual int getType() const;
    virtual int calcSize() const;
    virtual void unresolved_vfunc_06();
    virtual void unresolved_vfunc_07();
    virtual void unresolved_vfunc_08();
    virtual void unresolved_vfunc_09();
    virtual void unresolved_vfunc_0a();
    virtual void unresolved_vfunc_0b();
    virtual void unresolved_vfunc_0c();
    virtual void unresolved_vfunc_0d();
    virtual void unresolved_vfunc_0e();
    virtual void unresolved_vfunc_0f();
    virtual void unresolved_vfunc_10();
    virtual void unresolved_vfunc_11();
    virtual void unresolved_vfunc_12();
    virtual void unresolved_vfunc_13();
    virtual int getNextShapeKeys(hknpShapeKey *keysOut, int maxKeys, hknpShapeKey previousKey,
                                 hknpShapeKeyIteratorState *state) const;
    virtual int getLeafShapes(const hknpShapeKey *keys, int numKeys,
                              hknpShapeCollector *collector) const;

    hkUint16 m_flags;
    hkReal m_convexRadius;
    hkUlong m_userData;
    void *m_properties;
};

class hknpConvexShape : public hknpShape {
  public:
    char m_convexData[8];
    hkRelArray<hkVector4f> m_vertices;
};

class hknpScaledConvexShapeBase : public hknpShape {
  public:
    char m_padding[8];
    const hknpConvexShape *m_childShape;
    hkVector4f m_scale;
};

struct hknpShapeInstance {
    hknpShapeInstance()
        : m_transform(hkTransformf::getIdentity()), m_scale(hkVector4f::getConstant<HK_QUADREAL_1>()),
          m_shape(0), m_shapeTag(0xffff), m_destructionTag(0xffff) {
        m_transform.getColumn(0).setInt24W(64);
        hkString::memSet(m_padding, 0, sizeof(m_padding));
    }
    bool isEmpty() const { return m_freeSlot.m_isFree != 0; }
    hkTransformf m_transform;
    hkVector4f m_scale;
    const hknpShape *m_shape;
    hkUint16 m_shapeTag;
    hkUint16 m_destructionTag;
    union {
        hkUint8 m_padding[30];
        struct {
            hkUint32 m_next;
            hkUint8 m_isFree;
        } m_freeSlot;
    };
};

struct hknpShapeInstanceIdDiscriminant;
typedef hkHandle<hkInt16, 0x7fff, hknpShapeInstanceIdDiscriminant> hknpShapeInstanceId;

class hknpCompoundShape : public hknpShape {
  public:
    int getCapacity() const { return m_instances.getSize(); }
    bool isAllocated(hknpShapeInstanceId id) const { return !m_instances[id.value()].isEmpty(); }
    __forceinline void getAllInstanceIds(hkArray<hknpShapeInstanceId> &instanceIdsOut) const {
        const int capacity = getCapacity();
        instanceIdsOut.reserve(capacity);
        for (int i = 0; i < capacity; ++i) {
            if (isAllocated(hknpShapeInstanceId(i))) {
                instanceIdsOut.pushBackUnchecked(hknpShapeInstanceId(i));
            }
        }
    }
    hkUint32 m_shapeTagCodecInfo;
    hkAabb m_aabb;
    hkVector4f m_boundingSphere;
    hkArray<hknpShapeInstance> m_instances;
};

class hknpTriangleShape : public hknpShape {
  public:
    hkVector4f *getVertices() { return m_vertices.begin(); }
    hkVector4f *getPlanes() { return m_planes.begin(); }

    __forceinline void _setVertices(const hkVector4f &a, const hkVector4f &b, const hkVector4f &c,
                                    const hkVector4f &d) {
        hkVector4f *vertices = getVertices();
        hkVector4f *planes = getPlanes();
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

    hknpShapeCollector(hknpTriangleShape *prototype)
        : m_triangleShapePrototype(prototype), m_numShapeTags(0) {}

    __forceinline void reset(const hkTransformf &transform, int numShapes) {
        m_shapeOut = 0;
        m_parentShape = 0;
        m_shapeKeyPath.reset();
        m_transformOut = transform;
        m_scaleOut = hkVector4f::getConstant<HK_QUADREAL_1>();
        m_numShapeTags = 0;
        m_flags = SCALE_IDENTITY;
        if (transform.getRotation().isApproximatelyEqualSimd(
                hkRotationf::getIdentity(), hkSimdFloat32::getConstant<HK_QUADREAL_EPS>())) {
            m_flags |= ROTATION_IDENTITY;
            if (transform.getTranslation().allEqual<3>(hkVector4f::getConstant<HK_QUADREAL_0>(),
                                                       hkSimdFloat32::getConstant<HK_QUADREAL_EPS>())) {
                m_flags |= IS_IDENTITY;
            }
        }
        for (int i = 0; i < numShapes; ++i) {
            m_shapeTags[i] = 0xffff;
        }
    }

    __forceinline void prepareShape(int index) {
        if (m_flags & TRIANGLES) {
            hknpTriangleShape *triangle = m_triangleShapePrototype;
            const hkUint16 triangleFlags = m_trianglesFlags[index];
            triangle->_setVertices(m_vertices[index * 4], m_vertices[index * 4 + 1],
                                   m_vertices[index * 4 + 2], m_vertices[index * 4 + 3]);
            triangle->m_flags = triangleFlags;
            triangle->m_convexRadius = m_convexRadius;
            triangle->m_userData = m_parentShape->m_userData;
            if (!(triangleFlags & 0x1000)) {
                hkVector4f *vertices = triangle->getVertices();
                vertices[3] = vertices[0];
            }
            m_shapeOut = triangle;
        }
        m_shapeTagOut = m_shapeTags[index];
    }

    __forceinline const hknpShape *getShape(int index) {
        if (!m_shapeOut) {
            prepareShape(index);
        }
        return m_shapeOut;
    }

    hkTransformf m_transformOut;
    hkVector4f m_scaleOut;
    hkUint32 m_flags;
    const hknpShape *m_shapeOut;
    hkUint16 m_shapeTagOut;
    hknpTriangleShape *m_triangleShapePrototype;
    const hknpShape *m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    char m_shapeTagPath[0x100];
    int m_numShapeTags;
    hkVector4f m_vertices[40];
    hkUint16 m_shapeTags[10];
    hkUint16 m_trianglesFlags[10];
    hkReal m_convexRadius;
};

struct hknpShapeCollectorWithInplaceTriangle : hknpShapeCollector {
    hknpShapeCollectorWithInplaceTriangle()
        : hknpShapeCollector(reinterpret_cast<hknpTriangleShape *>(&m_inplaceTriangle)),
          m_inplaceTriangle(0.01f) {}
    char m_leafData[0xc50 - 0x440];
    hknpInplaceTriangleShape m_inplaceTriangle;
};

template <class T> class hkLocalArray : public hkArray<T> {
  public:
    __forceinline hkLocalArray(int capacity) : m_initialCapacity(capacity) {
        this->m_data = hkAllocateStack<T>(capacity);
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }
    __forceinline ~hkLocalArray() {
        if (m_localMemory == this->m_data) {
            this->m_size = 0;
        }
        hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
    }
    T *m_localMemory;
    int m_initialCapacity;
};

struct MaterialData {
    hkUint32 m_material;
    hkUint32 m_filterInfo;
};

struct CombinedData {
    struct Triangle {
        hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod &) const;
        int m_a, m_b, m_c, m_material;
    };
    hkArray<MaterialData> m_materials;
    hkArray<hkVector4f> m_vertices;
    hkArray<Triangle> m_triangles;
    hkArray<hknpShapeInstance> m_instances;
};

// The last argument points to the material that the recursive call copies by value.
extern void GetMaterial_hknpShape_hknpShape_u_short_u_int_MaterialData(class hknpShape const *apParentShape, class hknpShape const *apChildShape,
                          unsigned short aShapeTag, unsigned int aRootFilterInfo,
                          MaterialData &arMaterialOut);
extern void hknpShapeInstance_getFullTransform(hknpShapeInstance const *self, class hkTransformf &transformOut);
// The index lookup receives the combined data and the address of that same material.
extern unsigned short CombinedData_GetMaterialIndex(CombinedData *self, const MaterialData &arMaterial);
// The scale mode travels as a 32-bit integer in the third argument.
extern void hknpShapeInstance_setScale(hknpShapeInstance *self, class hkVector4f const &scale, int mode);
extern void hknpShapeInstance_setTransform(hknpShapeInstance *self, class hkTransformf const &transform);
extern void hknpShapeInstance_setShape(hknpShapeInstance *self, class hknpShape const *shape);

void CombinedData_AddShape(CombinedData *data, const hknpShape *apShape, const hkTransformf &arTransform,
                   unsigned aRootFilterInfo, MaterialData material) {
    if (!apShape)
        return;

    enum ShapeType {
        TRIANGLE = 4,
        COMPRESSED_MESH = 5,
        STATIC_COMPOUND = 7,
        DYNAMIC_COMPOUND = 8,
        SCALED_CONVEX = 11
    };
    switch (apShape->getType()) {
    case COMPRESSED_MESH: {
        hknpShapeKey shapeKey = 0xffffffff;
        for (int more =
                 apShape->getNextShapeKeys(&shapeKey, 1, 0xffffffff, &hknpShapeKeyIteratorState());
             more && shapeKey != 0xffffffff;
             more = apShape->getNextShapeKeys(&shapeKey, 1, shapeKey, &hknpShapeKeyIteratorState())) {
            hknpShapeCollectorWithInplaceTriangle collector;
            collector.reset(arTransform, 10);
            apShape->getLeafShapes(&shapeKey, 1, &collector);
            const hknpShape *child = collector.getShape(0);
            GetMaterial_hknpShape_hknpShape_u_short_u_int_MaterialData(apShape, child, collector.m_shapeTagOut, aRootFilterInfo, material);
            CombinedData_AddShape(data, collector.m_shapeOut, collector.m_transformOut, aRootFilterInfo,
                          material);
        }
        break;
    }
    case STATIC_COMPOUND:
    case DYNAMIC_COMPOUND: {
        hkLocalArray<hknpShapeInstanceId> instanceIds(16);
        const hknpCompoundShape *compound = static_cast<const hknpCompoundShape *>(apShape);
        compound->getAllInstanceIds(instanceIds);
        for (hknpShapeInstanceId id : instanceIds) {
            const hknpShapeInstance &instance = compound->m_instances[id.value()];
            hkTransformf local, world;
            hknpShapeInstance_getFullTransform(&instance, local);
            world.setMul(arTransform, local);
            GetMaterial_hknpShape_hknpShape_u_short_u_int_MaterialData(apShape, instance.m_shape, instance.m_shapeTag, aRootFilterInfo, material);
            CombinedData_AddShape(data, instance.m_shape, world, aRootFilterInfo, material);
        }
        break;
    }
    case TRIANGLE: {
        const hknpConvexShape *triangle = static_cast<const hknpConvexShape *>(apShape);
        int base = data->m_vertices.getSize();
        for (int i = 0; i < 4; ++i) {
            data->m_vertices.expandOne().setTransformedPos(arTransform,
                                                           triangle->m_vertices.begin()[i]);
        }
        int materialIndex = CombinedData_GetMaterialIndex(data, material);
        CombinedData::Triangle &face = data->m_triangles.expandOne();
        face.m_a = base;
        face.m_b = base + 1;
        face.m_c = base + 2;
        face.m_material = materialIndex;
        break;
    }
    case 0:
    case 1:
    case 2:
    case 3:
    case SCALED_CONVEX: {
        hknpShapeInstance &instance = data->m_instances.expandOne();
        hkVector4f scale = hkVector4f::getConstant<HK_QUADREAL_1>();
        if (!arTransform.getRotation().isOrthonormal()) {
            hkTransformf rigid;
            rigid.setTranslation(arTransform.getTranslation());
            hkVector4f x = arTransform.getColumn(0), y = arTransform.getColumn(1),
                       z = arTransform.getColumn(2);
            scale(0) = x.normalizeWithLength<3>().getReal();
            {
                hkSimdFloat32 squared;
                squared.setDot<3>(y, y);
                const hkSimdFloat32 inverse = squared.sqrtInverse();
                y.mul(inverse);
                scale(1) = _mm_cvtss_f32(_mm_mul_ps(squared.m_real, inverse.m_real));
            }
            scale(2) = z.normalizeWithLength<3>().getReal();
            rigid.getRotation().setCols(x, y, z);
            scale.setBroadcast<0>(scale);
            hknpShapeInstance_setScale(&instance, scale, 0);
            hknpShapeInstance_setTransform(&instance, rigid);
        } else {
            hknpShapeInstance_setTransform(&instance, arTransform);
        }
        instance.m_shapeTag = CombinedData_GetMaterialIndex(data, material);
        if (apShape->getType() == SCALED_CONVEX) {
            const hknpScaledConvexShapeBase *scaled =
                static_cast<const hknpScaledConvexShapeBase *>(apShape);
            hkVector4f combinedScale;
            combinedScale.setMul(scaled->m_scale, scale);
            hknpShapeInstance_setScale(&instance, combinedScale, 1);
            hknpShapeInstance_setShape(&instance, scaled->m_childShape);
        } else {
            hknpShapeInstance_setShape(&instance, apShape);
        }
        break;
    }
    }
}
}   // namespace ns_CombinedData_AddShape
