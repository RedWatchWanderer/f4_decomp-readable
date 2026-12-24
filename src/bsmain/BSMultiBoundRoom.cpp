// Functions of bsmain/BSMultiBoundRoom in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <stdint.h>
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include <DirectXMath.h>

// @f4 0x141caaa20
namespace ns_BSMultiBoundRoom_CreateClone {
class BSMultiBoundRoom;

int BSMultiBoundRoom_CreateClone(const BSMultiBoundRoom*)
{
    return 0;
}
}   // namespace ns_BSMultiBoundRoom_CreateClone

// @f4 0x141caaa30
namespace ns_BSMultiBoundRoom_LoadBinary {
class BSMultiBoundRoom;

void BSMultiBoundRoom_LoadBinary(BSMultiBoundRoom*)
{
}
}   // namespace ns_BSMultiBoundRoom_LoadBinary

// @f4 0x141caaa40
namespace ns_BSMultiBoundRoom_LinkObject {
class BSMultiBoundRoom;

void BSMultiBoundRoom_LinkObject(BSMultiBoundRoom*)
{
}
}   // namespace ns_BSMultiBoundRoom_LinkObject

// @f4 0x141caaa50
namespace ns_BSMultiBoundRoom_RegisterStreamables {
class BSMultiBoundRoom;

bool BSMultiBoundRoom_RegisterStreamables(const BSMultiBoundRoom*)
{
    return true;
}
}   // namespace ns_BSMultiBoundRoom_RegisterStreamables

// @f4 0x141caaa60
namespace ns_BSMultiBoundRoom_SaveBinary {
class BSMultiBoundRoom;

void BSMultiBoundRoom_SaveBinary(BSMultiBoundRoom*)
{
}
}   // namespace ns_BSMultiBoundRoom_SaveBinary

// @f4 0x141caaa70
namespace ns_BSMultiBoundRoom_IsEqual {
void NiObject_IsEqual();

void BSMultiBoundRoom_IsEqual(void)
{
    NiObject_IsEqual();
    return;
}
}   // namespace ns_BSMultiBoundRoom_IsEqual

// @f4 0x141caaa80
namespace ns_BSMultiBoundRoom_ctor {
struct MultiBound;
struct ArrayHeap;
struct ArrayCount;
void BSMultiBoundNode_ctor(MultiBound* bound) throw();
void BSTArrayHeapAllocator_ctor(ArrayHeap* heap) throw();
void BSTArrayBase_ctor(ArrayCount* count) throw();

// src: RTTI BSMultiBoundRoom
extern void* BSMultiBoundRoom_vftable[];

// src: BSTArray.h note
struct ArrayHeap {
    void* data;
    uint32_t capacity;
    ArrayHeap() { BSTArrayHeapAllocator_ctor(this); }
};

// src: BSTArray.h note
struct ArrayCount {
    uint32_t size;
    ArrayCount() { BSTArrayBase_ctor(this); }
};

// src: reasoned name
struct Array {
    ArrayHeap heap;
    ArrayCount count;
};

// A pointer pair with a count.  src: reasoned name
struct Span {
    void* data;
    void* end;
    uint32_t count;
    Span() { count = 0; data = 0; end = 0; }
};

// src: reasoned name
struct MultiBound {
    void** vtable;
    char unknown008[0x100];
    uint64_t flags;
    char unknown110[0x40];
    MultiBound() { BSMultiBoundNode_ctor(this); }
};

// src: RTTI BSMultiBoundRoom
struct RoomHead : MultiBound {
    RoomHead() { vtable = BSMultiBoundRoom_vftable; }
};

// src: RTTI BSMultiBoundRoom
struct MultiBoundRoom : RoomHead {
    Span joints;
    Span portals;
    Span shapes;
    Array rooms;

    MultiBoundRoom();
};

MultiBoundRoom::MultiBoundRoom()
{
    flags |= 0x800;
}
}   // namespace ns_BSMultiBoundRoom_ctor

// @f4 0x141caab20
namespace ns_BSMultiBoundRoom_dtor {
extern void BSTArrayBase_dtor(BSTArrayBase*) throw();
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*) throw();

