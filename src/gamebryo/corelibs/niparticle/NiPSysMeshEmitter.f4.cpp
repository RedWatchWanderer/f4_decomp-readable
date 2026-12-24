// Functions of gamebryo/corelibs/niparticle/NiPSysMeshEmitter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdlib.h>
#include "BSTArray_inst.h"
#include "BSFixedString.h"
#include <float.h>

// @f4 0x141c58ae0
namespace ns_NiPSysMeshEmitter_LinkObject {
// src: PDB 1.10.155 (NiPointer: the member m_pObject and the member Acquire; the constructors, assignment and destructor are the library's usual bodies)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T* apObject) : m_pObject(apObject) { if (apObject) apObject->IncRefCount(); }
    NiPointer(const NiPointer& arPtr) : m_pObject(Acquire(arPtr.m_pObject)) {}
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    NiPointer& operator=(const NiPointer& arPtr)
    {
        if (m_pObject != arPtr.m_pObject) {
            T* pkPrevious = m_pObject;
            m_pObject = Acquire(arPtr.m_pObject);
            if (pkPrevious)
                pkPrevious->DecRefCount();
        }
        return *this;
    }
    bool operator==(const NiPointer& arPtr) const { return m_pObject == arPtr.m_pObject; }
    bool operator!=(const NiPointer& arPtr) const { return m_pObject != arPtr.m_pObject; }

    T* Acquire(T* apObject) { if (apObject) apObject->IncRefCount(); return apObject; }

    T* m_pObject;
};

// src: RTTI (NiObject)
class NiGeometry : public NiObject {
};
class BSTriShape : public NiObject {
};

// src: RTTI (NiTNewInterface)
template <class T>
class NiTNewInterface {
};

// src: PDB 1.10.155 (NiTArray: m_pBase, m_usMaxSize, m_usSize, m_usESize, m_usGrowBy and the methods SetSize, SetAt, AddFirstEmpty; bodies are the library's usual ones)
template <class T, class Interface>
class NiTArray {
public:
    virtual ~NiTArray();
    void SetSize(unsigned int auiMaxSize);                 // 0x141c5c390 (BSTriShape instance)
    void SetAt(unsigned int auiIndex, const T& arElement)
    {
        static const T kNull(0);
        if (auiIndex >= m_usSize) {
            m_usSize = auiIndex + 1;
            if (arElement != kNull)
                m_usESize++;
        } else if (arElement != kNull) {
            if (m_pBase[auiIndex] == kNull)
                m_usESize++;
        } else {
            if (m_pBase[auiIndex] != kNull)
                m_usESize--;
        }
        m_pBase[auiIndex] = arElement;
    }
    unsigned int AddFirstEmpty(const T& arElement)
    {
        if (arElement == T(0))
            return 0xffffffff;
        for (unsigned short i = 0; i < m_usSize; i++) {
            if (m_pBase[i] == T(0)) {
                m_pBase[i] = arElement;
                m_usESize++;
                return i;
            }
        }
        unsigned int uiIndex = m_usSize;
        if (uiIndex >= m_usMaxSize)
            SetSize(m_usGrowBy + uiIndex);
        SetAt(uiIndex, arElement);
        return uiIndex;
    }

    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

// src: PDB 1.10.155 (NiTObjectArray: NiTArray's derived array)
template <class T>
class NiTObjectArray : public NiTArray<T, NiTNewInterface<T> > {
};

// src: PDB 1.10.155 (BSStreamHeader: uiVersion first; size 0x1c8)
struct BSStreamHeader {
    unsigned int uiVersion;
    unsigned char unknown004[0x1c4];
};

// src: PDB 1.10.155 (NiStream: m_BSStreamHeader at +0x8)
class NiStream {
public:
    virtual ~NiStream();
    unsigned int GetNumberOfLinkIDs();
    NiObject* GetObjectFromLinkID();

    BSStreamHeader m_BSStreamHeader;
};

// src: PDB 1.10.155 (NiPSysEmitter: size 0x70; the base's members are not needed here)
class NiPSysEmitter {
public:
    virtual ~NiPSysEmitter();
    void NiPSysEmitter_LinkObject(NiStream& kStream);   // NiPSysEmitter::LinkObject, no map name
    virtual void LinkObject(NiStream& kStream);
    unsigned char unknown008[0x68];
};

// src: PDB 1.10.155 (NiPSysMeshEmitter: bGeomListChanged +0xa0, the arrays +0xb0 and +0xc8)
class NiPSysMeshEmitter : public NiPSysEmitter {
public:
    virtual void LinkObject(NiStream& kStream);

