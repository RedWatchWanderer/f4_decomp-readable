// Functions of shared/nvflex/CollisionGeometryCache in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <windows.h>

// @f4 0x1402592c0
namespace ns_std_Tree_Insert_nohint_bool_pair_char_double_Tree_node_pair_char_double_void {
extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

// A red-black tree node of a std::map-style container keyed by a 64-bit unsigned value (the Visual C++ 2012 _Tree
// node layout: left, parent, right, colour, nil flag, then the value).
struct TreeValue
{
	unsigned long long m_key;
};

struct TreeNode
{
	TreeNode* m_left;    // 00
	TreeNode* m_parent;  // 08
	TreeNode* m_right;   // 10
	char                m_color;   // 18
	char                m_isNil;   // 19
	TreeValue m_value;   // 20
};

struct TreeIterator
{
	TreeNode* m_node;

	TreeIterator(TreeNode* a_node) : m_node(a_node) {}

	void Decrement()
	{
		if (m_node->m_isNil)
			m_node = m_node->m_right;
		else if (!m_node->m_left->m_isNil)
		{
			TreeNode* node = m_node->m_left;
			while (!node->m_right->m_isNil)
				node = node->m_right;
			m_node = node;
		}
		else
		{
			TreeNode* parent;
			while (!(parent = m_node->m_parent)->m_isNil && m_node == parent->m_left)
				m_node = parent;
			if (!m_node->m_isNil)
				m_node = parent;
		}
	}
};

struct TreeInsertResult
{
	TreeIterator m_where;
	bool                   m_inserted;

	TreeInsertResult(const TreeIterator& a_where, bool a_inserted) :
		m_where(a_where), m_inserted(a_inserted) {}
};

// The tree itself: the head (sentinel) node, then the element count.
struct Tree
{
	TreeNode* m_head;  // 00
	unsigned long long  m_size;  // 08

	TreeIterator std_Tree_Insert_at_CollisionGeometryCache(bool a_addLeft, TreeNode* a_where, TreeValue& a_value,
		TreeNode* a_node);

	void FreeNode(TreeNode* a_node)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(a_node, false);
	}

	TreeInsertResult std_Tree_Insert_nohint_bool_pair_char_double_Tree_node_pair_char_double_void(bool a_leftish, TreeValue& a_value, TreeNode* a_node);
};

// Inserts a node unless its key is already present (std::_Tree::_Insert_nohint of a unique-key tree); a duplicate's
// node is freed through the memory manager.
TreeInsertResult Tree::std_Tree_Insert_nohint_bool_pair_char_double_Tree_node_pair_char_double_void(bool a_leftish, TreeValue& a_value,
	TreeNode* a_node)
{
	TreeNode* tryNode = m_head->m_parent;
	TreeNode* whereNode = m_head;
	bool addLeft = true;

	while (!tryNode->m_isNil)
	{
		whereNode = tryNode;
		if (a_leftish)
			addLeft = !(tryNode->m_value.m_key < a_value.m_key);
		else
			addLeft = a_value.m_key < tryNode->m_value.m_key;
		tryNode = addLeft ? tryNode->m_left : tryNode->m_right;
	}

	TreeIterator where(whereNode);
	if (!addLeft)
		;
	else if (where.m_node == m_head->m_left)
		return TreeInsertResult(std_Tree_Insert_at_CollisionGeometryCache(true, whereNode, a_value, a_node), true);
	else
		where.Decrement();

	if (where.m_node->m_value.m_key < a_value.m_key)
		return TreeInsertResult(std_Tree_Insert_at_CollisionGeometryCache(addLeft, whereNode, a_value, a_node), true);

	FreeNode(a_node);
	return TreeInsertResult(where, false);
}
}   // namespace ns_std_Tree_Insert_nohint_bool_pair_char_double_Tree_node_pair_char_double_void