template<class T, class A = BSTArrayHeapAllocator> struct BSTArray : A, BSTArrayBase {
    void clear() throw() {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
    ~BSTArray() throw() {
        clear();
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
};

class BSPointerAllocator {
public:
    void Deallocate(void* p) throw();
    unsigned int m_uiCount;
};

template<class T> class NiTPointerAllocator {};

template<class T> struct NiTListItem {
    NiTListItem* m_pkNext;
    NiTListItem* m_pkPrev;
    T m_element;
};

template<class Allocator, class T> class NiTPointerListBase {
public:
    NiTListItem<T>* m_pkHead;
    NiTListItem<T>* m_pkTail;
    BSPointerAllocator m_kAllocator;
    ~NiTPointerListBase() throw() { RemoveAll(); }
    void RemoveAll() throw() {
        NiTListItem<T>* pkCurr = m_pkHead;
        while (pkCurr) {
            NiTListItem<T>* pkDel = pkCurr;
            pkCurr = pkCurr->m_pkNext;
            pkDel->m_element = 0;
            m_kAllocator.Deallocate(pkDel);
        }
        m_kAllocator.m_uiCount = 0;
        m_pkHead = 0;
        m_pkTail = 0;
    }
};

template<class T> class NiPointer { public: T* m_pObject; };

class BSMultiBound;
class BSPortal;
class BSOcclusionShape;
class BSLight;

template<> void NiTPointerListBase<NiTPointerAllocator<unsigned __int64>, NiPointer<BSMultiBound> >::RemoveAll() throw();

template<class T> class NiTPointerList : public NiTPointerListBase<NiTPointerAllocator<unsigned __int64>, T> {};

class BSMultiBoundNode {
public:
    virtual ~BSMultiBoundNode() throw();
    char pad08[0x148];
};

class BSMultiBoundRoom : public BSMultiBoundNode {
public:
    virtual ~BSMultiBoundRoom() throw();

    NiTPointerList<BSPortal*> kPortalList;
    NiTPointerList<BSOcclusionShape*> lOccluderList;
    NiTPointerList<NiPointer<BSMultiBound> > kJoinedMultiBoundList;
    BSTArray<BSLight*> kLights;
};

// src: PC_PDB_2019 0x141caab20
BSMultiBoundRoom::~BSMultiBoundRoom()
{
    kPortalList.RemoveAll();
    lOccluderList.RemoveAll();
    kJoinedMultiBoundList.RemoveAll();
    kLights.clear();
}
}   // namespace ns_BSMultiBoundRoom_dtor

// @f4 0x141caacd0
namespace ns_BSMultiBoundRoom_OnVisible {
struct Object;
struct Arg1;
struct Type2_128;

struct Object
{
	char pad00[0x128];
	Type2_128* p128;
	char pad130[0x2];
	unsigned short u132;
	unsigned short u134;
	char pad136[0x12];
	unsigned int u148;
	char pad14c[0x14];
	unsigned int u160;
};

struct Arg1
{
	char pad00[0x150];
	unsigned __int64 u150;
	unsigned int u158;
	char pad15c[0x2c];
	unsigned __int64 u188;
};

struct Type2_128
{
	unsigned __int64 a0[1];
};

unsigned __int64 BSPortalGraphEntry_GetVisibilityFromMap(unsigned __int64, Object*);
void BSCompoundFrustum_PrethreadOpList(unsigned __int64);
void NiAVObject_Cull(unsigned __int64, Arg1*);

void BSMultiBoundRoom_OnVisible(Object* apThis, Arg1* apArg1)
{
	if (apThis->u134 || apThis->u160)
	{
	unsigned __int64 v0 = apArg1->u150;
	unsigned __int64 v1 = apArg1->u188;
	unsigned __int64 v2;
	v2 = 0;
	if (v0)
	{
	unsigned __int64 r0 = BSPortalGraphEntry_GetVisibilityFromMap(v0, apThis);
	v2 = r0;
	}
	unsigned int v3 = apArg1->u158;
	if (v2 || !((v3 - 1) & 0xfffffffd))
	{
	unsigned int v4 = apThis->u148;
	if (((v4 - 1) & 0xfffffffd))
	{
	if (v2)
	{
	BSCompoundFrustum_PrethreadOpList(v2);
	}
	apArg1->u188 = v2;
	}
	if (v3 != 3)
	{
	apArg1->u158 = v4;
	}
	if (0 < apThis->u132)
	{
	unsigned int v5;
	v5 = 0;
	do
	{
	unsigned __int64 v6 = apThis->p128->a0[(unsigned __int64)v5];
	if (v6)
	{
	NiAVObject_Cull(v6, apArg1);
	}
	v5 = v5 + 1;
	} while ((v5) < apThis->u132);
	}
	apArg1->u158 = v3;
	if (((v3 - 1) & 0xfffffffd))
	{
	apArg1->u188 = v1;
	}
	}
	}
}
}   // namespace ns_BSMultiBoundRoom_OnVisible

// @f4 0x141caae00
namespace ns_BSMultiBoundRoom_GetMultiBoundRoom {
class BSMultiBoundRoom;

BSMultiBoundRoom* BSMultiBoundRoom_GetMultiBoundRoom(BSMultiBoundRoom* self)
{
    return self;
}
}   // namespace ns_BSMultiBoundRoom_GetMultiBoundRoom

// @f4 0x141caae10
namespace ns_BSMultiBoundRoom_AddOccluder {
uint64_t BSPointerAllocator_Allocate(uint64_t);

void BSMultiBoundRoom_AddOccluder(uint64_t arg1, uint64_t arg2)
{
    if (!(arg2 == 0)) {
        const uint64_t callResult331 = BSPointerAllocator_Allocate((arg1 + 0x178));
        *reinterpret_cast<uint64_t*>(callResult331 + 0x10) = arg2;
        *reinterpret_cast<uint64_t*>(callResult331) = 0;
        const uint64_t value491 = *reinterpret_cast<const uint64_t*>(arg1 + 0x170);
        *reinterpret_cast<uint64_t*>(callResult331 + 0x8) = value491;
        const uint64_t value601 = *reinterpret_cast<const uint64_t*>(arg1 + 0x170);
        if (!(value601 == 0)) {
            *reinterpret_cast<uint64_t*>(value601) = callResult331;
        } else {
            *reinterpret_cast<uint64_t*>(arg1 + 0x168) = callResult331;
        }
        *reinterpret_cast<uint32_t*>(arg1 + 0x178) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x178) + 1);
        *reinterpret_cast<uint64_t*>(arg1 + 0x170) = callResult331;
    }
}
}   // namespace ns_BSMultiBoundRoom_AddOccluder