    unsigned char unknown070[0x30];
    bool bGeomListChanged;
    unsigned char unknownA1[0xf];
    NiTObjectArray<NiPointer<BSTriShape> > m_kGeomEmitterArray;
    NiTObjectArray<NiPointer<NiGeometry> > m_kNiGeomEmitterArray;
};

// src: PC_PDB_2019 0x141c58ae0
void NiPSysMeshEmitter::LinkObject(NiStream& kStream)
{
    NiPSysEmitter_LinkObject(kStream);
    unsigned int uiSize = kStream.GetNumberOfLinkIDs();
    if (uiSize) {
        m_kGeomEmitterArray.SetSize(uiSize);
        for (unsigned int i = 0; i < uiSize; i++) {
            if (kStream.m_BSStreamHeader.uiVersion < 0x64) {
                m_kNiGeomEmitterArray.AddFirstEmpty(NiPointer<NiGeometry>(static_cast<NiGeometry*>(kStream.GetObjectFromLinkID())));
            } else {
                BSTriShape* pkShape = static_cast<BSTriShape*>(kStream.GetObjectFromLinkID());
                if (pkShape) {
                    m_kGeomEmitterArray.AddFirstEmpty(NiPointer<BSTriShape>(pkShape));
                    bGeomListChanged = true;
                }
            }
        }
    }
}
}   // namespace ns_NiPSysMeshEmitter_LinkObject

// @f4 0x141c58de0
namespace ns_NiPSysMeshEmitter_CreateObject {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS_2;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~MemoryContextScope() { etMemContextS_2 = saved; }
    uint32_t saved;
};

// The base of Gamebryo's streamable objects.  src: RTTI
// src: RTTI
class NiPSysMeshEmitter : public NiObject {
public:
    // NiPSysMeshEmitter::NiPSysMeshEmitter  // src: modding community (Buffout 4 PDB)
    NiPSysMeshEmitter* NiPSysMeshEmitter_ctor();

    static NiObject* CreateObject();
};

// Makes an empty object for the stream loader.  src: modding community (Buffout 4 PDB)
NiObject* NiPSysMeshEmitter::CreateObject()
{
    MemoryContextScope context(62);
    void* memory = GetMemoryManager().MemoryManager_Allocate(0x100, 0x10, true);  // sizeof(NiPSysMeshEmitter)
    if (memory) {
        return static_cast<NiPSysMeshEmitter*>(memory)->NiPSysMeshEmitter_ctor();
    }
    return 0;
}
}   // namespace ns_NiPSysMeshEmitter_CreateObject

// @f4 0x141c58e70
namespace ns_NiPSysMeshEmitter_ctor_NiPSysMeshEmitter {
// NiPSysMeshEmitter constructor: emits particles from the surface of a list of meshes.

class NiColorA
{
public:
    float r;
    float g;
    float b;
    float a;
};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0)
            DeleteThis();
    }

    long refCount;
};

class BSTriShape : public NiRefObject
{
};

class NiGeometry : public NiRefObject
{
};

// Smart pointer that holds one reference on a NiRefObject.
template <class T>
class NiPointer
{
public:
    NiPointer(T* object) : object(object)
    {
        if (object)
            object->IncRefCount();
    }
    ~NiPointer()
    {
        if (object)
            object->DecRefCount();
    }

    NiPointer& operator=(const NiPointer& other)
    {
        if (object != other.object)
        {
            if (other.object)
                other.object->IncRefCount();
            T* previous = object;
            object = other.object;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }
    bool operator==(const NiPointer& other) const { return object == other.object; }
    bool operator!=(const NiPointer& other) const { return object != other.object; }

    T* object;
};

template <class T>
class NiTNewInterface
{
public:
    static T* Allocate(unsigned int count);
};

template <class T, class TAlloc>
class NiTArray
{
public:
    NiTArray(unsigned int maxSize, unsigned int growBy)
    {
        this->maxSize = static_cast<uint16_t>(maxSize);
        this->growBy = static_cast<uint16_t>(growBy);
        size = 0;
        endIndex = 0;
        if (this->growBy == 0)
            this->growBy = 1;
        if (this->maxSize > 0)
            base = TAlloc::Allocate(this->maxSize);
        else
            base = 0;
    }
    virtual ~NiTArray();