// @f4 0x140259430
namespace ns_std_Tree_Insert_nohint_CollisionGeometryCache {
extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

// A red-black tree node of a std::map-style container keyed by a 64-bit unsigned value (the Visual C++ 2012 _Tree
// node layout: left, parent, right, colour, nil flag, then the value).
struct TreeValue
{
	unsigned long long m_key;
};

struct TreeNode
{
	TreeNode* m_left;    // 00
	TreeNode* m_parent;  // 08
	TreeNode* m_right;   // 10
	char                m_color;   // 18
	char                m_isNil;   // 19
	TreeValue m_value;   // 20
};

struct TreeIterator
{
	TreeNode* m_node;

	TreeIterator(TreeNode* a_node) : m_node(a_node) {}

	void Decrement()
	{
		if (m_node->m_isNil)
			m_node = m_node->m_right;
		else if (!m_node->m_left->m_isNil)
		{
			TreeNode* node = m_node->m_left;
			while (!node->m_right->m_isNil)
				node = node->m_right;
			m_node = node;
		}
		else
		{
			TreeNode* parent;
			while (!(parent = m_node->m_parent)->m_isNil && m_node == parent->m_left)
				m_node = parent;
			if (!m_node->m_isNil)
				m_node = parent;
		}
	}
};

struct TreeInsertResult
{
	TreeIterator m_where;
	bool                   m_inserted;

	TreeInsertResult(const TreeIterator& a_where, bool a_inserted) :
		m_where(a_where), m_inserted(a_inserted) {}
};

// The tree itself: the head (sentinel) node, then the element count.
struct Tree
{
	TreeNode* m_head;  // 00
	unsigned long long  m_size;  // 08

	TreeIterator std_Tree_Insert_at_CollisionGeometryCache_2(bool a_addLeft, TreeNode* a_where, TreeValue& a_value,
		TreeNode* a_node);

	void FreeNode(TreeNode* a_node)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(a_node, false);
	}

	TreeInsertResult std_Tree_Insert_nohint_CollisionGeometryCache(bool a_leftish, TreeValue& a_value, TreeNode* a_node);
};

// Inserts a node unless its key is already present (std::_Tree::_Insert_nohint of a unique-key tree); a duplicate's
// node is freed through the memory manager.
TreeInsertResult Tree::std_Tree_Insert_nohint_CollisionGeometryCache(bool a_leftish, TreeValue& a_value,
	TreeNode* a_node)
{
	TreeNode* tryNode = m_head->m_parent;
	TreeNode* whereNode = m_head;
	bool addLeft = true;

	while (!tryNode->m_isNil)
	{
		whereNode = tryNode;
		if (a_leftish)
			addLeft = !(tryNode->m_value.m_key < a_value.m_key);
		else
			addLeft = a_value.m_key < tryNode->m_value.m_key;
		tryNode = addLeft ? tryNode->m_left : tryNode->m_right;
	}

	TreeIterator where(whereNode);
	if (!addLeft)
		;
	else if (where.m_node == m_head->m_left)
		return TreeInsertResult(std_Tree_Insert_at_CollisionGeometryCache_2(true, whereNode, a_value, a_node), true);
	else
		where.Decrement();

	if (where.m_node->m_value.m_key < a_value.m_key)
		return TreeInsertResult(std_Tree_Insert_at_CollisionGeometryCache_2(addLeft, whereNode, a_value, a_node), true);

	FreeNode(a_node);
	return TreeInsertResult(where, false);
}
}   // namespace ns_std_Tree_Insert_nohint_CollisionGeometryCache

// @f4 0x140259800
namespace ns_std_Wrap_alloc_destroy_List_node_pair_double_double_void {
// Does nothing (an empty override or callback).
void std_Wrap_alloc_destroy_List_node_pair_double_double_void()
{
}
}   // namespace ns_std_Wrap_alloc_destroy_List_node_pair_double_double_void

// @f4 0x140259810
namespace ns_std_allocator_destroy_List_node_pair_double_double_void {
// Does nothing (an empty override or callback).
void std_allocator_destroy_List_node_pair_double_double_void()
{
}
}   // namespace ns_std_allocator_destroy_List_node_pair_double_double_void