// @f4 0x141caae90
namespace ns_BSMultiBoundRoom_RemoveOccluder {
struct KeyedListNode168 {
    KeyedListNode168* next;  // +0x00
    uint64_t unk08;          // +0x08
    uint64_t key;            // +0x10
};

struct KeyedList168 {
    KeyedListNode168* head;  // +0x00
};

void NiTPointerListBase_RemovePos_BSOcclusionShape(KeyedList168* list, KeyedListNode168** node);

class KeyedListOwner168 {
public:
    void BSMultiBoundRoom_RemoveOccluder(uint64_t key);

    uint8_t unk000[0x168];
    KeyedList168 list;  // +0x168
};

static inline KeyedListNode168* FindNode(KeyedList168* list, uint64_t key) {
    KeyedListNode168* node = list->head;
    while (node) {
        const uint64_t* nodeKey = &node->key;
        KeyedListNode168* current = node;
        node = node->next;
        if (key == *nodeKey) {
            return current;
        }
    }
    return nullptr;
}

void KeyedListOwner168::BSMultiBoundRoom_RemoveOccluder(uint64_t key) {
    if (key) {
        KeyedList168* l = &list;
        KeyedListNode168* node = FindNode(l, key);
        if (node) {
            NiTPointerListBase_RemovePos_BSOcclusionShape(l, &node);
        }
    }
}
}   // namespace ns_BSMultiBoundRoom_RemoveOccluder

// @f4 0x141caaef0
namespace ns_BSMultiBoundRoom_QPointWithin {
class NiPoint3;
class BSMultiBound {
public:
    bool GetPointWithin(const NiPoint3& point) const;
};

template <class T>
class NiPointer {
public:
    T* object;
    T* operator->() const { return object; }
};

class BSMultiBoundRoom {
public:
    virtual bool QPointWithin(const NiPoint3& point);
};

// src: PC_PDB_2019 0x141caaef0
bool BSMultiBoundRoom::QPointWithin(const NiPoint3& point)
{
    struct JoinedBound {
        JoinedBound* next;
        JoinedBound* previous;
        NiPointer<BSMultiBound> bound;
    };
    struct JoinedBounds {
        JoinedBound* head;
        JoinedBound* tail;
        unsigned int count;
    };

    const char* room = reinterpret_cast<const char*>(this);
    BSMultiBound* primary = *reinterpret_cast<BSMultiBound* const*>(room + 0x140);
    bool inside = primary->GetPointWithin(point);
    const JoinedBounds& joined = *reinterpret_cast<const JoinedBounds*>(room + 0x180);
    if (!inside && joined.count) {
        JoinedBound* node = joined.head;
        while (!inside && node) {
            const NiPointer<BSMultiBound>& bound = node->bound;
            node = node->next;
            inside = bound->GetPointWithin(point);
        }
    }
    return inside;
}
}   // namespace ns_BSMultiBoundRoom_QPointWithin

// @f4 0x141caaf50
namespace ns_BSMultiBoundRoom_CheckBound_NiBound {
// src: reasoned. A multi-bound's shape; vtable slots 42 and 43 test it against the argument (1 means fully inside).
class BSMultiBoundShape {
public:
    virtual ~BSMultiBoundShape();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk40();
    virtual void Unk41();
    virtual uint32_t TestSlot42(void* argument);
    virtual uint32_t TestSlot43(void* argument);
};

// src: RTTI (.?AVBSMultiBound@@); its shape at +0x18
struct BSMultiBound {
    void* vtable;
    void* unk08;
    void* unk10;
    BSMultiBoundShape* shape;  // 18
};

// src: modding community (Gamebryo NiTPointerList node: next, previous, element)
struct MultiBoundListNode {
    MultiBoundListNode* next;      // 00
    MultiBoundListNode* previous;  // 08
    BSMultiBound* element;         // 10
};

// src: modding community (Gamebryo NiTPointerList::GetNext: the element at the position, then step to the next node)
inline BSMultiBound* const& GetNextBound(MultiBoundListNode*& position)
{
    BSMultiBound* const& element = position->element;
    position = position->next;
    return element;
}

// src: RTTI (.?AVBSMultiBoundRoom@@); fields from these functions
class BSMultiBoundRoom {
public:
    virtual ~BSMultiBoundRoom();

    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    void* unk0D0;
    void* unk0D8;
    void* unk0E0;
    void* unk0E8;
    void* unk0F0;
    void* unk0F8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    BSMultiBound* multiBound;        // 140
    void* unk148;
    void* unk150;
    void* unk158;
    void* unk160;
    void* unk168;
    void* unk170;
    void* unk178;
    MultiBoundListNode* portals;     // 180
    void* unk188;
    uint32_t portalCount;            // 190
};

// src: RTTI (slot 70 of BSMultiBoundRoom's vtable) and a reasoned name. Tests the room's own bound, then each portal's
// bound, keeping the last non-zero answer and stopping once it is 1.
uint32_t TestRoomSlot43(BSMultiBoundRoom* room, void* argument)
{
    uint32_t result = room->multiBound->shape->TestSlot43(argument);
    if (result != 1 && room->portalCount != 0) {
        MultiBoundListNode* node = room->portals;
        do {
            if (!node) {
                break;
            }
            BSMultiBound* portal = GetNextBound(node);
            uint32_t portalResult = portal->shape->TestSlot43(argument);
            if (portalResult != 0) {
                result = portalResult;
            }
        } while (result != 1);
    }
    return result;
}
}   // namespace ns_BSMultiBoundRoom_CheckBound_NiBound