    void SetSize(unsigned int newMaxSize);
    void SetAt(unsigned int index, const T& element);

    unsigned int SetAtGrow(unsigned int index, const T& element)
    {
        if (index >= maxSize)
            SetSize(index + growBy);
        SetAt(index, element);
        return index;
    }
    unsigned int Add(const T& element) { return SetAtGrow(size, element); }

    T* base;
    uint16_t maxSize;
    uint16_t size;
    uint16_t endIndex;
    uint16_t growBy;
};

template <class T, class TAlloc>
void NiTArray<T, TAlloc>::SetAt(unsigned int index, const T& element)
{
    static const T empty(0);
    if (index >= size)
    {
        size = static_cast<uint16_t>(index + 1);
        if (element != empty)
            ++endIndex;
    }
    else if (element != empty)
    {
        if (base[index] == empty)
            ++endIndex;
    }
    else if (base[index] != empty)
    {
        --endIndex;
    }
    base[index] = element;
}

template <class T>
class NiTObjectArray : public NiTArray<T, NiTNewInterface<T> >
{
public:
    NiTObjectArray(unsigned int maxSize, unsigned int growBy) : NiTArray<T, NiTNewInterface<T> >(maxSize, growBy) {}
    virtual ~NiTObjectArray();
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A BSTArray whose element type is not modelled here.
struct EmitterArray
{
    EmitterArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class NiPSysEmitter
{
protected:
    NiPSysEmitter(const char* name, unsigned int order, float speed, float speedVariation, float declination,
                  float declinationVariation, float planarAngle, float planarAngleVariation, NiColorA initialColor,
                  float initialRadius, float lifeSpan, float lifeSpanVariation, float radiusVariation);

public:
    virtual ~NiPSysEmitter();

    long refCount;
    const char* name;
    uint32_t order;
    void* target;
    bool active;
    float speed;
    float speedVariation;
    float declination;
    float declinationVariation;
    float planarAngle;
    float planarAngleVariation;
    NiColorA initialColor;
    float initialRadius;
    float radiusVariation;
    float lifeSpan;
    float lifeSpanVariation;
    float rotationAngle;
    float rotationAngleVariation;
};

class NiPSysMeshEmitter : public NiPSysEmitter
{
public:
    enum MeshEmissionType
    {
        EMIT_FROM_VERTICES,
        EMIT_FROM_FACE_CENTER,
        EMIT_FROM_EDGE_CENTER,
        EMIT_FROM_FACE_SURFACE,
        EMIT_FROM_EDGE_SURFACE
    };
    enum InitialVelocityType
    {
        VELOCITY_USE_NORMALS,
        VELOCITY_USE_RANDOM,
        VELOCITY_USE_DIRECTION
    };

    NiPSysMeshEmitter(const char* name, BSTriShape* emitterMesh, MeshEmissionType emissionType,
                      InitialVelocityType velocityType, NiPoint3 emissionAxis, float speed, float speedVariation,
                      float declination, float declinationVariation, float planarAngle, float planarAngleVariation,
                      NiColorA initialColor, float initialRadius, float lifeSpan, float lifeSpanVariation,
                      float radiusVariation);
    virtual ~NiPSysMeshEmitter();