// @f4 0x140259820
namespace ns_std_allocator_traits_destroy_CollisionGeometryCache {
// Does nothing (an empty override or callback).
void std_allocator_traits_destroy_CollisionGeometryCache()
{
}
}   // namespace ns_std_allocator_traits_destroy_CollisionGeometryCache

// @f4 0x140259830
namespace ns_std_Wrap_alloc_destroy_Tree_node_pair_char_double_void {
// Does nothing (an empty override or callback).
void std_Wrap_alloc_destroy_Tree_node_pair_char_double_void()
{
}
}   // namespace ns_std_Wrap_alloc_destroy_Tree_node_pair_char_double_void

// @f4 0x140259840
namespace ns_std_allocator_destroy_Tree_node_pair_char_double_void {
// Does nothing (an empty override or callback).
void std_allocator_destroy_Tree_node_pair_char_double_void()
{
}
}   // namespace ns_std_allocator_destroy_Tree_node_pair_char_double_void

// @f4 0x140259850
namespace ns_std_allocator_traits_destroy_CollisionGeometryCache_2 {
// Does nothing (an empty override or callback).
void std_allocator_traits_destroy_CollisionGeometryCache_2()
{
}
}   // namespace ns_std_allocator_traits_destroy_CollisionGeometryCache_2

// @f4 0x140259860
namespace ns_std_Wrap_alloc_destroy_Tree_node_pair_char_pair_long_double_void {
// Does nothing (an empty override or callback).
void std_Wrap_alloc_destroy_Tree_node_pair_char_pair_long_double_void()
{
}
}   // namespace ns_std_Wrap_alloc_destroy_Tree_node_pair_char_pair_long_double_void

// @f4 0x140259870
namespace ns_std_allocator_destroy_Tree_node_pair_char_pair_long_double_void {
// Does nothing (an empty override or callback).
void std_allocator_destroy_Tree_node_pair_char_pair_long_double_void()
{
}
}   // namespace ns_std_allocator_destroy_Tree_node_pair_char_pair_long_double_void

// @f4 0x140259880
namespace ns_std_allocator_traits_destroy_CollisionGeometryCache_3 {
// Does nothing (an empty override or callback).
void std_allocator_traits_destroy_CollisionGeometryCache_3()
{
}
}   // namespace ns_std_allocator_traits_destroy_CollisionGeometryCache_3

// @f4 0x140259890
namespace ns_std_Wrap_alloc_destroy_pair_double_double {
void std_Wrap_alloc_destroy_pair_double_double()
{
}
}   // namespace ns_std_Wrap_alloc_destroy_pair_double_double

// @f4 0x1402598a0
namespace ns_std_allocator_destroy_pair_double_double {
// Does nothing (an empty override or callback).
void std_allocator_destroy_pair_double_double()
{
}
}   // namespace ns_std_allocator_destroy_pair_double_double

// @f4 0x1402598b0
namespace ns_std_allocator_traits_destroy_CollisionGeometryCache_4 {
// Does nothing (an empty override or callback).
void std_allocator_traits_destroy_CollisionGeometryCache_4()
{
}
}   // namespace ns_std_allocator_traits_destroy_CollisionGeometryCache_4

// @f4 0x1402598c0
namespace ns_std_Wrap_alloc_destroy_pair_char_double {
// Does nothing (an empty override or callback).
void std_Wrap_alloc_destroy_pair_char_double()
{
}
}   // namespace ns_std_Wrap_alloc_destroy_pair_char_double

// @f4 0x1402598d0
namespace ns_std_allocator_destroy_pair_char_double {
// Does nothing (an empty override or callback).
void std_allocator_destroy_pair_char_double()
{
}
}   // namespace ns_std_allocator_destroy_pair_char_double