// @f4 0x141caafe0
namespace ns_BSMultiBoundRoom_CheckBound_BSMultiBound {
// src: reasoned. A multi-bound's shape; vtable slots 42 and 43 test it against the argument (1 means fully inside).
class BSMultiBoundShape {
public:
    virtual ~BSMultiBoundShape();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk40();
    virtual void Unk41();
    virtual uint32_t TestSlot42(void* argument);
    virtual uint32_t TestSlot43(void* argument);
};

// src: RTTI (.?AVBSMultiBound@@); its shape at +0x18
struct BSMultiBound {
    void* vtable;
    void* unk08;
    void* unk10;
    BSMultiBoundShape* shape;  // 18
};

// src: modding community (Gamebryo NiTPointerList node: next, previous, element)
struct MultiBoundListNode {
    MultiBoundListNode* next;      // 00
    MultiBoundListNode* previous;  // 08
    BSMultiBound* element;         // 10
};

// src: modding community (Gamebryo NiTPointerList::GetNext: the element at the position, then step to the next node)
inline BSMultiBound* const& GetNextBound(MultiBoundListNode*& position)
{
    BSMultiBound* const& element = position->element;
    position = position->next;
    return element;
}

// src: RTTI (.?AVBSMultiBoundRoom@@); fields from these functions
class BSMultiBoundRoom {
public:
    virtual ~BSMultiBoundRoom();

    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    void* unk0D0;
    void* unk0D8;
    void* unk0E0;
    void* unk0E8;
    void* unk0F0;
    void* unk0F8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    BSMultiBound* multiBound;        // 140
    void* unk148;
    void* unk150;
    void* unk158;
    void* unk160;
    void* unk168;
    void* unk170;
    void* unk178;
    MultiBoundListNode* portals;     // 180
    void* unk188;
    uint32_t portalCount;            // 190
};

// src: RTTI (slot 69 of BSMultiBoundRoom's vtable) and a reasoned name. Tests the room's own bound, then each portal's
// bound, keeping the last non-zero answer and stopping once it is 1.
uint32_t TestRoomSlot42(BSMultiBoundRoom* room, void* argument)
{
    uint32_t result = room->multiBound->shape->TestSlot42(argument);
    if (result != 1 && room->portalCount != 0) {
        MultiBoundListNode* node = room->portals;
        do {
            if (!node) {
                break;
            }
            BSMultiBound* portal = GetNextBound(node);
            uint32_t portalResult = portal->shape->TestSlot42(argument);
            if (portalResult != 0) {
                result = portalResult;
            }
        } while (result != 1);
    }
    return result;
}
}   // namespace ns_BSMultiBoundRoom_CheckBound_BSMultiBound

// @f4 0x141cab070
namespace ns_BSMultiBoundRoom_UpdateWorldBound {
// src: PC_PDB_2019 0x141cab070

class NiPoint3
{
public:
    NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
    float x, y, z;
};
extern "C" const NiPoint3 NiPoint3_ZERO;
class NiBound
{
public:
    NiBound() : m_kCenter(NiPoint3_ZERO), m_iRadiusAsInt(0) {}
    void Set(const NiPoint3& center, float radius)
    {
        m_kCenter = center;
        m_fRadius = radius;
    }
    void Merge(const NiBound*);
    NiPoint3 m_kCenter;
    union { float m_fRadius; int m_iRadiusAsInt; };
};
class BSMultiBoundShape
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual bool GetNiBound(NiBound*);
};
template<class T> class NiPointer
{
public:
    T* ptr;
    T* operator->() const { return ptr; }
    operator T*() const { return ptr; }
};
class BSMultiBound
{
public:
    unsigned char prefix[0x18];
    NiPointer<BSMultiBoundShape> spShape;
};
class NiAVObject
{
public:
    virtual void UpdateWorldBound();
    unsigned char beforeBound[0xa8];
    NiBound worldBound;
    unsigned char remaining[0x60];
};
template<class T> class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();
    T* data;
    unsigned short capacity, freeIndex, size, growth;
    T& operator[](unsigned int i) const { return data[i]; }
};
class NiNode : public NiAVObject
{
public:
    NiTObjectArray<NiPointer<NiAVObject> > children;
    unsigned char nodeTail[8];
};
class BSMultiBoundNode : public NiNode
{
public:
    NiPointer<BSMultiBound> spMultiBound;
    unsigned char boundTail[8];
};
template<class T> class NiTPointerList
{
public:
    struct Item { Item* next; Item* prev; T element; };
    Item* head;
    Item* tail;
    unsigned int size;
    T& GetNext(Item*& pos) const
    {
        T& value = pos->element;
        pos = pos->next;
        return value;
    }
};
class BSPortal;
class BSOcclusionShape;
class BSLight;
template<class T, class Alloc> class BSTArray : public Alloc, public BSTArrayBase {};
class BSMultiBoundRoom : public BSMultiBoundNode
{
public:
    virtual void UpdateWorldBound();
    NiTPointerList<BSPortal*> kPortalList;
    NiTPointerList<BSOcclusionShape*> lOccluderList;
    NiTPointerList<NiPointer<BSMultiBound> > kJoinedMultiBoundList;
    BSTArray<BSLight*,BSTArrayHeapAllocator> kLights;
};
static_assert(sizeof(BSMultiBoundRoom) == 0x1b0, "BSMultiBoundRoom layout");
void BSMultiBoundRoom::UpdateWorldBound()
{
    if (spMultiBound && spMultiBound->spShape)
    {
        spMultiBound->spShape->GetNiBound(&worldBound);
        if (kJoinedMultiBoundList.size)
        {
            NiTPointerList<NiPointer<BSMultiBound> >::Item* pos = kJoinedMultiBoundList.head;
            while (pos)
            {
                NiPointer<BSMultiBound>& joined = kJoinedMultiBoundList.GetNext(pos);
                BSMultiBoundShape* shape = joined->spShape;
                NiBound kjbound;
                shape->GetNiBound(&kjbound);
                worldBound.Merge(&kjbound);
            }
        }
        return;
    }

    unsigned int count = children.freeIndex;
    worldBound.m_iRadiusAsInt = 0;
    unsigned int i = 0;
    for (; i < count; ++i)
    {
        NiAVObject* child = children[i];
        if (child && child->worldBound.m_iRadiusAsInt)
        {
            worldBound.Set(child->worldBound.m_kCenter, child->worldBound.m_fRadius);
            ++i;
            break;
        }
    }
    for (; i < count; ++i)
    {
        NiAVObject* child = children[i];
        if (child && child->worldBound.m_iRadiusAsInt)
            worldBound.Merge(&child->worldBound);
    }
}
}   // namespace ns_BSMultiBoundRoom_UpdateWorldBound