    EmitterArray emitterPositions;
    EmitterArray emitterNormals;
    bool meshesUpdated;
    uint32_t nextMeshIndex;
    bool useGeometry;
    NiTObjectArray<NiPointer<BSTriShape> > emitterMeshes;
    NiTObjectArray<NiPointer<NiGeometry> > emitterGeometries;
    InitialVelocityType initialVelocityType;
    MeshEmissionType emissionType;
    void* emitterData;
    NiPoint3 emissionAxis;
};

// src: RTTI (decorated constructor name in the symbol map) 0x141c58e70
NiPSysMeshEmitter::NiPSysMeshEmitter(const char* name, BSTriShape* emitterMesh, MeshEmissionType emissionType,
                                     InitialVelocityType velocityType, NiPoint3 emissionAxis, float speed,
                                     float speedVariation, float declination, float declinationVariation,
                                     float planarAngle, float planarAngleVariation, NiColorA initialColor,
                                     float initialRadius, float lifeSpan, float lifeSpanVariation,
                                     float radiusVariation)
    : NiPSysEmitter(name, 1000, speed, speedVariation, declination, declinationVariation, planarAngle,
                    planarAngleVariation, initialColor, initialRadius, lifeSpan, lifeSpanVariation, radiusVariation),
      meshesUpdated(false), nextMeshIndex(0), useGeometry(false), emitterMeshes(1, 2), emitterGeometries(0, 1),
      initialVelocityType(velocityType), emissionType(emissionType), emissionAxis(emissionAxis)
{
    if (emitterMesh)
        emitterMeshes.Add(emitterMesh);
}
}   // namespace ns_NiPSysMeshEmitter_ctor_NiPSysMeshEmitter

// @f4 0x141c59160
namespace ns_NiPSysMeshEmitter_ProcessClone {
class BSTriShape : public NiObject {};
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(unsigned &crc, unsigned __int64 data, unsigned initialValue);
class NiCloningProcess {
public:
  struct Node {
    NiObject *key;
    NiObject *value;
    Node *next;
  };
  void *allocator;
  unsigned flags, capacity, freeCount, lastFree;
  Node *sentinel;
  void *allocStorage;
  Node *entries;

  Node *Find(NiObject *const &key) const {
    unsigned hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(hash, reinterpret_cast<unsigned __int64>(key), 0);
    Node *found = 0;
    if (entries) {
      Node *node = entries + (hash & (capacity - 1));
      if (node && node->next) {
        do {
          if (node->key == key) {
            found = node;
            break;
          }
          node = node->next;
        } while (node && node != sentinel);
      }
    }
    return found;
  }
  bool Lookup(NiObject *const &key, NiObject *&value) const {
    Node *found = Find(key);
    bool exists = found != 0;
    if (exists)
      value = found->value;
    return exists;
  }
};

template <class T> class NiPointer {
public:
  T *m_pObject;
  NiPointer(T *object) : m_pObject(object) {
    if (object)
      object->IncRefCount();
  }
  bool operator==(const NiPointer &rhs) const { return m_pObject == rhs.m_pObject; }
  NiPointer &operator=(const NiPointer &rhs) {
    T *object = rhs.m_pObject;
    T *old = m_pObject;
    if (old != object) {
      if (object)
        object->IncRefCount();
      m_pObject = object;
      if (old)
        old->DecRefCount();
    }
    return *this;
  }
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
};
template <class T> class NiTNewInterface {};
template <class T, class Allocator> class NiTArray {
public:
  virtual ~NiTArray();
  T *m_pBase;
  unsigned short m_usMaxSize, m_usSize, m_usESize, m_usGrowBy;
  void SetSize(unsigned);
};

typedef NiPointer<BSTriShape> ShapePointer;
typedef NiTNewInterface<ShapePointer> ShapeAllocator;
extern ShapePointer NiTArray_tcmp_4;
extern unsigned NiTArray_local_static_guard_4;
extern void atexit_NiTArray_tcmp_NiPSysMeshEmitter();

// SetAt receives the array as its first argument and the shape reference as its third.
// @f4-second-body 0x141c5c050
void NiTArray_NiPointer_BSTriShape_NiTNewInterface_NiPointer_BSTriShape_SetAt(NiTArray<ShapePointer, ShapeAllocator> *slots, unsigned index,
                   const ShapePointer &element) {
  if (!(NiTArray_local_static_guard_4 & 1)) {
    NiTArray_local_static_guard_4 |= 1;
    NiTArray_tcmp_4.m_pObject = 0;
    atexit(atexit_NiTArray_tcmp_NiPSysMeshEmitter);
  }
  if (index >= slots->m_usSize) {
    slots->m_usSize = static_cast<unsigned short>(index + 1);
    if (!(element == NiTArray_tcmp_4))
      ++slots->m_usESize;
  } else if (!(element == NiTArray_tcmp_4)) {
    if (slots->m_pBase[index] == NiTArray_tcmp_4)
      ++slots->m_usESize;
  } else if (!(slots->m_pBase[index] == NiTArray_tcmp_4)) {
    --slots->m_usESize;
  }
  slots->m_pBase[index] = element;
}

// AddFirstEmpty receives the array and borrows the shape reference throughout insertion.
// @f4-second-body 0x141c5b900
unsigned NiTArray_AddFirstEmpty_NiPointer_BSTriShape(NiTArray<ShapePointer, ShapeAllocator> *slots, const ShapePointer &element) {
  if (element == 0)
    return ~0u;
  for (unsigned short i = 0; i < slots->m_usSize; ++i) {
    if (slots->m_pBase[i] == 0) {
      slots->m_pBase[i] = element;
      ++slots->m_usESize;
      return i;
    }
  }
  unsigned index = slots->m_usSize;
  if (index >= slots->m_usMaxSize)
    slots->SetSize(index + slots->m_usGrowBy);
  NiTArray_NiPointer_BSTriShape_NiTNewInterface_NiPointer_BSTriShape_SetAt(slots, index, element);
  return index;
}

template <class T> class NiTObjectArray : public NiTArray<T, NiTNewInterface<T>> {};
class NiPSysModifier : public NiObject {
public:
  virtual void ProcessClone(NiCloningProcess &);
};
class NiPSysEmitter : public NiPSysModifier {
  char emitterParameters[0x70 - sizeof(NiPSysModifier)];
};
class NiPSysMeshEmitter : public NiPSysEmitter {
  typedef BSTArray<float, BSTArrayHeapAllocator> FloatArray;
  FloatArray GeomAreaCDF;
  BSTArray<FloatArray, BSTArrayHeapAllocator> TriangleAreaCDF;
  bool bGeomListChanged;
  float fSurfaceArea;
  bool bUseEmitterSizeAdjustments;
  NiTObjectArray<NiPointer<BSTriShape>> m_kGeomEmitterArray;

