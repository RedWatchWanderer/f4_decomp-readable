// Functions of bshavok/bhkUtilFunctions in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>
#include "Setting.h"

// @f4 0x141d8e900
namespace ns_bhkUtilFunctions_MoveFirstCollisionObjectToRoot {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3& operator=(const NiPoint3& p)
    {
        x = p.x;
        y = p.y;
        z = p.z;
        return *this;
    }
};

struct __declspec(align(16)) NiRow {
    float x, y, z, w;
    void Set(float newX, float newY, float newZ, float newW)
    {
        x = newX;
        y = newY;
        z = newZ;
        w = newW;
    }
};

class NiMatrix3 {
public:
    NiRow row[3];
    NiMatrix3& operator=(const NiMatrix3& other)
    {
        for (int i = 0; i < 3; ++i) {
            const NiRow& source = other.row[i];
            row[i].Set(source.x, source.y, source.z, source.w);
        }
        return *this;
    }
};

struct NiTransform {
    NiMatrix3 rotate;
    NiPoint3 translate;
    float scale;
};

class NiNode;
class NiAVObject;

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    unsigned int m_uiRefCount;
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount()
    {
        unsigned int newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if (newRefCount == 0)
            DeleteThis();
    }
};

template <class T> class NiPointer {
public:
    T* m_pObject;
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    NiPointer& operator=(T* const& pObject)
    {
        T* pOld = m_pObject;
        if (pOld != pObject) {
            if (pObject)
                pObject->IncRefCount();
            m_pObject = pObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
};

class NiObject : public NiRefObject {
public:
    virtual const void* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void Virtual0A();
    virtual void Virtual0B();
    virtual void Virtual0C();
    virtual void Virtual0D();
    virtual void Virtual0E();
    virtual void Virtual0F();
    virtual void Virtual10();
    virtual void Virtual11();
    virtual void Virtual12();
    virtual void Virtual13();
    virtual void Virtual14();
    virtual void Virtual15();
    virtual void Virtual16();
    virtual void Virtual17();
    virtual void Virtual18();
    virtual void Virtual19();
    virtual void Virtual1A();
    virtual void Virtual1B();
    virtual void Virtual1C();
    virtual void Virtual1D();
    virtual void Virtual1E();
    virtual void Virtual1F();
    virtual void Virtual20();
    virtual void Virtual21();
    virtual void Virtual22();
    virtual void Virtual23();
    virtual void Virtual24();
    virtual void Virtual25();
    virtual void Virtual26();
    virtual void Virtual27();
};

class NiCollisionObject : public NiObject {
public:
    NiAVObject* m_pkSceneObject;
    NiAVObject* GetSceneGraphObject() const { return m_pkSceneObject; }
    virtual void SetSceneGraphObject(NiAVObject* pkSceneObject);
};

class NiAVObject : public NiObject {
public:
    char pad18[0x30 - 0x18];
    NiTransform m_kLocal;
    char pad70[0x100 - 0x70];
    NiPointer<NiCollisionObject> m_spCollisionObject;
    unsigned long long m_uFlags;
    void SetBit(bool bVal, unsigned long long uMask)
    {
        if (bVal)
            m_uFlags |= uMask;
        else
            m_uFlags &= ~uMask;
    }
    void SetCollisionObject(NiCollisionObject* pkCollisionObject);
};

class NiNode : public NiAVObject {
};

inline void NiAVObject::SetCollisionObject(NiCollisionObject* pkCollisionObject)
{
    m_spCollisionObject = pkCollisionObject;
    if (m_spCollisionObject && m_spCollisionObject->GetSceneGraphObject() != this)
        m_spCollisionObject->SetSceneGraphObject(this);
}

extern const NiPoint3 NiPoint3_ZERO_2;      // NiPoint3::ZERO
extern const NiMatrix3 NiMatrix3_IDENTITY;     // NiMatrix3::IDENTITY

struct FindFirstCollisionObject {
    NiCollisionObject** ppCollisionObject;
};
extern void BSVisit_TraverseScenegraphNPCollision_lambda_da74148e(NiAVObject*, FindFirstCollisionObject&);

namespace bhkUtilFunctions {
// src: PC_PDB_2019 0x141d8e900
void MoveFirstCollisionObjectToRoot(NiAVObject& arRootObj, NiAVObject* apRootToProcessFrom)
{
    NiNode* pRoot = arRootObj.IsNode();
    if (pRoot) {
        if (!apRootToProcessFrom)
            apRootToProcessFrom = &arRootObj;
        NiCollisionObject* pCollisionObject = 0;
        FindFirstCollisionObject functor = { &pCollisionObject };
        BSVisit_TraverseScenegraphNPCollision_lambda_da74148e(apRootToProcessFrom, functor);
        NiAVObject* pOwner = pCollisionObject ? pCollisionObject->GetSceneGraphObject() : 0;
        if (pOwner && pCollisionObject->GetSceneGraphObject() != pRoot) {
            pRoot->m_spCollisionObject = pCollisionObject;
            if (pRoot->m_spCollisionObject && pRoot->m_spCollisionObject->GetSceneGraphObject() != pRoot)
                pRoot->m_spCollisionObject->SetSceneGraphObject(pRoot);
            pOwner->SetCollisionObject(0);
            pOwner->m_kLocal.rotate = NiMatrix3_IDENTITY;
            pOwner->m_kLocal.translate = NiPoint3_ZERO_2;
            pOwner->SetBit(true, 2);
            pOwner->SetBit(true, 4);
            pOwner->SetBit(false, 0x10);
        }
    }
}
}
}   // namespace ns_bhkUtilFunctions_MoveFirstCollisionObjectToRoot

// @f4 0x141d91140
namespace ns_BSTBTreePolicy_IterateNode_bhkUtilFunctions {
int lambda_352b0f28_operator_call(void* a, uint32_t b);

struct Node {
    uint32_t items[8];
    Node* kids[1];
};

int BSTBTreePolicy_IterateNode_bhkUtilFunctions(Node* node, void** arg)
{
    uint32_t count = *(uint32_t*)((uint8_t*)node + 0x68);
    int r = 1;
    if (count != 0)
    {
        Node** kid = (Node**)((uint8_t*)node + 0x20);
        uint32_t* item = (uint32_t*)node;
        do
        {
            if (*kid)
            {
                r = BSTBTreePolicy_IterateNode_bhkUtilFunctions(*kid, arg);
                if (r != 1)
                    return r;
            }
            r = lambda_352b0f28_operator_call(*arg, *item);
            if (r != 1)
                return r;
            item++;
            kid++;
            count--;
        } while (count != 0);
        if (*kid)
            r = BSTBTreePolicy_IterateNode_bhkUtilFunctions(*kid, arg);
        return r;
    }
    return 1;
}
}   // namespace ns_BSTBTreePolicy_IterateNode_bhkUtilFunctions

// @f4 0x141d911d0
namespace ns_BSTScatterTableBase_KillTable_void_MaterialData_u_short_bool {
extern "C" void ScrapHeap_Deallocate(void* alloc, void* ptr);
struct Entry {
    uint64_t key;
    uint64_t val;
    Entry* next;
};
struct Map {
    uint32_t u0;
    uint32_t cap;
    uint32_t freeCount;
    uint32_t cursor;
    uint64_t u10;
    void* alloc;
    Entry* entries;
};
typedef void (*DestroyFn)(void*, void*);
void BSTScatterTableBase_KillTable_void_MaterialData_u_short_bool(Map* m, DestroyFn fn, bool freeMem) {
    Entry* e = m->entries;
    if (e) {
        uint32_t n = m->cap;
        while (n) {
            --n;
            if (e->next) {
                fn(&e->key, &e->val);
                e->next = 0;
            }
            ++e;
        }
        if (freeMem) {
            ScrapHeap_Deallocate(m->alloc, m->entries);
            m->cap = 0;
            m->entries = 0;
        }
    } else {
        m->cap = 0;
    }
    m->freeCount = m->cap;
    m->cursor = m->cap;
}
}   // namespace ns_BSTScatterTableBase_KillTable_void_MaterialData_u_short_bool

// @f4 0x141d913f0
namespace ns_BSTScatterTableBase_SetAtImpl_bhkUtilFunctions {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_bhkUtilFunctions(ScatterTable* table);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_bhkUtilFunctions(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_bhkUtilFunctions(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_bhkUtilFunctions(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_bhkUtilFunctions(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_bhkUtilFunctions

// @f4 0x141d91ef0
namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_a13dde30 {
struct SceneObject;
struct SceneNode;

// Reference-counted base: the count follows the vtable and slot 1 frees the object.
struct RefCountedObject
{
    virtual ~RefCountedObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0)
            DeleteThis();
    }

    long refCount;
};

// The object attached to a scene object at 0x100; it points back at its owner.
struct AttachedObject : RefCountedObject
{
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void Slot58();
    virtual void Slot60();
    virtual void Slot68();
    virtual void Slot70();
    virtual void Slot78();
    virtual void Slot80();
    virtual void Slot88();
    virtual void Slot90();
    virtual void Slot98();
    virtual void SlotA0();
    virtual void SlotA8();
    virtual void SlotB0();
    virtual void SlotB8();
    virtual void SlotC0();
    virtual void SlotC8();
    virtual void SlotD0();
    virtual void SlotD8();
    virtual void SlotE0();
    virtual void SlotE8();
    virtual void SlotF0();
    virtual void SlotF8();
    virtual void Slot100();
    virtual void Slot108();
    virtual void Slot110();
    virtual void Slot118();
    virtual void Slot120();
    virtual void Slot128();
    virtual void Slot130();
    virtual void Slot138();
    virtual void SetOwner(SceneObject* owner);

    SceneObject* owner;
};

struct SceneObject : RefCountedObject
{
    virtual void Slot10();
    virtual void Slot18();
    virtual SceneNode* AsNode();

    void ClearAttached()
    {
        AttachedObject* old = attached;
        if (old != NULL)
        {
            attached = NULL;
            old->DecRefCount();
        }
        if (attached != NULL && attached->owner != this)
            attached->SetOwner(this);
    }

    uint8_t unknown010[0xF0];
    AttachedObject* attached;
};

struct SceneNode : SceneObject
{
    uint8_t unknown108[0x20];
    SceneObject** children;
    unsigned short capacity;
    unsigned short childCount;
};

int BSVisit_TraverseScenegraphAVObjects_lambda_a13dde30(SceneObject* object, void* context)
{
    int result = 0;
    if (object != NULL)
    {
        object->ClearAttached();

        SceneNode* node = object->AsNode();
        if (node != NULL)
        {
            unsigned int count = node->childCount;
            for (unsigned int i = 0; i < count && result != 1; ++i)
            {
                SceneObject* child = node->children[i];
                result = BSVisit_TraverseScenegraphAVObjects_lambda_a13dde30(child, context);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_a13dde30

// @f4 0x141d91fe0
namespace ns_BSVisit_TraverseScenegraphAVObjects_ScaleDynamicMassFunctor {
// src: PC_PDB_2019 0x141d91fe0
// BSVisit::TraverseScenegraphAVObjects<`anonymous namespace'::ScaleDynamicMassFunctor>: visits an object and,
// for a node, every child depth-first until the functor stops; this functor scales the mass of each dynamic body.

class NiNode;
class NiAVObject;

// src: modding community (NiObject virtuals: GetRTTI, then IsNode const / non-const)
class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const void* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
};

class NiAVObject : public NiObject
{
};

// src: modding community (NiPointer<T>)
template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (NiTObjectArray<NiPointer<NiAVObject> >, reduced)
template <class T>
class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();

    unsigned short GetSize() const { return m_usSize; }
    T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }

    T* m_pBase;                  // 08
    unsigned short m_usMaxSize;  // 10
    unsigned short m_usSize;     // 12
};

// src: modding community (NiNode: the children array at +0x120)
class NiNode : public NiAVObject
{
public:
    char unk008[0x120 - 0x8];
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;   // 120
};

// src: PC_PDB_2019 (bhkNPCollisionObject)
class bhkNPCollisionObject
{
public:
    static bhkNPCollisionObject* GetbhkNPCollisionObject(NiAVObject* apObject);
    float GetMass() const;
    bool SetMass(float afMass);
    bool IsBodyStaticOrKeyframed() const;
};

namespace BSVisit
{
    // src: PC_PDB_2019 (BSVisit::BSVisitControl)
    enum BSVisitControl
    {
        kContinue = 0,
        kStop = 1
    };

    template <class Functor>
    BSVisitControl TraverseScenegraphAVObjects(NiAVObject* apObject, Functor& arFunctor);
}

namespace
{
    // src: PC_PDB_2019 (`anonymous namespace'::ScaleDynamicMassFunctor)
    struct ScaleDynamicMassFunctor
    {
        BSVisit::BSVisitControl operator()(NiAVObject* apObject)
        {
            bhkNPCollisionObject* pCollision = bhkNPCollisionObject::GetbhkNPCollisionObject(apObject);
            float fMass = pCollision->GetMass();
            if (!pCollision->IsBodyStaticOrKeyframed() && fMass > 0.0f)
                pCollision->SetMass(fMass * fScale);
            return BSVisit::kContinue;
        }

        float fScale;
    };
}

namespace BSVisit
{
    template <class Functor>
    BSVisitControl TraverseScenegraphAVObjects(NiAVObject* apObject, Functor& arFunctor)
    {
        BSVisitControl eResult = kContinue;
        if (apObject) {
            eResult = arFunctor(apObject);
            if (eResult == kContinue) {
                NiNode* pNode = apObject->IsNode();
                if (pNode) {
                    unsigned int uiCount = pNode->m_kChildren.GetSize();
                    for (unsigned int i = 0; i < uiCount && eResult != kStop; ++i)
                        eResult = TraverseScenegraphAVObjects(pNode->m_kChildren.GetAt(i), arFunctor);
                }
            }
        }
        return eResult;
    }

    template BSVisitControl TraverseScenegraphAVObjects<ScaleDynamicMassFunctor>(NiAVObject* apObject,
                                                                                 ScaleDynamicMassFunctor& arFunctor);
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjects_ScaleDynamicMassFunctor

// @f4 0x141d920c0
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_05a06b36 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int lambda_05a06b36_operator_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_05a06b36(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = lambda_05a06b36_operator_call(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_05a06b36(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_05a06b36

// @f4 0x141d921a0
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_4187f77e {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int lambda_4187f77e_operator_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_4187f77e(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = lambda_4187f77e_operator_call(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_4187f77e(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_4187f77e

// @f4 0x141d92280
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_55b07c92 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int lambda_55b07c92_operator_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_55b07c92(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = lambda_55b07c92_operator_call(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_55b07c92(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_55b07c92

// @f4 0x141d92360
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_65a5f2f2 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int lambda_65a5f2f2_operator_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_65a5f2f2(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = lambda_65a5f2f2_operator_call(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_65a5f2f2(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_65a5f2f2

// @f4 0x141d92440
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_78fd6051 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int lambda_78fd6051_operator_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_78fd6051(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = lambda_78fd6051_operator_call(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_78fd6051(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_78fd6051

// @f4 0x141d92520
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_93666d3a {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int lambda_93666d3a_operator_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_93666d3a(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = lambda_93666d3a_operator_call(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_93666d3a(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_93666d3a

// @f4 0x141d92600
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_9472f4b7 {
struct Context
{
    void* registry;
};

class Attached
{
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24();
    virtual void* Query();      // 0xc8
};

class Node
{
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual Node* AsNode();       // 0x20

    char pad[0x100 - 8];
    Attached* attached;           // 0x100
    char pad2[0x128 - 0x108];
    Node** children;              // 0x128
    char pad3[0x132 - 0x130];
    uint16_t childCount;                    // 0x132
};

void** BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_32_Reserve(void* registry);

int BSVisit_TraverseScenegraphNPCollision_lambda_9472f4b7(Node* node, Context* ctx)
{
    uint32_t i = 0;
    int result = 0;
    if (node)
    {
        Attached* a = node->attached;
        if (a)
        {
            if (a->Query())
            {
                void** slot = BSTObjectArena_bhkNPCollisionObject_BSTObjectArenaScrapAlloc_32_Reserve(ctx->registry);
                if (slot)
                    *slot = a;
            }
        }
        Node* n = node->AsNode();
        if (n)
        {
            uint32_t count = n->childCount;
            if (count)
            {
                do
                {
                    if (result == 1)
                        break;
                    Node* child = n->children[i];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_9472f4b7(child, ctx);
                    ++i;
                } while (i < count);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_9472f4b7

// @f4 0x141d926d0
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_a6a52f4f {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int lambda_a6a52f4f_operator_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_a6a52f4f(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = lambda_a6a52f4f_operator_call(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_a6a52f4f(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_a6a52f4f

// @f4 0x141d927b0
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_b2064e20 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int lambda_b2064e20_operator_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_b2064e20(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = lambda_b2064e20_operator_call(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_b2064e20(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_b2064e20

// @f4 0x141d92890
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_b4a1bce6 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int lambda_b4a1bce6_operator_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_b4a1bce6(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = lambda_b4a1bce6_operator_call(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_b4a1bce6(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_b4a1bce6

// @f4 0x141d92970
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_cbe814fe {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int lambda_cbe814fe_operator_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_cbe814fe(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = lambda_cbe814fe_operator_call(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_cbe814fe(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_cbe814fe

// @f4 0x141d92a50
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_da74148e {
namespace BSVisit
{
enum BSVisitControl
{
    kContinue = 0,
    kStop = 1,
    kSkipChildren = 2
};
}

class NiNode;
class bhkNPCollisionObject;

class NiCollisionObject
{
public:
    virtual ~NiCollisionObject();
    virtual void CollisionReserved00();
    virtual void CollisionReserved01();
    virtual void CollisionReserved02();
    virtual void CollisionReserved03();
    virtual void CollisionReserved04();
    virtual void CollisionReserved05();
    virtual void CollisionReserved06();
    virtual void CollisionReserved07();
    virtual void CollisionReserved08();
    virtual void CollisionReserved09();
    virtual void CollisionReserved10();
    virtual void CollisionReserved11();
    virtual void CollisionReserved12();
    virtual void CollisionReserved13();
    virtual void CollisionReserved14();
    virtual void CollisionReserved15();
    virtual void CollisionReserved16();
    virtual void CollisionReserved17();
    virtual void CollisionReserved18();
    virtual void CollisionReserved19();
    virtual void CollisionReserved20();
    virtual void CollisionReserved21();
    virtual void CollisionReserved22();
    virtual void CollisionReserved23();
    virtual bhkNPCollisionObject* AsbhkNPCollisionObject();
};

class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void ObjectReserved01();
    virtual void ObjectReserved02();
    virtual void ObjectReserved03();
    virtual NiNode* IsNode();

    uint8_t ucObjectData[0xF8];
    NiCollisionObject* m_spCollisionObject;
};

class NiTObjectArray
{
public:
    NiAVObject** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;

    uint16_t GetSize() const { return m_usSize; }
    NiAVObject* GetAt(uint32_t uiIndex) const { return m_pBase[uiIndex]; }
};

class NiNode : public NiAVObject
{
public:
    uint8_t ucNodeData[0x20];
    NiTObjectArray m_children;
};

// Visitor that records the first collision object it is shown and stops the traversal there.
struct FindNPCollisionVisitor
{
    NiCollisionObject** ppCollisionObject;

    BSVisit::BSVisitControl operator()(NiCollisionObject* apCollisionObject) const
    {
        *ppCollisionObject = apCollisionObject;
        return *ppCollisionObject != 0 ? BSVisit::kStop : BSVisit::kContinue;
    }
};

// src: PC_PDB_2019 0x141d92a50
BSVisit::BSVisitControl BSVisit_TraverseScenegraphNPCollision_lambda_da74148e(NiAVObject* apAVObject, const FindNPCollisionVisitor& visitor)
{
    BSVisit::BSVisitControl eResult = BSVisit::kContinue;
    if (apAVObject)
    {
        NiCollisionObject* pCollisionObject = apAVObject->m_spCollisionObject;
        if (pCollisionObject && pCollisionObject->AsbhkNPCollisionObject())
        {
            eResult = visitor(pCollisionObject);
        }
        if (eResult == BSVisit::kSkipChildren)
        {
            eResult = BSVisit::kContinue;
        }
        else
        {
            NiNode* pNode = apAVObject->IsNode();
            if (pNode)
            {
                uint32_t uiCount = pNode->m_children.GetSize();
                for (uint32_t i = 0; i < uiCount && eResult != BSVisit::kStop; ++i)
                {
                    eResult = BSVisit_TraverseScenegraphNPCollision_lambda_da74148e(pNode->m_children.GetAt(i), visitor);
                }
            }
        }
    }
    return eResult;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_da74148e

// @f4 0x141d92b30
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_e0993463 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int lambda_e0993463_operator_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_e0993463(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = lambda_e0993463_operator_call(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_e0993463(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_e0993463

// @f4 0x141d92c10
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_e0a6c0a9 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int lambda_e0a6c0a9_operator_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_e0a6c0a9(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = lambda_e0a6c0a9_operator_call(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_e0a6c0a9(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_e0a6c0a9

// @f4 0x141d92cf0
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_e1fd6e01 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int lambda_e1fd6e01_operator_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_e1fd6e01(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = lambda_e1fd6e01_operator_call(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_e1fd6e01(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_e1fd6e01

// @f4 0x141d92dd0
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_f19d660e {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int lambda_f19d660e_operator_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_f19d660e(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = lambda_f19d660e_operator_call(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_f19d660e(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_f19d660e

// @f4 0x141d92ff0
namespace ns_BSScrapArray_bhkPhysicsSystem_ctor {
class BhkPhysicsSystem;  // bhkPhysicsSystem
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<bhkPhysicsSystem*>: a BSTArray<bhkPhysicsSystem*, BSScrapArrayAllocator>.
class BhkPhysicsSystemPtrScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    BhkPhysicsSystemPtrScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BhkPhysicsSystemPtrScrapArray* BhkPhysicsSystemPtrScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, sizeof(BhkPhysicsSystem*));
    return this;
}
}   // namespace ns_BSScrapArray_bhkPhysicsSystem_ctor

// @f4 0x141d949a0
namespace ns_BSTArray_bhkPhysicsSystem_BSScrapArrayAllocator_AddUninitialized {
// The allocator a scratch array takes its blocks from: block, count and capacity, then two more words.
class BSScrapArrayAllocator
{
public:
    void* data;         // 0x00
    uint32_t count;     // 0x08
    uint32_t unk0C;     // 0x0C
    uint32_t capacity;  // 0x10
    uint32_t unk14;     // 0x14
};

// An array of 8-byte items grown on demand; the element count lives in its base.
class ItemArray : public BSScrapArrayAllocator
{
public:
    BSTArrayBase base;  // 0x18
};

// Adds one uninitialised element and returns its index.
uint32_t BSTArray_bhkPhysicsSystem_BSScrapArrayAllocator_AddUninitialized(ItemArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    return array->base.AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace ns_BSTArray_bhkPhysicsSystem_BSScrapArrayAllocator_AddUninitialized

// @f4 0x141d94a40
namespace ns_BSTArray_bhkPhysicsSystem_BSScrapArrayAllocator_Clear {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    uint8_t pad10[0x8];
    int m18; // +0x18
};

void BSScrapArrayAllocator_Deallocate(Object*, unsigned char);

void BSTArray_bhkPhysicsSystem_BSScrapArrayAllocator_Clear(Object* apArg1, unsigned char apArg2)
{
    if (apArg1->m8 != 0)
    {
        if (apArg2 != 0)
        {
            BSScrapArrayAllocator_Deallocate(apArg1, apArg2);
        }
        apArg1->m18 = 0;
    }
}
}   // namespace ns_BSTArray_bhkPhysicsSystem_BSScrapArrayAllocator_Clear

// @f4 0x141d94a70
namespace ns_BSTArray_AVLevel_BSScrapArrayAllocator_Clear {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    uint8_t pad10[0x8];
    int m18; // +0x18
};

void BSScrapArrayAllocator_Deallocate(Object*, unsigned char);

void BSTArray_AVLevel_BSScrapArrayAllocator_Clear(Object* apArg1, unsigned char apArg2)
{
    if (apArg1->m8 != 0)
    {
        if (apArg2 != 0)
        {
            BSScrapArrayAllocator_Deallocate(apArg1, apArg2);
        }
        apArg1->m18 = 0;
    }
}
}   // namespace ns_BSTArray_AVLevel_BSScrapArrayAllocator_Clear

// @f4 0x141d94b50
namespace ns_BSTScatterTableKernel_GetAt_bhkUtilFunctions_2 {
// src: PC_PDB_2019 0x141d94b50

namespace {
class MaterialData {
public:
    unsigned int a;
    unsigned int b;
};
}

typedef struct {} BSTScatterTableDefaultKVStorage;

template <class T> struct BSTScatterTableDefaultHashPolicy {};

template <class Entry> struct BSTScatterTableScrapAllocator {};

template <class Key, class Hash, class Storage>
struct BSTScatterTableEntry {
    Key key;
    Hash hash;
    unsigned short pad;
    BSTScatterTableEntry* next;
};

template <class Key, class Val, class Storage, class Policy, class Allocator, unsigned int N>
struct BSTScatterTableTraits {
    typedef BSTScatterTableEntry<Key, Val, Storage> EntryType;
};

template <class Traits, unsigned int N>
class BSTScatterTableKernel {
public:
    typedef typename Traits::EntryType Entry;

    unsigned int pad0;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    void* pTerminator;

    Entry const* GetAt(Entry const* apTable, unsigned int aHashValue, MaterialData const& aKey) const;
};

typedef BSTScatterTableTraits<MaterialData, unsigned short, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<MaterialData>,
    BSTScatterTableScrapAllocator<BSTScatterTableEntry<MaterialData, unsigned short, BSTScatterTableDefaultKVStorage> >, 8> Traits8;
typedef BSTScatterTableKernel<Traits8, 8> Kernel8;

Kernel8::Entry const* Kernel8::GetAt(Entry const* apTable, unsigned int aHashValue, MaterialData const& aKey) const
{
    Entry const* result = 0;
    if (apTable) {
        unsigned int idx = aHashValue & (uiSize - 1);
        Entry const* entry = apTable + idx;
        if (entry && entry->next) {
            do {
                if (entry->key.a == aKey.a && entry->key.b == aKey.b) { result = entry; break; }
                entry = entry->next;
            } while (entry && entry != pTerminator);
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_bhkUtilFunctions_2

// @f4 0x141d94bc0
namespace ns_BSTScatterTableBase_GetAtImpl_MaterialData_u_short {
// BSTScatterTableBase<BSTScatterTableTraits<`anonymous namespace'::MaterialData,unsigned short,...> >::GetAtImpl
// src: PC_PDB_2019 0x141d94bc0
namespace BSCRC32 { void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiData, unsigned int auiStart); }

struct MaterialData_141d94bc0
{
    unsigned int uiA;
    unsigned int uiB;
    bool operator==(const MaterialData_141d94bc0& rhs) const { return uiA == rhs.uiA && uiB == rhs.uiB; }
};

struct Entry
{
    MaterialData_141d94bc0 key;
    unsigned short value;
    Entry* pNext;
};

struct ScatterTable
{
    unsigned int uiPad00;
    unsigned int uiCapacity;    // +0x04
    unsigned int uiFree;
    unsigned int uiGood;
    Entry* pSentinel; // +0x10
    void* pAllocator;
    Entry* pEntries;  // +0x20

    unsigned int CalculateHash(const MaterialData_141d94bc0& aKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, *(const unsigned __int64*)&aKey, 0);
        return uiHash;
    }
    __forceinline Entry* FindEntry(const MaterialData_141d94bc0& aKey) const
    {
        unsigned int uiHash = CalculateHash(aKey);
        Entry* pFound = 0;
        if (pEntries)
        {
            Entry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                for (;;)
                {
                    if (pEntry->key == aKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry || pEntry == pSentinel)
                        break;
                }
            }
        }
        return pFound;
    }
    bool BSTScatterTableBase_GetAtImpl_MaterialData_u_short(const MaterialData_141d94bc0& aKey, unsigned short& aValue) const;
};

bool ScatterTable::BSTScatterTableBase_GetAtImpl_MaterialData_u_short(const MaterialData_141d94bc0& aKey, unsigned short& aValue) const
{
    Entry* pEntry = FindEntry(aKey);
    bool bFound = pEntry != 0;
    if (bFound)
        aValue = pEntry->value;
    return bFound;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_MaterialData_u_short

// @f4 0x141d94c70
namespace ns_CombinedData_GetMaterialIndex {
namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiValue, unsigned int auiSeed);
}

namespace
{
    // src: PC_PDB_2019 (MaterialData: the two ids a combined material is keyed by; names assumed)
    struct MaterialData
    {
        unsigned int uiMaterialID;   // 0x0
        unsigned int uiTextureID;    // 0x4

        bool operator==(const MaterialData& arOther) const { return uiMaterialID == arOther.uiMaterialID && uiTextureID == arOther.uiTextureID; }
    };

    // src: PC_PDB_2019 (BSTScatterTable<MaterialData, unsigned short>: the capacity at 0x4, the free count at 0x8, the
    // end marker at 0x10, the entries at 0x20)
    class MaterialIndexMap
    {
    public:
        struct Entry
        {
            MaterialData kKey;        // 0x00
            unsigned short usValue;   // 0x08
            Entry* pNext;             // 0x10
        };

        struct NoOpPreviousValueFunctor
        {
        };

        static unsigned int CalculateHash(const MaterialData& arKey)
        {
            unsigned int uiHash;
            BSCRC32::GenerateCRC(uiHash, *reinterpret_cast<const unsigned __int64*>(&arKey), 0);
            return uiHash;
        }

        const Entry* Find(const MaterialData& arKey, unsigned int auiHash) const
        {
            const Entry* pFound = 0;
            if (pEntries)
            {
                const Entry* pEntry = &pEntries[auiHash & (uiCapacity - 1)];
                if (pEntry && pEntry->pNext)
                    do
                    {
                        if (pEntry->kKey == arKey)
                        {
                            pFound = pEntry;
                            break;
                        }
                        pEntry = pEntry->pNext;
                    } while (pEntry && pEntry != pEndMarker);
            }
            return pFound;
        }

        bool GetAt(const MaterialData& arKey, unsigned short& arusValue) const
        {
            const Entry* pEntry = Find(arKey, CalculateHash(arKey));
            const bool bFound = pEntry != 0;
            if (bFound)
                arusValue = pEntry->usValue;
            return bFound;
        }

        unsigned int GetSize() const { return uiCapacity - uiFree; }

        bool BSTScatterTableKernel_SetAt_bhkUtilFunctions(Entry* apEntries, unsigned int auiHash, const MaterialData& arKey, const unsigned short& arusValue,
                           NoOpPreviousValueFunctor& arFunctor);   // SetAt
        void BSTScatterTableBase_Rehash_bhkUtilFunctions();                                      // Rehash

        bool Insert(const MaterialData& arKey, const unsigned short& arusValue)
        {
            const unsigned int uiHash = CalculateHash(arKey);
            NoOpPreviousValueFunctor kNoOp;
            bool bInserted;
            while (!(bInserted = BSTScatterTableKernel_SetAt_bhkUtilFunctions(pEntries, uiHash, arKey, arusValue, kNoOp)))
                BSTScatterTableBase_Rehash_bhkUtilFunctions();
            return bInserted;
        }

        unsigned int uiPad00;
        unsigned int uiCapacity;   // 0x04
        unsigned int uiFree;       // 0x08
        unsigned int uiLastFree;   // 0x0c
        Entry* pEndMarker;         // 0x10
        void* pAllocator;          // 0x18
        Entry* pEntries;           // 0x20
    };

    // src: PC_PDB_2019 (CombinedData: the material indices at 0x48)
    class CombinedData
    {
    public:
        unsigned short GetMaterialIndex(const MaterialData& arMaterial);

        char cData00[0x48];
        MaterialIndexMap kMaterialIndices;   // 0x48
    };
}

// The index of a material in the combined data, adding it at the end when it is new.
// src: PC_PDB_2019 0x141d94c70
unsigned short CombinedData::GetMaterialIndex(const MaterialData& arMaterial)
{
    unsigned short usIndex;
    if (!kMaterialIndices.GetAt(arMaterial, usIndex))
    {
        usIndex = static_cast<unsigned short>(kMaterialIndices.GetSize());
        const unsigned short usValue = usIndex;
        kMaterialIndices.Insert(arMaterial, usValue);
    }
    return usIndex;
}
}   // namespace ns_CombinedData_GetMaterialIndex

// @f4 0x141d94da0
namespace ns_BSTScatterTableKernel_GetNewEntry_bhkUtilFunctions {
// src: PC_PDB_2019 0x141d94da0
// BSTScatterTableKernel<BSTScatterTableTraits<MaterialData, unsigned short,
// BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<MaterialData>,
// BSTScatterTableScrapAllocator<BSTScatterTableEntry<MaterialData, unsigned short,
// BSTScatterTableDefaultKVStorage> >, 8> >::GetNewEntry
//
// Take the next free slot of a Havok material scatter table: walk the slot
// array backwards from the last slot taken and return the first slot whose
// link is empty, or null when the table reports no free slot.

// Key of the material table: an 8-byte material identifier.
struct MaterialData_141d94da0
{
    unsigned __int64 unk00;    // 0x00
};

// One slot: its key and mapped value first, then the link that keeps the
// bucket chain; a zero link marks a slot that was never used or was freed.
struct BSTScatterTableEntry_141d94da0
{
    MaterialData_141d94da0            key;     // 0x00
    unsigned short                    value;   // 0x08
    BSTScatterTableEntry_141d94da0*   next;    // 0x10  null while the slot is free
};

struct MaterialScatterTableKernel
{
    unsigned int                       unk00;          // 0x00
    unsigned int                       uiSize;         // 0x04  slot count, a power of two
    unsigned int                       uiFree;         // 0x08  free slot count
    unsigned int                       uiLastFree;     // 0x0c  last slot taken
    BSTScatterTableEntry_141d94da0*    pTerminator;    // 0x10

    BSTScatterTableEntry_141d94da0* GetNewEntry(BSTScatterTableEntry_141d94da0* apTable);
};

BSTScatterTableEntry_141d94da0* MaterialScatterTableKernel::GetNewEntry(BSTScatterTableEntry_141d94da0* apTable)
{
    BSTScatterTableEntry_141d94da0* pEntry = 0;
    if (uiFree)
    {
        unsigned int uiMask = uiSize - 1;
        do
        {
            uiLastFree = (uiLastFree - 1) & uiMask;
            if (apTable[uiLastFree].next == 0)
                pEntry = &apTable[uiLastFree];
        }
        while (pEntry == 0);
        --uiFree;
    }
    return pEntry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_bhkUtilFunctions

// @f4 0x141d94e20
namespace ns_BSTScatterTableDefaultHashPolicy_MaterialData_Hash {
// Hashes one 64-bit value and stores the result through the first pointer.
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t value, uint32_t seed);

// Hashes the value the caller points at, starting from a zero seed.
uint32_t BSTScatterTableDefaultHashPolicy_MaterialData_Hash(void* unused, const uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *value, 0);
    return hash;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_MaterialData_Hash

// @f4 0x141d94e90
namespace ns_BSTArray_bhkPhysicsSystem_BSScrapArrayAllocator_InitialReserve {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

extern unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
void BSTArrayBase_InitialReserve(void*, void*, int, int);

void BSTArray_bhkPhysicsSystem_BSScrapArrayAllocator_InitialReserve(Object* apArg1, int apArg2)
{
    StackObj20 tmp;
    tmp.m8 = apArg1;
    tmp.m0 = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    BSTArrayBase_InitialReserve(&apArg1->m18, &tmp, apArg2, 8);
}
}   // namespace ns_BSTArray_bhkPhysicsSystem_BSScrapArrayAllocator_InitialReserve

// @f4 0x141d94ed0
namespace ns_BSTArray_AVLevel_BSScrapArrayAllocator_InitialReserve {
struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

extern unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
void BSTArrayBase_InitialReserve(void*, void*, int, int);

void BSTArray_AVLevel_BSScrapArrayAllocator_InitialReserve(Object* apArg1, int apArg2)
{
    StackObj20 tmp;
    tmp.m8 = apArg1;
    tmp.m0 = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    BSTArrayBase_InitialReserve(&apArg1->m18, &tmp, apArg2, 0x10);
}
}   // namespace ns_BSTArray_AVLevel_BSScrapArrayAllocator_InitialReserve

// @f4 0x141d94f10
namespace ns_BSTArray_AVLevel_BSScrapArrayAllocator_InitialSetup {
// The array of AVLevel records that the Havok utilities build up, and the
// scrap-heap allocator it uses.

class ScrapHeap;

// Allocator backed by the calling thread's scrap heap.
class BSScrapArrayAllocator
{
public:
    ScrapHeap* pHeap;    // 0x00
    void* pData;         // 0x08
    unsigned int Count;  // 0x10
};

namespace
{
// One AVLevel record: the four values of one level.
struct AVLevel
{
    float Min;
    float Max;
    float Step;
    float Scale;
};
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool InitialSetup(unsigned int aiReserveSize, unsigned int aiInitialSize);
};

// The array base's reserve entry; not part of the shared header yet.
bool BSTArrayBase_InitialReserve(BSTArrayBase* pBase, const BSTArrayBase::IAllocatorFunctor& functor,
                   unsigned int maxCount, unsigned int itemSize);

// src: PC_PDB_2019 0x141d94f10
bool BSTArray<AVLevel, BSScrapArrayAllocator>::InitialSetup(unsigned int aiReserveSize,
                                                            unsigned int aiInitialSize)
{
    size = 0;

    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kFunctor(this);
    bool bResult = BSTArrayBase_InitialReserve(this, kFunctor,
                                 aiReserveSize > aiInitialSize ? aiReserveSize : aiInitialSize,
                                 sizeof(AVLevel));
    if (bResult && aiInitialSize)
        size = aiInitialSize;
    return bResult;
}
}   // namespace ns_BSTArray_AVLevel_BSScrapArrayAllocator_InitialSetup

// @f4 0x141d94f90
namespace ns_BSTArray_AVLevel_BSScrapArrayAllocator_Insert {
struct Element
{
    void* first;
    void* second;
};

class BSScrapArrayAllocator
{
public:
    void* heap;
    Element* data;
    uint32_t capacity;
};

class ScrapArray : public BSScrapArrayAllocator
{
public:
    BSTArrayBase base;
    bool Insert(uint32_t aiIndex, const Element& aValue);
};

bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, void* data, uint32_t capacity, uint32_t index, uint32_t itemSize);

bool ScrapArray::Insert(uint32_t aiIndex, const Element& aValue)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    bool inserted = BSTArrayBase_InsertUninitialized(&base, functor, data, capacity, aiIndex, sizeof(Element));
    if (inserted)
        new (data + aiIndex) Element(aValue);
    return inserted;
}
}   // namespace ns_BSTArray_AVLevel_BSScrapArrayAllocator_Insert

// @f4 0x142bfff10
namespace ns_atexit_bhkUtilFunctions_RagdollSkeletonData_sBonePrefixSC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char bhkUtilFunctions_RagdollSkeletonData_sBonePrefixSC;
void BSFixedString_dtor(void *object);

void atexit_bhkUtilFunctions_RagdollSkeletonData_sBonePrefixSC() { BSFixedString_dtor(&bhkUtilFunctions_RagdollSkeletonData_sBonePrefixSC); }
}   // namespace ns_atexit_bhkUtilFunctions_RagdollSkeletonData_sBonePrefixSC