// @f4 0x141cab220
namespace ns_BSMultiBoundRoom_UpdateDownwardPass {
void NiNode_UpdateDownwardPass();

void BSMultiBoundRoom_UpdateDownwardPass(void)
{
    NiNode_UpdateDownwardPass();
    return;
}
}   // namespace ns_BSMultiBoundRoom_UpdateDownwardPass

// @f4 0x141cab230
namespace ns_BSTArray_BSLight_BSTArrayHeapAllocator_ctor {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_BSLight_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_BSLight_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_BSLight_BSTArrayHeapAllocator_ctor

// @f4 0x141cab2e0
namespace ns_BSTArray_BSLight_BSTArrayHeapAllocator_dtor {
// The same machine code as BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>::~BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>(void) (0x140010ad0); the declarations below are named after that copy's types.

struct BGSProcedureBase_ParameterArray_Parameter;  // BGSProcedureBase::ParameterArray::Parameter
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSProcedureBase::ParameterArray::Parameter, BSTArrayHeapAllocator>
struct BGSProcedureBase_ParameterArray_ParameterArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSLight_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSProcedureBase_ParameterArray_ParameterArray::BSTArray_BSLight_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSLight_BSTArrayHeapAllocator_dtor

// @f4 0x141cab350
namespace ns_NiTPointerList_BSOcclusionShape_dtor {
// Clears a singly linked node list, returning every node to the owning allocator.

struct ListNode
{
    ListNode* next;
    void* data;
    ListNode* link;
};

struct NodeAllocator;

void BSPointerAllocator_Deallocate(NodeAllocator* allocator, ListNode* node);

struct NodeList
{
    ListNode* head;
    ListNode* tail;
    unsigned int count;
};

void NiTPointerList_BSOcclusionShape_dtor(NodeList* list)
{
    ListNode* node = list->head;
    while (node)
    {
        ListNode* cur = node;
        node = node->next;
        cur->link = 0;
        BSPointerAllocator_Deallocate(reinterpret_cast<NodeAllocator*>(&list->count), cur);
    }
    list->count = 0;
    list->head = 0;
    list->tail = 0;
}
}   // namespace ns_NiTPointerList_BSOcclusionShape_dtor

// @f4 0x141cab3b0
namespace ns_NiTPointerList_BSPortal_dtor {
// Clears a singly linked node list, returning every node to the owning allocator.

struct ListNode
{
    ListNode* next;
    void* data;
    ListNode* link;
};

struct NodeAllocator;

void BSPointerAllocator_Deallocate(NodeAllocator* allocator, ListNode* node);

struct NodeList
{
    ListNode* head;
    ListNode* tail;
    unsigned int count;
};

void NiTPointerList_BSPortal_dtor(NodeList* list)
{
    ListNode* node = list->head;
    while (node)
    {
        ListNode* cur = node;
        node = node->next;
        cur->link = 0;
        BSPointerAllocator_Deallocate(reinterpret_cast<NodeAllocator*>(&list->count), cur);
    }
    list->count = 0;
    list->head = 0;
    list->tail = 0;
}
}   // namespace ns_NiTPointerList_BSPortal_dtor

// @f4 0x141cab420
namespace ns_NiTPointerListBase_dtor_BSOcclusionShape {
// Clears a singly linked node list, returning every node to the owning allocator.

struct ListNode
{
    ListNode* next;
    void* data;
    ListNode* link;
};

struct NodeAllocator;

void BSPointerAllocator_Deallocate(NodeAllocator* allocator, ListNode* node);

struct NodeList
{
    ListNode* head;
    ListNode* tail;
    unsigned int count;
};

void NiTPointerListBase_dtor_BSOcclusionShape(NodeList* list)
{
    ListNode* node = list->head;
    while (node)
    {
        ListNode* cur = node;
        node = node->next;
        cur->link = 0;
        BSPointerAllocator_Deallocate(reinterpret_cast<NodeAllocator*>(&list->count), cur);
    }
    list->count = 0;
    list->head = 0;
    list->tail = 0;
}
}   // namespace ns_NiTPointerListBase_dtor_BSOcclusionShape

// @f4 0x141cab480
namespace ns_NiTPointerListBase_NiTPointerAllocator_unsigned_int64_BSPortal_dtor {
// Clears a singly linked node list, returning every node to the owning allocator.

struct ListNode
{
    ListNode* next;
    void* data;
    ListNode* link;
};

struct NodeAllocator;

void BSPointerAllocator_Deallocate(NodeAllocator* allocator, ListNode* node);

struct NodeList
{
    ListNode* head;
    ListNode* tail;
    unsigned int count;
};

void NiTPointerListBase_NiTPointerAllocator_unsigned_int64_BSPortal_dtor(NodeList* list)
{
    ListNode* node = list->head;
    while (node)
    {
        ListNode* cur = node;
        node = node->next;
        cur->link = 0;
        BSPointerAllocator_Deallocate(reinterpret_cast<NodeAllocator*>(&list->count), cur);
    }
    list->count = 0;
    list->head = 0;
    list->tail = 0;
}
}   // namespace ns_NiTPointerListBase_NiTPointerAllocator_unsigned_int64_BSPortal_dtor

// @f4 0x141cab4f0
namespace ns_BSMultiBoundRoom_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);
void BSMultiBoundRoom_dtor(void*, int);

void* BSMultiBoundRoom_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSMultiBoundRoom_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 1);
    }
    return apArg1;
}
}   // namespace ns_BSMultiBoundRoom_scalar_deleting_dtor