  void AddGeometryEmitter(BSTriShape *shape) {
    if (shape) {
      NiTArray_AddFirstEmpty_NiPointer_BSTriShape(&m_kGeomEmitterArray, shape);
      bGeomListChanged = true;
    }
  }

public:
  virtual void ProcessClone(NiCloningProcess &kCloning);
};

// src: PC_PDB_2019 0x141c59160
void NiPSysMeshEmitter::ProcessClone(NiCloningProcess &kCloning) {
  NiPSysModifier::ProcessClone(kCloning);
  NiObject *clone = 0;
  kCloning.Lookup(this, clone);
  NiPSysMeshEmitter *dest = static_cast<NiPSysMeshEmitter *>(clone);
  const NiTObjectArray<NiPointer<BSTriShape>> &shapes = m_kGeomEmitterArray;
  for (unsigned i = 0; i < shapes.m_usESize; ++i) {
    BSTriShape *shape = i < shapes.m_usESize ? shapes.m_pBase[i].m_pObject : 0;
    if (shape) {
      NiObject *clonedShape;
      if (kCloning.Lookup(shape, clonedShape))
        dest->AddGeometryEmitter(static_cast<BSTriShape *>(clonedShape));
      else
        dest->AddGeometryEmitter(shape);
    }
  }
}
}   // namespace ns_NiPSysMeshEmitter_ProcessClone

// @f4 0x141c592d0
namespace ns_NiPSysMeshEmitter_ctor_void {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator& allocator);
void BSTArrayBase_ctor(BSTArrayBase& array);

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() {
        BSTArrayHeapAllocator_ctor(*this);
        BSTArrayBase_ctor(*reinterpret_cast<BSTArrayBase*>(&size));
    }
    ~BSTArray();
};

class NiParticleSystem;

class NiPSysModifier : public NiObject {
    BSFixedString m_kName;
    uint32_t m_uiOrder;
    NiParticleSystem* m_pkTarget;
    bool m_bActive;
};

class NiColorA {
    float r, g, b, a;
};

class NiPSysEmitter : public NiPSysModifier {
public:
    NiPSysEmitter();

private:
    float m_fSpeed;
    float m_fSpeedVar;
    float m_fDeclination;
    float m_fDeclinationVar;
    float m_fPlanarAngle;
    float m_fPlanarAngleVar;
    float m_fInitialRadius;
    NiColorA m_kInitialColor;
    float m_fLifeSpan;
    float m_fLifeSpanVar;
    float m_fRadiusVar;
    float m_fInitialRotationAngle;
    float m_fInitialRotationAngleVar;
};

class BSTriShape;
class NiGeometry;

template <class T>
class NiPointer {
    T* m_pObject;
};

template <class T>
class NiTNewInterface {
public:
    static T* Allocate(unsigned int count);
};

template <class T, class Allocator>
class NiTArray {
public:
    NiTArray(unsigned int initialSize, unsigned int growBy)
        : m_usMaxSize(static_cast<unsigned short>(initialSize)),
          m_usGrowBy(static_cast<unsigned short>(growBy)) {
        m_usSize = m_usESize = 0;
        m_pBase = m_usMaxSize ? Allocator::Allocate(m_usMaxSize) : nullptr;
    }
    virtual ~NiTArray();

private:
    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

template <class T>
class NiTObjectArray : public NiTArray<T, NiTNewInterface<T>> {
public:
    NiTObjectArray(unsigned int initialSize, unsigned int growBy)
        : NiTArray<T, NiTNewInterface<T>>(initialSize, growBy) {}
    virtual ~NiTObjectArray();
};

extern const NiPoint3 NiPoint3_UNIT_X; // Unit vector along X.

class __declspec(align(16)) NiPoint3A {
public:
    NiPoint3A(const NiPoint3& point) : x(point.x), y(point.y), z(point.z) {}

private:
    float x, y, z;
};

class NiPSysMeshEmitter : public NiPSysEmitter {
protected:
    NiPSysMeshEmitter();

private:
    enum InitialVelocityType { VELOCITY_USE_NORMALS };
    enum MeshEmissionType { EMIT_FROM_VERTICES };

