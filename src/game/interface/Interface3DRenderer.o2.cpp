// Functions of game/interface/Interface3DRenderer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <functional>
#include "BSTArray.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <new>

// @f4 0x140aeb090
namespace ns_Interface3D_EnumerateRenderersT {
struct Item {
    uint64_t a;
    uint64_t b;
    uint64_t c;
    uint64_t d;
    uint64_t e;
    uint64_t f;
    uint64_t g;
    uint64_t h;
    uint64_t i;
    uint32_t j;
    uint8_t flag;
};

extern uint8_t Interface3D_RenderersRWLock;
extern Item** Interface3D_Renderers;
extern uint32_t Interface3D_Renderer_Create_data;

void BSReadWriteLock_LockForRead(void*);
void BSReadWriteLock_UnlockRead(void*);

uint32_t Interface3D_EnumerateRenderersT(const std::function<void(Item*)>& callback, bool onlyFlagged)
{
    BSReadWriteLock_LockForRead(&Interface3D_RenderersRWLock);
    uint32_t count = 0;
    for (uint32_t i = 0; i < Interface3D_Renderer_Create_data; ++i) {
        if (!onlyFlagged || Interface3D_Renderers[i]->flag) {
            callback(Interface3D_Renderers[i]);
            ++count;
        }
    }
    BSReadWriteLock_UnlockRead(&Interface3D_RenderersRWLock);
    return count;
}
}   // namespace ns_Interface3D_EnumerateRenderersT