// @f4 0x141cab580
namespace ns_NiTPointerListBase_AddTail_BSOcclusionShape {
extern "C" void* BSPointerAllocator_Allocate(void* self);

struct List {
    void* head;
    void* tail;
    uint32_t count;
    uint32_t pad14;
};

struct Node {
    Node* next;
    Node* prev;
    void* value;
};

extern "C" void NiTPointerListBase_AddTail_BSOcclusionShape(List* self, void** value)
{
    Node* node = static_cast<Node*>(BSPointerAllocator_Allocate(reinterpret_cast<uint8_t*>(self) + 0x10));
    node->value = *value;
    node->next = nullptr;
    node->prev = static_cast<Node*>(self->tail);
    if (self->tail != nullptr) {
        static_cast<Node*>(self->tail)->next = node;
    } else {
        self->head = node;
    }
    self->count++;
    self->tail = node;
}
}   // namespace ns_NiTPointerListBase_AddTail_BSOcclusionShape

// @f4 0x141cab5e0
namespace ns_BSTArray_BSLight_BSTArrayHeapAllocator_Clear {
struct BSLight;  // BSLight

// BSTArray<BSLight*, BSTArrayHeapAllocator>
struct BSLightPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSLightPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSLight_BSTArrayHeapAllocator_Clear

// @f4 0x141cab610
namespace ns_NiTPointerListBase_DeleteItem_BSMultiBound {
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

// An entry handed to the owner: a reference-counted pointer at +0x10.
struct ListEntry
{
	void* m_unk00;  // 00
	void* m_unk08;  // 08
	NiPointer<NiRefObject> m_object10;  // 10
};

// The owner's member at +0x10 that takes the entry (BSPointerAllocator_Deallocate).
struct EntryList
{
	void* m_head;  // 00

	void BSPointerAllocator_Deallocate(ListEntry* a_entry);
};

struct EntryListOwner
{
	void* m_unk00;  // 00
	void* m_unk08;  // 08
	EntryList m_list;  // 10

	void NiTPointerListBase_DeleteItem_BSMultiBound(ListEntry* a_entry);
};

// Drops the entry's pointer at +0x10 (set to null, the old object released), then hands the entry to the list at
// +0x10.
void EntryListOwner::NiTPointerListBase_DeleteItem_BSMultiBound(ListEntry* a_entry)
{
	NiRefObject* old = a_entry->m_object10.m_object;
	if (old) {
		a_entry->m_object10.m_object = 0;
		old->DecRefCount();
	}
	m_list.BSPointerAllocator_Deallocate(a_entry);
}
}   // namespace ns_NiTPointerListBase_DeleteItem_BSMultiBound

// @f4 0x141cab6a0
namespace ns_BSMultiBoundRoom_GetRTTI {
struct NiRTTI;
extern const NiRTTI BSMultiBoundRoom_ms_RTTI;

class BSMultiBoundRoom {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSMultiBoundRoom::GetRTTI() const
{
    return &BSMultiBoundRoom_ms_RTTI;
}
}   // namespace ns_BSMultiBoundRoom_GetRTTI

// @f4 0x141cab6b0
namespace ns_NiTPointerListBase_NewItem_BSOcclusionShape {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void* BSPointerAllocator_Allocate(void*) throw();

void NiTPointerListBase_NewItem_BSOcclusionShape(Object* apArg1)
{
    BSPointerAllocator_Allocate(&apArg1->m10);
}
}   // namespace ns_NiTPointerListBase_NewItem_BSOcclusionShape

// @f4 0x141cab6c0
namespace ns_BSCullingProcess_QCompoundFrustum {
struct Obj {
    char m_pad_0x0[0x188];
    void* m_value;
};

void* BSCullingProcess_QCompoundFrustum(Obj* self) { return self->m_value; }
}   // namespace ns_BSCullingProcess_QCompoundFrustum

// @f4 0x141cab6d0
namespace ns_NiTPointerListBase_Remove_BSOcclusionShape {
class BSOcclusionShape;

typedef void* NiTListIterator;

template <class T>
class NiTListItem
{
public:
    NiTListItem* m_pkNext;      // 0x00
    NiTListItem* m_pkPrev;      // 0x08
    T m_element;                // 0x10
};

template <class T> class NiTPointerAllocator {};

template <class TheAllocator, class T>
class NiTPointerListBase
{
public:
    T Remove(const T& element);
    T RemovePos(NiTListIterator& kPos);