// @f4 0x1402598e0
namespace ns_std_allocator_traits_destroy_allocator_Tree_node_pair_char_double_void_pair_char_double {
// Does nothing (an empty override or callback).
void std_allocator_traits_destroy_allocator_Tree_node_pair_char_double_void_pair_char_double()
{
}
}   // namespace ns_std_allocator_traits_destroy_allocator_Tree_node_pair_char_double_void_pair_char_double

// @f4 0x1402598f0
namespace ns_std_Wrap_alloc_destroy_pair_char_pair_long_double {
// Does nothing (an empty override or callback).
void std_Wrap_alloc_destroy_pair_char_pair_long_double()
{
}
}   // namespace ns_std_Wrap_alloc_destroy_pair_char_pair_long_double

// @f4 0x140259900
namespace ns_std_allocator_destroy_pair_char_pair_long_double {
// Does nothing (an empty override or callback).
void std_allocator_destroy_pair_char_pair_long_double()
{
}
}   // namespace ns_std_allocator_destroy_pair_char_pair_long_double

// @f4 0x140259910
namespace ns_std_allocator_traits_destroy_CollisionGeometryCache_5 {
// Does nothing (an empty override or callback).
void std_allocator_traits_destroy_CollisionGeometryCache_5()
{
}
}   // namespace ns_std_allocator_traits_destroy_CollisionGeometryCache_5

// @f4 0x140259920
namespace ns_hkArrayUtil_destruct_CollisionGeometryCache {
// Does nothing (an empty override or callback).
void hkArrayUtil_destruct_CollisionGeometryCache()
{
}
}   // namespace ns_hkArrayUtil_destruct_CollisionGeometryCache

// @f4 0x140259930
namespace ns_std_forward_double_CollisionGeometryCache {
// Returns the object itself.
void* std_forward_double_CollisionGeometryCache(void* self) { return self; }
}   // namespace ns_std_forward_double_CollisionGeometryCache

// @f4 0x140259940
namespace ns_std_forward_std_List_node_std_pair_double_double_void {
// Returns the object itself.
void* std_forward_std_List_node_std_pair_double_double_void(void* self) { return self; }
}   // namespace ns_std_forward_std_List_node_std_pair_double_double_void

// @f4 0x140259950
namespace ns_std_forward_std_Tree_node_std_pair_char_double_void {
// Returns the object itself.
void* std_forward_std_Tree_node_std_pair_char_double_void(void* self) { return self; }
}   // namespace ns_std_forward_std_Tree_node_std_pair_char_double_void

// @f4 0x140259960
namespace ns_std_forward_std_Tree_node_std_pair_char_std_pair_long_double_void {
// Returns the object itself.
void* std_forward_std_Tree_node_std_pair_char_std_pair_long_double_void(void* self) { return self; }
}   // namespace ns_std_forward_std_Tree_node_std_pair_char_std_pair_long_double_void

// @f4 0x140259970
namespace ns_std_forward_std_pair_char_double_CollisionGeometryCache {
void *std_forward_std_pair_char_double_CollisionGeometryCache(void *self)
{
    return self;
}
}   // namespace ns_std_forward_std_pair_char_double_CollisionGeometryCache

// @f4 0x140259980
namespace ns_std_forward_std_pair_char_std_pair_long_double_CollisionGeometryCache {
void *std_forward_std_pair_char_std_pair_long_double_CollisionGeometryCache(void *self)
{
    return self;
}
}   // namespace ns_std_forward_std_pair_char_std_pair_long_double_CollisionGeometryCache

// @f4 0x140259990
namespace ns_std_forward_CollisionGeometryCache {
void *std_forward_CollisionGeometryCache(void *self)
{
    return self;
}
}   // namespace ns_std_forward_CollisionGeometryCache

// @f4 0x1402599a0
namespace ns_std_forward_CollisionGeometryCache_2 {
// Returns the object itself.
void* std_forward_CollisionGeometryCache_2(void* self) { return self; }
}   // namespace ns_std_forward_CollisionGeometryCache_2