// @f4 0x140aeb150
namespace ns_Find_Interface3DRenderer {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_Interface3DRenderer(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_Interface3DRenderer

// @f4 0x140aeb1a0
namespace ns_Find_Interface3D_Renderer_BSTArrayHeapAllocator_Interface3D_Renderer {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_Interface3D_Renderer_BSTArrayHeapAllocator_Interface3D_Renderer(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_Interface3D_Renderer_BSTArrayHeapAllocator_Interface3D_Renderer

// @f4 0x140aeb1f0
namespace ns_Find_Interface3DRenderer_2 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_Interface3DRenderer_2(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_Interface3DRenderer_2

// @f4 0x140aeb240
namespace ns_Find_NiPointer_BSGeometry_BSTArrayHeapAllocator_NiPointer_BSGeometry {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_NiPointer_BSGeometry_BSTArrayHeapAllocator_NiPointer_BSGeometry(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_NiPointer_BSGeometry_BSTArrayHeapAllocator_NiPointer_BSGeometry

// @f4 0x140aeb290
namespace ns_BSFadeNode_ForEachGeometry_lambda_3f04edbc {
struct Element
{
    uint8_t unknown000[0x10];
    void* unknown010;
    uint8_t unknown018[0x8];
};

struct Object
{
    uint8_t unknown000[0x168];
    Element* begin;
    uint8_t unknown170[0x8];
    uint32_t count;
};

struct Target;

bool lambda_3f04edbc_operator_call(Target* target, void* value);

void BSFadeNode_ForEachGeometry_lambda_3f04edbc(Object* object, Target* target)
{
    uint32_t count = object->count;
    Element* end = 0;
    Element* begin = 0;
    if (count != 0)
    {
        begin = object->begin;
        end = begin + count;
    }
    for (Element* element = begin; element != end; ++element)
    {
        if (!lambda_3f04edbc_operator_call(target, element->unknown010))
            break;
    }
}
}   // namespace ns_BSFadeNode_ForEachGeometry_lambda_3f04edbc

// @f4 0x140aeb300
namespace ns_QuickSort_Interface3D_Renderer_lambda_1fde8508_BSTArrayHeapAllocator {
// Counted-range helper pair: find an entry in [0, count - 1], then visit the spans on either side.
struct CountedList {
    void* field_00;
    void* field_08;
    uint32_t count;
};

uint32_t ArrayPartitionRecursive_Interface3DRenderer(CountedList* list, void* key, uint32_t first, uint32_t last);
void ArrayQuickSortRecursive_Interface3DRenderer(CountedList* list, void* key, uint32_t first, uint32_t last);

void QuickSort_Interface3D_Renderer_lambda_1fde8508_BSTArrayHeapAllocator(CountedList* list, void* key) {
    uint32_t count = list->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = ArrayPartitionRecursive_Interface3DRenderer(list, key, 0, last);
            if (found != 0) {
                ArrayQuickSortRecursive_Interface3DRenderer(list, key, 0, found - 1);
            }
            if (found < list->count - 1) {
                ArrayQuickSortRecursive_Interface3DRenderer(list, key, found + 1, last);
            }
        }
    }
}
}   // namespace ns_QuickSort_Interface3D_Renderer_lambda_1fde8508_BSTArrayHeapAllocator

// @f4 0x140aeb380
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_4866592b {
class NiNode;
class BSGeometry;

// src: RTTI / vtable layout (slot 4 IsNode and slot 8 IsGeometry return this in NiNode and BSGeometry)
class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void VirtualSlot01();
    virtual void* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual BSGeometry* IsGeometry();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void SetAppCulled(bool culled);
};

class BSGeometry : public NiAVObject
{
};

class NiNode : public NiAVObject
{
public:
    char pad08[0x118];          // NiAVObject data, not used here
    void* childrenVtable;       // 120 NiTObjectArray<NiPointer<NiAVObject>>
    NiAVObject** children;      // 128
    uint16_t childrenCapacity;  // 130
    uint16_t childrenSize;      // 132
};

namespace BSVisit
{
    enum BSVisitControl
    {
        kContinue = 0,
        kStop = 1
    };

    // The geometry visitor this traversal was instantiated with: makes every geometry visible again.
    struct ShowGeometryFunctor
    {
        BSVisitControl operator()(BSGeometry* geometry) const
        {
            geometry->SetAppCulled(false);
            return kContinue;
        }

        void* context;
    };

    // src: modding community (BSVisit::TraverseScenegraphGeometries, depth-first walk calling the functor on each geometry)
    template <class Functor>
    BSVisitControl TraverseScenegraphGeometries(NiAVObject* object, Functor functor)
    {
        BSVisitControl result = kContinue;
        if (object) {
            BSGeometry* geometry = object->IsGeometry();
            if (geometry) {
                result = functor(geometry);
            } else {
                NiNode* node = object->IsNode();
                if (node) {
                    uint32_t count = node->childrenSize;
                    for (uint32_t i = 0; i < count; ++i) {
                        if (result == kStop)
                            break;
                        NiAVObject* child = node->children[i];
                        result = TraverseScenegraphGeometries(child, functor);
                    }
                }
            }
        }
        return result;
    }

    template BSVisitControl TraverseScenegraphGeometries<ShowGeometryFunctor>(NiAVObject* object, ShowGeometryFunctor functor);
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_4866592b

// @f4 0x140aeb440
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_6c82a404 {
extern "C" void Interface3D_Renderer_SetUpDisplayAndMask(void* a, void* g);

struct NiNode;
struct BSGeom {

};
struct NiAVObject {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual NiNode* IsNode();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual BSGeom* IsGeometry();
};
struct NiNode : public NiAVObject {
    uint8_t pad08[0x120];
    NiAVObject** children;
    uint16_t arraySize;
    uint16_t childrenCount;
};
struct Functor {
    void* target;
    uint32_t operator()(BSGeom* g) const {
        Interface3D_Renderer_SetUpDisplayAndMask(target, g);
        return 0;
    }
};

// Recursively traverses scenegraph geometries and applies the visitor.
// src: PC_PDB_2019 0x140aeb440
uint32_t Traverse(NiAVObject* obj, Functor& fn) {
    uint32_t res = 0;
    if (obj) {
        BSGeom* geom = obj->IsGeometry();
        if (geom) {
            res = fn(geom);
        } else {
            NiNode* node = obj->IsNode();
            if (node) {
                uint32_t count = node->childrenCount;
                for (uint32_t i = 0; i < count && res != 1; ++i) {
                    NiAVObject* child = node->children[i];
                    res = Traverse(child, fn);
                }
            }
        }
    }
    return res;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_6c82a404

// @f4 0x140aeb4f0
namespace ns_BSVisit_TraverseScenegraphNodes_lambda_e1396b87 {
class NiAVObject;
class NiNode;
class NiTimeController;
class NiExtraDataContainer;
class NiCollisionObject;

struct NiMatrix3 { float m_entry[3][4]; }; // Three rows of four floats.
struct NiTransform { NiMatrix3 m_Rotate; NiPoint3 m_Translate; float m_fScale; };
struct NiBound { NiPoint3 m_kCenter; float m_fRadius; };

class NiRTTI;
class NiSwitchNode;
class BSFadeNode;

// Slot names follow which classes override them in the vtables
// (NiNode: IsNode, NiSwitchNode: IsSwitchNode, BSFadeNode: IsFadeNode at 0x30).
class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
};

class NiObjectNET : public NiObject
{
public:
    const char* m_kName;
    NiTimeController* m_spControllers;
    NiExtraDataContainer* m_pExtraData;
};

template <class T, class Owner>
struct NiTFlags
{
    T flags;
    bool Get(unsigned int bit) const { return static_cast<bool>((flags >> bit) & 1); }
    void Set(T mask) { flags |= mask; }
};

class NiAVObject : public NiObjectNET
{
public:
    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    NiBound m_kWorldBound;
    NiTransform m_kPreviousWorld;
    NiCollisionObject* m_spCollisionObject;
    NiTFlags<uint64_t, NiAVObject> m_uFlags;
    uint64_t uiUserData;
    float fFadeAmount;
    unsigned char eMultType, cMeshLODFadingLevel, ucCurrentMeshLODLevel, ucPreviousMeshLODLevel;
};

template <class T>
struct NiPointer
{
    T* m_pObject;
};

template <class T>
struct NiTObjectArray
{
    virtual ~NiTObjectArray();
    T* m_pBase;
    uint16_t m_usMaxSize, m_usSize, m_usESize, m_usGrowBy;
};

class NiNode : public NiAVObject
{
public:
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
    uint32_t DirtyState;
    float fMeshLODFadeAmount;
};

class BSFadeNode : public NiNode
{
public:
    uint32_t uiUnknown140; // meaning unknown
    uint32_t uiUnknown144; // meaning unknown
    uint32_t uiUnknown148; // meaning unknown
    uint32_t uiUnknown14C; // meaning unknown
    uint64_t uiUnknown150; // meaning unknown
    uint64_t uiUnknown158; // meaning unknown
    uint64_t uiUnknown160; // meaning unknown
    uint64_t uiUnknown168; // meaning unknown
    uint64_t uiUnknown170; // meaning unknown
    uint64_t uiUnknown178; // meaning unknown
    uint64_t uiUnknown180; // meaning unknown
    uint64_t uiUnknown188; // meaning unknown
    uint64_t uiUnknown190; // meaning unknown
    // Range and fade member names inferred from SetRange and IsVisible.
    float nearDistance, farDistance, currentFade;
};

// Stands in for the lambda of the caller in Interface3DRenderer.cpp (its compiler-generated name).
struct lambda_e1396b870cd182d102e4ddd0acf253e1
{
    void operator()(NiNode* node) const
    {
        if (node->m_uFlags.Get(14)) {
            BSFadeNode* fade = node->IsFadeNode();
            if (fade) {
                fade->currentFade = 1.0f;
                fade->m_uFlags.Set(0x800);
                fade->m_kWorldBound.m_fRadius = 1.0f;
            }
        }
    }
};

namespace BSVisit
{
    enum BSVisitControl { Continue, Stop };

    // src: PC_PDB_2019 0x140aeb4f0
    template <class Visitor>
    BSVisitControl TraverseScenegraphNodes(NiAVObject* ap3D, const Visitor& visitor)
    {
        BSVisitControl control = Continue;
        if (ap3D) {
            NiNode* node = ap3D->IsNode();
            if (node) {
                visitor(node);
                const unsigned int count = node->m_kChildren.m_usSize;
                for (unsigned int i = 0; i < count && control != Stop; ++i) {
                    NiAVObject* child = node->m_kChildren.m_pBase[i].m_pObject;
                    if (child)
                        control = TraverseScenegraphNodes(child, visitor);
                }
            }
        }
        return control;
    }

    template BSVisitControl TraverseScenegraphNodes(NiAVObject*, const lambda_e1396b870cd182d102e4ddd0acf253e1&);
}
}   // namespace ns_BSVisit_TraverseScenegraphNodes_lambda_e1396b87

// @f4 0x140aeb5f0
namespace ns_BSTArray_Interface3D_Renderer_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_Interface3D_Renderer_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_Interface3D_Renderer_BSTArrayHeapAllocator_ctor

// @f4 0x140aeb610
namespace ns_BSTArray_Interface3D_Renderer_LightParams_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_Interface3D_Renderer_LightParams_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_Interface3D_Renderer_LightParams_BSTArrayHeapAllocator_ctor

// @f4 0x140aeb630
namespace ns_BSTArray_UIShaderFXInfo_BSTAlignedHeapArrayAllocator_16_Allocator_ctor {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTAlignedHeapArrayAllocatorBase_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* BSTArray_UIShaderFXInfo_BSTAlignedHeapArrayAllocator_16_Allocator_ctor(RecordArray* self)
{
    BSTAlignedHeapArrayAllocatorBase_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace ns_BSTArray_UIShaderFXInfo_BSTAlignedHeapArrayAllocator_16_Allocator_ctor

// @f4 0x140aeb650
namespace ns_BSTArray_NiPointer_BSGeometry_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_NiPointer_BSGeometry_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_NiPointer_BSGeometry_BSTArrayHeapAllocator_ctor

// @f4 0x140aeb7b0
namespace ns_BSTArray_Interface3D_Renderer_BSTArrayHeapAllocator_dtor {
struct Interface3D_Renderer;  // Interface3D::Renderer
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<Interface3D::Renderer*, BSTArrayHeapAllocator>
struct Interface3D_RendererPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_Interface3D_Renderer_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void Interface3D_RendererPtrArray::BSTArray_Interface3D_Renderer_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_Interface3D_Renderer_BSTArrayHeapAllocator_dtor

// @f4 0x140aeb880
namespace ns_BSTArray_UIShaderFXInfo_BSTAlignedHeapArrayAllocator_16_Allocator_dtor {
struct Holder
{
    void* resource;
    uint8_t unknown008[0x8];
    uint32_t value;
};

void BSTAlignedHeapArrayAllocatorBase_Deallocate(Holder* holder);
void BSTArrayBase_dtor(uint32_t* value);
void BSTAlignedHeapArrayAllocatorBase_dtor(Holder* holder);

void BSTArray_UIShaderFXInfo_BSTAlignedHeapArrayAllocator_16_Allocator_dtor(Holder* holder)
{
    if (holder->resource != NULL)
    {
        BSTAlignedHeapArrayAllocatorBase_Deallocate(holder);
        holder->value = 0;
    }
    BSTArrayBase_dtor(&holder->value);
    BSTAlignedHeapArrayAllocatorBase_dtor(holder);
}
}   // namespace ns_BSTArray_UIShaderFXInfo_BSTAlignedHeapArrayAllocator_16_Allocator_dtor

// @f4 0x140aeb8c0
namespace ns_BSTArray_NiPointer_BSGeometry_BSTArrayHeapAllocator_dtor {
struct RefBase {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem { RefBase* obj; };

struct ScrapArr {
    Elem* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArrayHeapAllocator_dtor();
    void BSTArray_NiPointer_BSGeometry_BSTArrayHeapAllocator_dtor();
};

void BSTArrayBase_dtor(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr::BSTArray_NiPointer_BSGeometry_BSTArrayHeapAllocator_dtor() {
    Elem* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        BSTArrayHeapAllocator_Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(&size);
    BSTArrayHeapAllocator_dtor();
}
}   // namespace ns_BSTArray_NiPointer_BSGeometry_BSTArrayHeapAllocator_dtor

// @f4 0x140aeb970
namespace ns_Interface3D_Renderer_LightParams_dtor {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};
// Two reference-counted pointers at +0x18 and +0x20; Interface3D_Renderer_LightParams_dtor releases them last to first.
struct PointersAt18
{
	void*                  unk00;     // 00
	void*                  unk08;     // 08
	void*                  unk10;     // 10
	NiPointer<NiRefObject> m_first;   // 18
	NiPointer<NiRefObject> m_second;  // 20

	void Interface3D_Renderer_LightParams_dtor();
};

void PointersAt18::Interface3D_Renderer_LightParams_dtor()
{
	m_second.Release();
	m_first.Release();
}
}   // namespace ns_Interface3D_Renderer_LightParams_dtor

// @f4 0x140aeb9c0
namespace ns_NiPointer_ShadowSceneNode_operator_assign {
// src: modding community (NiRefObject: virtual destructor, DeleteThis at slot 1, reference count at +8)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: modding community (NiPointer: one counted reference)
struct NiPointer {
    NiRefObject* object;
};

// src: reasoned name (NiPointer<T>::operator=(T*), one instance of the template). Takes a reference to other,
// stores it and drops the old reference, deleting the old object when it was the last.
NiPointer* NiPointer_ShadowSceneNode_operator_assign(NiPointer* self, NiRefObject* other)
{
    NiRefObject* old = self->object;
    if (old != other) {
        if (other) {
            _InterlockedIncrement(&other->refCount);
        }
        self->object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->DeleteThis();
        }
    }
    return self;
}
}   // namespace ns_NiPointer_ShadowSceneNode_operator_assign

// @f4 0x140aebae0
namespace ns_std_Func_class_operator_call_Interface3D_Renderer {
// std::_Func_class<void, Interface3D::Renderer *>::operator()
// src: PDB 1.10.155

namespace Interface3D
{
// src: PDB 1.10.155
class Renderer;
} // namespace Interface3D

// Type-erased target of a std::function<void(Interface3D::Renderer *)>.
// The virtual slots follow std::_Func_base of this toolset: _Copy, _Move, _Do_call, _Target_type, _Delete_this.
class RendererCallableBase
{
public:
	virtual RendererCallableBase* Copy(void* where) = 0;
	virtual RendererCallableBase* Move(void* where) = 0;
	virtual void DoCall(Interface3D::Renderer*& renderer) = 0;
	virtual const std::type_info& TargetType() const = 0;
	virtual void DeleteThis(bool deallocate) = 0;
};

// std::function<void(Interface3D::Renderer *)>: inline storage for a small target, then the target itself.
class RendererCallable
{
public:
	void operator()(Interface3D::Renderer* renderer) const;

	void* m_storage[3];
	RendererCallableBase* m_impl;
};

void RendererCallable::operator()(Interface3D::Renderer* renderer) const
{
	RendererCallableBase* const impl = m_impl;
	if (impl == nullptr)
		std::_Xbad_function_call();
	impl->DoCall(renderer);
}
}   // namespace ns_std_Func_class_operator_call_Interface3D_Renderer

// @f4 0x140aebb10
namespace ns_Interface3D_Renderer_LightParams_scalar_deleting_dtor {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x18];
    Object3* m18; // +0x18
    Object2* m20; // +0x20
};

struct Object2
{
    virtual void vf0();
    virtual void vf1(int);
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* Interface3D_Renderer_LightParams_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    if (apArg1->m20 != 0)
    {
        Object2* value = apArg1->m20;
        long count0 = _InterlockedDecrement((long*)&apArg1->m20->m8);
        if (count0 == 0)
        {
            value->vf1(apArg2);
        }
    }
    if (apArg1->m18 != 0)
    {
        Object3* value2 = apArg1->m18;
        if (_InterlockedDecrement((long*)&apArg1->m18->m8) == 0)
        {
            value2->vf1();
        }
    }
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_Interface3D_Renderer_LightParams_scalar_deleting_dtor

// @f4 0x140aebba0
namespace ns_Interface3D_Renderer_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void Interface3D_Renderer_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* Interface3D_Renderer_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Interface3D_Renderer_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_Interface3D_Renderer_scalar_deleting_dtor

// @f4 0x140aebc10
namespace ns_BSTArray_Interface3D_Renderer_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Interface3D_Renderer_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_Interface3D_Renderer_BSTArrayHeapAllocator_Add

// @f4 0x140aebc70
namespace ns_BSTArray_Interface3D_Renderer_LightParams_BSTArrayHeapAllocator_Add {
struct Object;
struct Arg1;
struct Elem2_0;
struct Type3_18;
struct Type4_20;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
	char pad14[0x4];
	Type3_18* p18;
	Type4_20* p20;
};

struct Elem2_0
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
	unsigned int u10;
	char pad14[0x4];
	Type3_18* p18;
	Type4_20* p20;
};

struct Type3_18
{
	char pad00[0x8];
	volatile long u8;
};

struct Type4_20
{
	char pad00[0x8];
	volatile long u8;
};

unsigned int BSTArray_Interface3D_Renderer_LightParams_BSTArrayHeapAllocator_Add(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm18, v0, 0x28);
	unsigned int v1 = (unsigned int)r0;
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem2_0* v2 = (Elem2_0*)&((Elem2_0*)apThis->k0.data)[(unsigned __int64)v1];
	if (v2)
	{
	v2->u0 = apArg1->u0;
	v2->u4 = apArg1->u4;
	v2->u8 = apArg1->u8;
	v2->uc = apArg1->uc;
	v2->u10 = apArg1->u10;
	v2->p18 = apArg1->p18;
	Type3_18* v3 = (Type3_18*)apArg1->p18;
	if (v3)
	{
	_InterlockedIncrement(&v3->u8);
	}
	v2->p18 = v3;
	v2->p20 = apArg1->p20;
	Type4_20* v4 = (Type4_20*)apArg1->p20;
	if (v4)
	{
	_InterlockedIncrement(&v4->u8);
	}
	v2->p20 = v4;
	}
	}
	return v1;
}
}   // namespace ns_BSTArray_Interface3D_Renderer_LightParams_BSTArrayHeapAllocator_Add

// @f4 0x140aebd30
namespace ns_BSTArray_UIShaderFXInfo_BSTAlignedHeapArrayAllocator_16_Allocator_Add {
template <uint32_t Alignment>
class BSTAlignedHeapArrayAllocator
{
public:
    struct AllocatorFunctor : public BSTArrayBase::IAllocatorFunctor
    {
        AllocatorFunctor(BSTAlignedHeapArrayAllocator* allocator) : allocator(allocator) {}
        bool Allocate(uint32_t count, uint32_t itemSize);
        bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
        void Deallocate();

        BSTAlignedHeapArrayAllocator* allocator;
    };

    void* data;         // 0x00
    uint32_t capacity;  // 0x08
};

struct Element
{
    __m128 row[5];
};

class AlignedArray : public BSTAlignedHeapArrayAllocator<16>
{
public:
    uint32_t BSTArray_UIShaderFXInfo_BSTAlignedHeapArrayAllocator_16_Allocator_Add(const Element* element);

    BSTArrayBase base;  // 0x10
};

uint32_t AlignedArray::BSTArray_UIShaderFXInfo_BSTAlignedHeapArrayAllocator_16_Allocator_Add(const Element* element)
{
    uint32_t cap = capacity;
    AllocatorFunctor functor(this);
    uint32_t index = base.AddUninitialized(functor, cap, sizeof(Element));
    if (index != 0xffffffff)
        new ((Element*)data + index) Element(*element);
    return index;
}
}   // namespace ns_BSTArray_UIShaderFXInfo_BSTAlignedHeapArrayAllocator_16_Allocator_Add

// @f4 0x140aebdb0
namespace ns_BSTArray_NiPointer_BSGeometry_BSTArrayHeapAllocator_Add {
// The same machine code as BSTArray<NiPointer<NiAVObject>,BSTArrayHeapAllocator>::Add(NiPointer<NiAVObject>&) (0x140174a10); the declarations below are named after that copy's types.

// The base of reference-counted engine objects.  src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }

    long refCount;
};

// src: RTTI (class key)
class NiAVObject : public NiRefObject {
};

// A counted reference to a NiRefObject.  src: modding community (Buffout 4 PDB)
template <class T>
class NiPointer {
public:
    NiPointer(const NiPointer& other) : object(other.object)
    {
        T* pointer = other.object;
        if (pointer) {
            pointer->IncRefCount();
        }
        object = pointer;
    }

    T* object;
};

// BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator>
struct NiAVObjectNiPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_NiPointer_BSGeometry_BSTArrayHeapAllocator_Add(const NiPointer<NiAVObject>& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item (one more reference) at the end; returns its index, or -1 when the block could not grow.
uint32_t NiAVObjectNiPtrArray::BSTArray_NiPointer_BSGeometry_BSTArrayHeapAllocator_Add(const NiPointer<NiAVObject>& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(NiPointer<NiAVObject>));
    if (index != (uint32_t)-1) {
        new (&static_cast<NiPointer<NiAVObject>*>(data)[index]) NiPointer<NiAVObject>(item);
    }
    return index;
}
}   // namespace ns_BSTArray_NiPointer_BSGeometry_BSTArrayHeapAllocator_Add

// @f4 0x140aebe20
namespace ns_BSTArray_Interface3D_Renderer_BSTArrayHeapAllocator_AddUninitialized {
struct Interface3D_Renderer;  // Interface3D::Renderer

// BSTArray<Interface3D::Renderer*, BSTArrayHeapAllocator>
struct Interface3D_RendererPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t Interface3D_RendererPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(Interface3D_Renderer*));
}
}   // namespace ns_BSTArray_Interface3D_Renderer_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x140aebe60
namespace ns_BSTArray_AddUninitialized_Interface3DRenderer {
// A BSTArray of 0x28-byte items on the engine heap (allocator at +0, count at +0x10).
struct HeapArray28 : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T>::AddUninitialized, one instance of the template). Makes room for one more
// 0x28-byte item through the heap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized_Interface3DRenderer(HeapArray28* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, 0x28);
}
}   // namespace ns_BSTArray_AddUninitialized_Interface3DRenderer

// @f4 0x140aebea0
namespace ns_BSTArray_AddUninitialized_Interface3DRenderer_2 {
// src: RTTI (BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor): an array allocator for 16-byte aligned heap
// blocks, with its functor.
template <uint32_t Alignment>
class BSTAlignedHeapArrayAllocator {
public:
    struct AllocatorFunctor : BSTArrayBase::IAllocatorFunctor {
        AllocatorFunctor(BSTAlignedHeapArrayAllocator* allocator) : allocator(allocator) {}
        bool Allocate(uint32_t count, uint32_t itemSize);
        bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
        void Deallocate();