    NiTListIterator GetHeadPos() const { return m_pkHead; }
    T& GetNext(NiTListIterator& kPos) const
    {
        T& element = ((NiTListItem<T>*)kPos)->m_element;
        kPos = ((NiTListItem<T>*)kPos)->m_pkNext;
        return element;
    }
    NiTListIterator FindPos(const T& element, NiTListIterator kStart = 0) const
    {
        if (kStart == 0)
            kStart = GetHeadPos();
        while (kStart)
        {
            NiTListIterator kPos = kStart;
            if (element == GetNext(kStart))
                return kPos;
        }
        return 0;
    }

    NiTListItem<T>* m_pkHead;
};

typedef NiTPointerListBase<NiTPointerAllocator<unsigned __int64>, BSOcclusionShape*> ShapeList;

// src: PC_PDB_2019 0x141cab6d0
template <>
BSOcclusionShape* ShapeList::Remove(BSOcclusionShape* const& element)
{
    NiTListIterator kPos = FindPos(element);
    return kPos ? RemovePos(kPos) : element;
}
}   // namespace ns_NiTPointerListBase_Remove_BSOcclusionShape

// @f4 0x141cab720
namespace ns_NiTPointerListBase_NiTPointerAllocator_unsigned_int64_BSPortal_RemoveAll {
// Clears a singly linked node list, returning every node to the owning allocator.

struct ListNode
{
    ListNode* next;
    void* data;
    ListNode* link;
};

struct NodeAllocator;

void BSPointerAllocator_Deallocate(NodeAllocator* allocator, ListNode* node);

struct NodeList
{
    ListNode* head;
    ListNode* tail;
    unsigned int count;
};

void NiTPointerListBase_NiTPointerAllocator_unsigned_int64_BSPortal_RemoveAll(NodeList* list)
{
    ListNode* node = list->head;
    while (node)
    {
        ListNode* cur = node;
        node = node->next;
        cur->link = 0;
        BSPointerAllocator_Deallocate(reinterpret_cast<NodeAllocator*>(&list->count), cur);
    }
    list->count = 0;
    list->head = 0;
    list->tail = 0;
}
}   // namespace ns_NiTPointerListBase_NiTPointerAllocator_unsigned_int64_BSPortal_RemoveAll

// @f4 0x141cab780
namespace ns_NiTPointerListBase_RemoveAll_BSMultiBound {
// Ref-counted object; the release path is the engine's
// DecRefCount(): atomic decrement, DeleteThis() at zero.
struct NiRefObject
{
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long m_uiRefCount;   // +0x08

    void DecRefCount()
    {
        long refCount = _InterlockedDecrement(&m_uiRefCount);
        if (refCount == 0)
            DeleteThis();
    }
};

struct NiTListItem
{
    NiTListItem* m_pkNext;    // +0x00
    NiTListItem* m_pkPrev;    // +0x08
    NiRefObject* m_spObject;  // +0x10
};

// Node storage of the list.
struct NiTListPool
{
    uint32_t m_uiCount;   // +0x00
};

struct NiTList
{
    NiTListItem* m_pkFirst;   // +0x00
    NiTListItem* m_pkLast;    // +0x08
    NiTListPool m_kPool;      // +0x10
};

extern void BSPointerAllocator_Deallocate(NiTListPool* pool, NiTListItem* item);

// src: reasoned name (list node storage)
void NiTPointerListBase_RemoveAll_BSMultiBound(NiTList* list)
{
    NiTListItem* next = list->m_pkFirst;
    while (next)
    {
        NiTListItem* item = next;
        next = next->m_pkNext;

        if (item->m_spObject)
        {
            NiRefObject* object = item->m_spObject;
            item->m_spObject = 0;
            object->DecRefCount();
        }

        BSPointerAllocator_Deallocate(&list->m_kPool, item);
    }

    list->m_kPool.m_uiCount = 0;
    list->m_pkFirst = 0;
    list->m_pkLast = 0;
}
}   // namespace ns_NiTPointerListBase_RemoveAll_BSMultiBound

// @f4 0x141cab7f0
namespace ns_NiTPointerListBase_RemoveHead_BSOcclusionShape {
struct ListItem;

// Node of a doubly linked pointer list (NiTPointerList layout).
struct ListNode
{
    ListNode* next;
    ListNode* prev;  // 0x08
    ListItem* item;  // 0x10
};

// The list's node allocator; the element count is its first field.
struct NodeAllocator
{
    uint32_t count;
};

// Doubly linked list of item pointers.
struct PointerList
{
    ListNode* head;
    ListNode* tail;           // 0x08
    NodeAllocator allocator;  // 0x10