// @f4 0x1402599b0
namespace ns_std_forward_char {
// Returns the object itself.
void* std_forward_char(void* self) { return self; }
}   // namespace ns_std_forward_char

// @f4 0x1402599c0
namespace ns_std_forward_long {
// Returns the object itself.
void* std_forward_long(void* self) { return self; }
}   // namespace ns_std_forward_long

// @f4 0x1402599d0
namespace ns_std_forward_double_CollisionGeometryCache_2 {
// Returns the object itself.
void* std_forward_double_CollisionGeometryCache_2(void* self) { return self; }
}   // namespace ns_std_forward_double_CollisionGeometryCache_2

// @f4 0x1402599e0
namespace ns_std_forward_std_pair_long_double {
// Returns the object itself.
void* std_forward_std_pair_long_double(void* self) { return self; }
}   // namespace ns_std_forward_std_pair_long_double

// @f4 0x1402599f0
namespace ns_std_forward_std_pair_double_double {
// Returns the object itself.
void* std_forward_std_pair_double_double(void* self) { return self; }
}   // namespace ns_std_forward_std_pair_double_double

// @f4 0x140259a00
namespace ns_std_forward_std_pair_char_double_CollisionGeometryCache_2 {
// Returns the object itself.
void* std_forward_std_pair_char_double_CollisionGeometryCache_2(void* self) { return self; }
}   // namespace ns_std_forward_std_pair_char_double_CollisionGeometryCache_2

// @f4 0x140259a10
namespace ns_std_forward_std_pair_char_std_pair_long_double_CollisionGeometryCache_2 {
// Returns the object itself.
void* std_forward_std_pair_char_std_pair_long_double_CollisionGeometryCache_2(void* self) { return self; }
}   // namespace ns_std_forward_std_pair_char_std_pair_long_double_CollisionGeometryCache_2

// @f4 0x140259a20
namespace ns_std_forward_CollisionGeometryCache_3 {
// Returns the object itself.
void* std_forward_CollisionGeometryCache_3(void* self) { return self; }
}   // namespace ns_std_forward_CollisionGeometryCache_3

// @f4 0x140259a30
namespace ns_std_forward_CollisionGeometryCache_4 {
// Returns the object itself.
void* std_forward_CollisionGeometryCache_4(void* self) { return self; }
}   // namespace ns_std_forward_CollisionGeometryCache_4

// @f4 0x140259a40
namespace ns_std_forward_bool {
// Returns the object itself.
void* std_forward_bool(void* self) { return self; }
}   // namespace ns_std_forward_bool

// @f4 0x140259a50
namespace ns_hkAllocateStack_hkHandle_short_32767_hknpShapeInstanceIdDiscriminant {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkLifoAllocator_allocateFromNewSlab(void* stack, int bytes);

struct hkLifoAllocator {
    uint64_t unk00[2];
    int32_t m_maxAllocSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
};

struct hkMemoryRouter {
    hkLifoAllocator m_stack;
};

typedef uint16_t Elem;

Elem* hkAllocateStack_hkHandle_short_32767_hknpShapeInstanceIdDiscriminant(int numElems) {
    hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int bytes = ((numElems * (int)sizeof(Elem)) + 0x7f) & ~0x7f;
    uint8_t* cur = r->m_stack.m_cur;
    uint8_t* next = cur + bytes;
    if (bytes <= r->m_stack.m_maxAllocSize && next <= r->m_stack.m_end) {
        r->m_stack.m_cur = next;
        return (Elem*)cur;
    }
    return (Elem*)hkLifoAllocator_allocateFromNewSlab(&r->m_stack, bytes);
}
}   // namespace ns_hkAllocateStack_hkHandle_short_32767_hknpShapeInstanceIdDiscriminant