    BSTArray<float> GeomAreaCDF;
    BSTArray<BSTArray<float>> TriangleAreaCDF;
    bool bGeomListChanged;
    float fSurfaceArea;
    bool bUseEmitterSizeAdjustments;
    NiTObjectArray<NiPointer<BSTriShape>> m_kGeomEmitterArray;
    NiTObjectArray<NiPointer<NiGeometry>> m_kNiGeomEmitterArray;
    InitialVelocityType m_eInitVelocityType;
    MeshEmissionType m_eEmissionType;
    NiPoint3A m_kEmitAxis;
};

// src: PC_PDB_2019 0x141c592d0
NiPSysMeshEmitter::NiPSysMeshEmitter()
    : bUseEmitterSizeAdjustments(false), m_kGeomEmitterArray(1, 2), m_kNiGeomEmitterArray(0, 1),
      m_eInitVelocityType(VELOCITY_USE_NORMALS), m_eEmissionType(EMIT_FROM_VERTICES), m_kEmitAxis(NiPoint3_UNIT_X) {
    static_assert(sizeof(NiPSysEmitter) == 0x70, "NiPSysEmitter layout");
    static_assert(sizeof(NiPSysMeshEmitter) == 0x100, "NiPSysMeshEmitter layout");
}
}   // namespace ns_NiPSysMeshEmitter_ctor_void

// @f4 0x141c5c390
namespace ns_NiTArray_SetSize_NiPSysMeshEmitter {
// The base of Gamebryo's reference-counted objects.  src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// src: RTTI (class key)
class BSTriShape : public NiRefObject {
};

// A counted reference to a NiRefObject.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    NiPointer(T* p = 0) : object(p)
    {
        if (object) {
            object->IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }
    bool operator!=(const NiPointer& other) const { return object != other.object; }

    NiPointer& operator=(const NiPointer& other)
    {
        T* old = object;
        T* newObject = other.object;
        if (old != newObject) {
            if (newObject) {
                newObject->IncRefCount();
            }
            object = newObject;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }
    NiPointer& operator=(T* other)
    {
        T* old = object;
        if (old != other) {
            if (other) {
                other->IncRefCount();
            }
            object = other;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }

    T* object;
};

// Gamebryo's array allocator that uses new and delete.  src: PC_PDB_2019 (class name)
template <class T>
class NiTNewInterface {
public:
    static T* Allocate(unsigned int count);
    static void Deallocate(T* block);
};

// Gamebryo's growable array.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4 NiTArray)
template <class T, class Allocator>
class NiTArray {
public:
    virtual ~NiTArray();

    void SetSize(unsigned int maxSize);

    T* base;               // +08
    uint16_t maxSize;      // +10
    uint16_t size;         // +12 (one past the last used slot)
    uint16_t emptyCount;   // +14 (used slots)
    uint16_t growBy;       // +16
};

// Changes the capacity: items past the new size are released, the rest are moved to a new block.
// src: PC_PDB_2019 0x141c5c390
template <>
void NiTArray<NiPointer<BSTriShape>, NiTNewInterface<NiPointer<BSTriShape> > >::SetSize(unsigned int newSize)
{
    uint16_t newMax = static_cast<uint16_t>(newSize);
    if (newMax == maxSize) {
        return;
    }
    if (newMax < size) {
        for (uint16_t i = newMax; i < size; i++) {
            if (base[i] != NiPointer<BSTriShape>(0)) {
                base[i] = NiPointer<BSTriShape>(0);
                emptyCount--;
            }
        }
        size = newMax;
    }
    NiPointer<BSTriShape>* saved = base;
    maxSize = newMax;
    if (newMax) {
        base = NiTNewInterface<NiPointer<BSTriShape> >::Allocate(maxSize);
        for (uint16_t i = 0; i < size; i++) {
            base[i] = saved[i];
        }
        for (uint16_t i = size; i < maxSize; i++) {
            base[i] = NiPointer<BSTriShape>(0);
        }
    } else {
        base = 0;
    }
    NiTNewInterface<NiPointer<BSTriShape> >::Deallocate(saved);
}
}   // namespace ns_NiTArray_SetSize_NiPSysMeshEmitter

// @f4 0x141c5c4e0
namespace ns_NiTArray_SetSize_NiPSysMeshEmitter_2 {
// The base of Gamebryo's reference-counted objects.  src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// src: RTTI (class key)
class NiGeometry : public NiRefObject {
};

// A counted reference to a NiRefObject.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    NiPointer(T* p = 0) : object(p)
    {
        if (object) {
            object->IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }
    bool operator!=(const NiPointer& other) const { return object != other.object; }

    NiPointer& operator=(const NiPointer& other)
    {
        T* old = object;
        T* newObject = other.object;
        if (old != newObject) {
            if (newObject) {
                newObject->IncRefCount();
            }
            object = newObject;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }
    NiPointer& operator=(T* other)
    {
        T* old = object;
        if (old != other) {
            if (other) {
                other->IncRefCount();
            }
            object = other;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }

    T* object;
};

// Gamebryo's array allocator that uses new and delete.  src: PC_PDB_2019 (class name)
template <class T>
class NiTNewInterface {
public:
    static T* Allocate(unsigned int count);
    static void Deallocate(T* block);
};

// Gamebryo's growable array.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4 NiTArray)
template <class T, class Allocator>
class NiTArray {
public:
    virtual ~NiTArray();

    void SetSize(unsigned int maxSize);

    T* base;               // +08
    uint16_t maxSize;      // +10
    uint16_t size;         // +12 (one past the last used slot)
    uint16_t emptyCount;   // +14 (used slots)
    uint16_t growBy;       // +16
};

// Changes the capacity: items past the new size are released, the rest are moved to a new block.
// src: PC_PDB_2019 0x141c5c4e0
template <>
void NiTArray<NiPointer<NiGeometry>, NiTNewInterface<NiPointer<NiGeometry> > >::SetSize(unsigned int newSize)
{
    uint16_t newMax = static_cast<uint16_t>(newSize);
    if (newMax == maxSize) {
        return;
    }
    if (newMax < size) {
        for (uint16_t i = newMax; i < size; i++) {
            if (base[i] != NiPointer<NiGeometry>(0)) {
                base[i] = NiPointer<NiGeometry>(0);
                emptyCount--;
            }
        }
        size = newMax;
    }
    NiPointer<NiGeometry>* saved = base;
    maxSize = newMax;
    if (newMax) {
        base = NiTNewInterface<NiPointer<NiGeometry> >::Allocate(maxSize);
        for (uint16_t i = 0; i < size; i++) {
            base[i] = saved[i];
        }
        for (uint16_t i = size; i < maxSize; i++) {
            base[i] = NiPointer<NiGeometry>(0);
        }
    } else {
        base = 0;
    }
    NiTNewInterface<NiPointer<NiGeometry> >::Deallocate(saved);
}
}   // namespace ns_NiTArray_SetSize_NiPSysMeshEmitter_2