    ListItem* NiTPointerListBase_RemoveHead_BSOcclusionShape();
};

void BSPointerAllocator_Deallocate(NodeAllocator* allocator, ListNode* node);

// Unlinks the first node, returns it to the allocator and hands back its item.
ListItem* PointerList::NiTPointerListBase_RemoveHead_BSOcclusionShape()
{
    ListNode* node = head;
    head = node->next;
    if (head)
        head->prev = 0;
    else
        tail = 0;
    ListItem* item = node->item;
    node->item = 0;
    BSPointerAllocator_Deallocate(&allocator, node);
    --allocator.count;
    return item;
}
}   // namespace ns_NiTPointerListBase_RemoveHead_BSOcclusionShape

// @f4 0x141cab840
namespace ns_NiTPointerListBase_RemovePos_BSOcclusionShape {
class BSOcclusionShape;

typedef void* NiTListIterator;

class BSPointerAllocator
{
public:
    void Deallocate(void* apMemory);

    uint32_t m_uiCount;     // 0x00 (list count lives in the allocator base)
};

template <class T>
class NiTPointerAllocator : public BSPointerAllocator
{
};

template <class T>
class NiTListItem
{
public:
    NiTListItem* m_pkNext;      // 0x00
    NiTListItem* m_pkPrev;      // 0x08
    T m_element;                // 0x10
};

template <class TheAllocator, class T>
class NiTPointerListBase
{
public:
    T RemovePos(NiTListIterator& kPos);

    NiTListItem<T>* m_pkHead;       // 0x00
    NiTListItem<T>* m_pkTail;       // 0x08
    TheAllocator m_kAllocator;      // 0x10

    void FreeNode(NiTListItem<T>* pkNode)
    {
        pkNode->m_element = 0;
        m_kAllocator.Deallocate(pkNode);
        --m_kAllocator.m_uiCount;
    }

    T RemoveHead()
    {
        NiTListItem<T>* pkNode = m_pkHead;
        m_pkHead = pkNode->m_pkNext;
        if (m_pkHead)
            m_pkHead->m_pkPrev = 0;
        else
            m_pkTail = 0;
        T element = pkNode->m_element;
        FreeNode(pkNode);
        return element;
    }

    T RemoveTail()
    {
        NiTListItem<T>* pkNode = m_pkTail;
        m_pkTail = pkNode->m_pkPrev;
        if (m_pkTail)
            m_pkTail->m_pkNext = 0;
        else
            m_pkHead = 0;
        T element = pkNode->m_element;
        FreeNode(pkNode);
        return element;
    }
};

// src: PC_PDB_2019 0x141cab840
template <>
BSOcclusionShape* NiTPointerListBase<NiTPointerAllocator<unsigned __int64>, BSOcclusionShape*>::RemovePos(NiTListIterator& kPos)
{
    NiTListItem<BSOcclusionShape*>* pkPos = (NiTListItem<BSOcclusionShape*>*)kPos;
    if (pkPos == m_pkHead)
    {
        kPos = pkPos->m_pkNext;
        return RemoveHead();
    }
    if (pkPos == m_pkTail)
    {
        kPos = 0;
        return RemoveTail();
    }
    NiTListItem<BSOcclusionShape*>* pkPrev = pkPos->m_pkPrev;
    NiTListItem<BSOcclusionShape*>* pkNext = pkPos->m_pkNext;
    kPos = pkNext;
    if (pkPrev)
        pkPrev->m_pkNext = pkNext;
    if (pkNext)
        pkNext->m_pkPrev = pkPrev;
    BSOcclusionShape* element = pkPos->m_element;
    FreeNode(pkPos);
    return element;
}
}   // namespace ns_NiTPointerListBase_RemovePos_BSOcclusionShape

// @f4 0x141cab910
namespace ns_NiTPointerListBase_RemoveTail_BSOcclusionShape {
struct Node
{
    Node* next;
    Node* prev;
    void* value;
};

struct List
{
    Node* first;
    Node* last;
    uint32_t count;
};

void BSPointerAllocator_Deallocate(uint32_t* count, Node* node);

void* NiTPointerListBase_RemoveTail_BSOcclusionShape(List* list)
{
    Node* node = list->last;
    Node* prev = node->prev;
    list->last = prev;
    if (prev)
        prev->next = nullptr;
    else
        list->first = nullptr;
    void* value = node->value;
    node->value = nullptr;
    BSPointerAllocator_Deallocate(&list->count, node);
    --list->count;
    return value;
}
}   // namespace ns_NiTPointerListBase_RemoveTail_BSOcclusionShape

// @f4 0x142af4600
namespace ns_init_BSMultiBoundRoom_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSMultiBoundRoom_ms_RTTI;
extern TypeInfo NiObject_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSMultiBoundRoom type by name.  src: STRING "BSMultiBoundRoom"
void init_BSMultiBoundRoom_ms_RTTI()
{
    NiRTTI_ctor(&BSMultiBoundRoom_ms_RTTI, "BSMultiBoundRoom", &NiObject_ms_RTTI);
}
}   // namespace ns_init_BSMultiBoundRoom_ms_RTTI