// @f4 0x140259aa0
namespace ns_hkDeallocateStack_hkHandle_short_32767_hknpShapeInstanceIdDiscriminant {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern unsigned long hkMemoryRouter_s_memoryRouter;

struct ThreadScratchAllocator;
extern void hkLifoAllocator_slowBlockFree(ThreadScratchAllocator* allocator, void* memory, int alignedBytes);

struct ThreadScratchAllocator
{
    void* owner;
    void* backingAllocator;
    int smallAllocationLimit;
    unsigned int flags;
    char* top;
    void* storage;
    char* base;

    void Release(void* memory, int bytes)
    {
        int alignedBytes = (bytes + 15) & ~15;
        if (bytes <= smallAllocationLimit &&
            static_cast<char*>(memory) + alignedBytes == top &&
            base != memory) {
            top = static_cast<char*>(memory);
            return;
        }
        hkLifoAllocator_slowBlockFree(this, memory, alignedBytes);
    }
};

// src: reasoned name; returns the latest rounded wide-character allocation to thread scratch storage.
void ReleaseWideCharacterScratch(void* memory, int characterCount)
{
    int bytes = (characterCount * 2 + 127) & ~127;
    ThreadScratchAllocator* allocator = static_cast<ThreadScratchAllocator*>(
        TlsGetValue(hkMemoryRouter_s_memoryRouter));
    allocator->Release(memory, bytes);
}
}   // namespace ns_hkDeallocateStack_hkHandle_short_32767_hknpShapeInstanceIdDiscriminant

// @f4 0x140259b80
namespace ns_std_Tree_insert_CollisionGeometryCache_2 {
// The 0x18-byte value copied into a fresh node.  src: reasoned name
typedef struct
{
    void* p0;       // 0x00
    uint32_t v8;    // 0x08
    void* p10;      // 0x10
} NodeBlock;

// A source entry handed to the insert helper.  src: reasoned name
typedef struct
{
    void* v;        // 0x00
} SourceEntry;

typedef struct
{
    char pad0[0x18];
    uint8_t flag18;   // 0x18
    uint8_t flag19;   // 0x19
    char pad1[6];
    NodeBlock block;  // 0x20
} Node;

void* std_Tree_buy_Buynode0_CollisionGeometryCache_2(void* a, void* b, SourceEntry c);
void std_Tree_Insert_hint_CollisionGeometryCache_2(void* a, void* b, SourceEntry c, void* d, void* e);

// Creates a node, fills in its copied value and links it through the helper.
// src: reasoned name - the table it builds is not identified yet
void* LinkNode(void* a, void* b, SourceEntry c, NodeBlock* d)
{
    Node* node = (Node*)std_Tree_buy_Buynode0_CollisionGeometryCache_2(a, b, c);
    node->flag18 = 0;
    node->flag19 = 0;
    NodeBlock* blk = &node->block;
    if (blk != 0)
    {
        blk->p0 = d->p0;
        blk->v8 = d->v8;
        blk->p10 = d->p10;
    }
    std_Tree_Insert_hint_CollisionGeometryCache_2(a, b, c, blk, node);
    return b;
}
}   // namespace ns_std_Tree_insert_CollisionGeometryCache_2