        BSTAlignedHeapArrayAllocator* allocator;
    };

    void* data;         // 00
    uint32_t capacity;  // 08
};

// A BSTArray on 16-byte aligned heap blocks, seen as its allocator and base parts.
struct AlignedHeapArrayParts {
    BSTAlignedHeapArrayAllocator<16> allocator;  // 00
    BSTArrayBase base;                           // 10
};

// src: reasoned name (BSTArray<T, BSTAlignedHeapArrayAllocator<16>>::AddUninitialized, one instance of the
// template). Makes room for one more 0x50-byte item and returns its index, or -1.
uint32_t BSTArray_AddUninitialized_Interface3DRenderer_2(AlignedHeapArrayParts* array)
{
    uint32_t capacity = array->allocator.capacity;
    BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor allocator(&array->allocator);
    return array->base.AddUninitialized(allocator, capacity, 0x50);
}
}   // namespace ns_BSTArray_AddUninitialized_Interface3DRenderer_2

// @f4 0x140aebee0
namespace ns_BSTArray_NiPointer_BSGeometry_BSTArrayHeapAllocator_AddUninitialized {
struct NiPointerBSGeometry;  // NiPointer<BSGeometry>

// BSTArray<NiPointer<BSGeometry>, BSTArrayHeapAllocator>
struct NiPointerBSGeometryArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerBSGeometryArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<BSGeometry>) */);
}
}   // namespace ns_BSTArray_NiPointer_BSGeometry_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x140aebf20
namespace ns_BSTArray_Interface3D_Renderer_BSTArrayHeapAllocator_Clear {
struct Interface3D_Renderer;  // Interface3D::Renderer

// BSTArray<Interface3D::Renderer*, BSTArrayHeapAllocator>
struct Interface3D_RendererPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void Interface3D_RendererPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Interface3D_Renderer_BSTArrayHeapAllocator_Clear

// @f4 0x140aebfe0
namespace ns_BSTArray_UIShaderFXInfo_BSTAlignedHeapArrayAllocator_16_Allocator_Clear {
struct ScratchBuffer
{
    void* data;
    size_t capacity;
    uint32_t used;
};

void BSTAlignedHeapArrayAllocatorBase_Deallocate(ScratchBuffer* buffer);

void BSTArray_UIShaderFXInfo_BSTAlignedHeapArrayAllocator_16_Allocator_Clear(ScratchBuffer* buffer, bool releaseStorage)
{
    if (buffer->data)
    {
        if (releaseStorage)
            BSTAlignedHeapArrayAllocatorBase_Deallocate(buffer);
        buffer->used = 0;
    }
}
}   // namespace ns_BSTArray_UIShaderFXInfo_BSTAlignedHeapArrayAllocator_16_Allocator_Clear
