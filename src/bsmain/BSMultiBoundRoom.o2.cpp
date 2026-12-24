// Functions of bsmain/BSMultiBoundRoom in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <stdint.h>
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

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
void BSMultiBoundNode_ctor_void(MultiBound* bound) throw();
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
    MultiBound() { BSMultiBoundNode_ctor_void(this); }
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

void NiTPointerListBase_RemovePos_BSMultiBoundRoom(KeyedList168* list, KeyedListNode168** node);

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
            NiTPointerListBase_RemovePos_BSMultiBoundRoom(l, &node);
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