// @f4 0x140259cd0
namespace ns_NVFlex_Timer_NVFlex_timer_CPU_ctor {
extern uint8_t NVFlex_timerOff;
extern uint8_t NVFlex_timerInitialized;
extern int MemoryManager_Instance_uiinitFence;

struct Node {
    Node* prev;
    Node* next;
    double accumulated;
    double timestamp;
};

extern Node* NVFlex_timeStack;
extern uint64_t NVFlex_timeStack__Mysize;
extern CRITICAL_SECTION NVFlex_critSec;

extern MemoryManager MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(MemoryManager* heap, int* state);
double NVFlex_getTimeDouble();
void NVFlex_setupTimer();

extern "C" __declspec(dllimport) void nvtxRangePushA(const char* name);

namespace std {
    __declspec(dllimport, noreturn) void _Xbad_alloc();
    __declspec(dllimport, noreturn) void _Xlength_error(const char* message);
}

struct Scope {
    const char* name;
    double time;
    uint8_t flag;
};

// src: PC_PDB_2019 0x140259cd0
Scope* NVFlex_Timer_NVFlex_timer_CPU_ctor(Scope* scope, const char* name)
{
    scope->name = name;
    scope->flag = NVFlex_timerOff;
    nvtxRangePushA(name);

    if (scope->flag == 0)
    {
        scope->time = NVFlex_getTimeDouble();
        if (NVFlex_timerInitialized == 0)
        {
            NVFlex_setupTimer();
            NVFlex_timerInitialized = 1;
        }
        if (NVFlex_timeStack__Mysize != 0)
        {
            Node* head = NVFlex_timeStack;
            double value = scope->time;
            Node* node = head->next;
            node->accumulated += value - node->timestamp;
        }

        EnterCriticalSection(&NVFlex_critSec);

        Node* head = NVFlex_timeStack;
        double value = scope->time;
        Node* oldNext = head->next;

        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        Node* node = static_cast<Node*>(MemoryManager_Instance_cbuffer.Allocate(0x20, 0, false));
        if (node == 0)
            std::_Xbad_alloc();

        Node** nextSlot = &node->next;
        node->prev = head;
        if (nextSlot != 0)
            *nextSlot = oldNext;

        double* valueSlot = &node->accumulated;
        if (valueSlot != 0)
        {
            valueSlot[1] = value;
            valueSlot[0] = 0.0;
        }

        if (0x7fffffffffffffeULL - NVFlex_timeStack__Mysize < 1)
            std::_Xlength_error("list<T> too long");
        ++NVFlex_timeStack__Mysize;

        head->next = node;
        node->next->prev = node;

        LeaveCriticalSection(&NVFlex_critSec);
    }
    return scope;
}
}   // namespace ns_NVFlex_Timer_NVFlex_timer_CPU_ctor

// @f4 0x140259f10
namespace ns_std_Wrap_alloc_ctor_CollisionGeometryCache {
// Returns the object it is given, unchanged.
void* std_Wrap_alloc_ctor_CollisionGeometryCache(void* object)
{
    return object;
}
}   // namespace ns_std_Wrap_alloc_ctor_CollisionGeometryCache

// @f4 0x140259f20
namespace ns_std_Wrap_alloc_ctor_CollisionGeometryCache_2 {
// Returns the object itself.
void* std_Wrap_alloc_ctor_CollisionGeometryCache_2(void* self) { return self; }
}   // namespace ns_std_Wrap_alloc_ctor_CollisionGeometryCache_2

// @f4 0x140259f30
namespace ns_std_Wrap_alloc_ctor_CollisionGeometryCache_3 {
uint64_t std_Wrap_alloc_ctor_CollisionGeometryCache_3(uint64_t value)
{
    return value;
}
}   // namespace ns_std_Wrap_alloc_ctor_CollisionGeometryCache_3

// @f4 0x140259f40
namespace ns_std_allocator_std_List_node_std_pair_double_double_void_ctor {
// Returns the object itself.
void* std_allocator_std_List_node_std_pair_double_double_void_ctor(void* self) { return self; }
}   // namespace ns_std_allocator_std_List_node_std_pair_double_double_void_ctor

// @f4 0x140259f50
namespace ns_std_allocator_std_Tree_node_std_pair_char_double_void_ctor {
// Returns the object itself.
void* std_allocator_std_Tree_node_std_pair_char_double_void_ctor(void* self) { return self; }
}   // namespace ns_std_allocator_std_Tree_node_std_pair_char_double_void_ctor

// @f4 0x140259f60
namespace ns_std_allocator_std_Tree_node_std_pair_char_std_pair_long_double_void_ctor {
// Returns the object itself.
void* std_allocator_std_Tree_node_std_pair_char_std_pair_long_double_void_ctor(void* self) { return self; }
}   // namespace ns_std_allocator_std_Tree_node_std_pair_char_std_pair_long_double_void_ctor

// @f4 0x140259f70
namespace ns_hkArray_ctor_CollisionGeometryCache {
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
    int32_t unk08;
    uint32_t unk0c;
};

extern "C" TargetStruct* hkArray_ctor_CollisionGeometryCache(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk04 = 0;
    self->unk08 = 0;
    self->unk0c = static_cast<int32_t>(0x80000000);

    return self;
}
}   // namespace ns_hkArray_ctor_CollisionGeometryCache

// @f4 0x140259f90
namespace ns_hkArrayBase_hkHandle_short_32767_hknpShapeInstanceIdDiscriminant_ctor {
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
    int32_t unk08;
    uint32_t unk0c;
};

extern "C" TargetStruct* hkArrayBase_hkHandle_short_32767_hknpShapeInstanceIdDiscriminant_ctor(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk04 = 0;
    self->unk08 = 0;
    self->unk0c = static_cast<int32_t>(0x80000000);

    return self;
}
}   // namespace ns_hkArrayBase_hkHandle_short_32767_hknpShapeInstanceIdDiscriminant_ctor

// @f4 0x140259fb0
namespace ns_hkLocalArray_hkHandle_short_32767_hknpShapeInstanceIdDiscriminant_ctor {
// Havok's per-thread LIFO (stack) allocator, the first member of the memory router.  src: reasoned
struct hkLifoAllocator {
    void* vtable;      // src: reasoned
    void* m_impl;      // src: reasoned
    int m_slabSize;    // src: reasoned
    char* m_cur;       // src: reasoned
    char* m_end;       // src: reasoned

    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);  // slowBlockAlloc  src: reasoned

    void* fastBlockAlloc(int numBytesIn) {
        int numBytes = (numBytesIn + 127) & ~127;
        void* result = m_cur;
        char* nextPtr = m_cur + numBytes;
        if (numBytes <= m_slabSize && nextPtr <= m_end) {
            m_cur = nextPtr;
            return result;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }
};

extern DWORD hkMemoryRouter_s_memoryRouter;  // TLS slot of the memory router  src: reasoned

// src: PC_PDB_2019 0x140259fb0 (hkHandle<short,32767,hknpShapeInstanceIdDiscriminant>)
typedef short hknpShapeInstanceId;

// src: PC_PDB_2019 0x140259fb0 (hkLocalArray<...>, 32 bytes)
struct hkLocalArray_140259fb0 {
    hknpShapeInstanceId* m_data;          // src: reasoned (hkArray)
    int m_size;                                     // src: reasoned (hkArray)
    int m_capacityAndFlags;                         // src: reasoned (hkArray)
    hknpShapeInstanceId* m_localMemory;   // src: PC_PDB_2019 0x140259fb0
    int m_initialCapacity;                          // src: PC_PDB_2019 0x140259fb0

    hkLocalArray_140259fb0* hkLocalArray_hkHandle_short_32767_hknpShapeInstanceIdDiscriminant_ctor(int capacity);
};

// src: PC_PDB_2019 0x140259fb0 (hkLocalArray<...>::hkLocalArray(capacity))
hkLocalArray_140259fb0* hkLocalArray_140259fb0::hkLocalArray_hkHandle_short_32767_hknpShapeInstanceIdDiscriminant_ctor(int capacity) {
    m_data = 0;
    m_size = 0;
    m_capacityAndFlags = (int)0x80000000;
    m_initialCapacity = capacity;
    hknpShapeInstanceId* memory = 0;
    if (capacity) {
        hkLifoAllocator* stack = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        memory = (hknpShapeInstanceId*)stack->fastBlockAlloc(capacity * (int)sizeof(hknpShapeInstanceId));
    }
    m_data = memory;
    m_localMemory = memory;
    m_capacityAndFlags = capacity | (int)0x80000000;
    return this;
}
}   // namespace ns_hkLocalArray_hkHandle_short_32767_hknpShapeInstanceIdDiscriminant_ctor
