// Functions of bssystem/BSSystemFileStreamer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <new>
#include <emmintrin.h>
#include <intrin.h>
#include "BSFixedString.h"
#include "BSReadWriteLock.h"
#include "BSTArray_inst.h"
#include <atomic>
#include "BSTArray.h"

// @f4 0x141b49050
namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_BSSystemFileStreamer_4 {
struct TaggedRBNode {
    TaggedRBNode* left;
    TaggedRBNode* right;
    uint64_t entryField2;
    uintptr_t parentAndColor;

    TaggedRBNode* GetParent() const {
        return reinterpret_cast<TaggedRBNode*>(parentAndColor & ~static_cast<uintptr_t>(1));
    }
    void SetParent(TaggedRBNode* p) {
        parentAndColor &= static_cast<uintptr_t>(1);
        parentAndColor |= reinterpret_cast<uintptr_t>(p);
    }
    bool IsBlack() const {
        return (parentAndColor & 1) != 0;
    }
    bool IsRed() const {
        return (~parentAndColor & 1) != 0;
    }
    void SetBlackMasked(bool b) {
        uintptr_t v = parentAndColor;
        if (b) {
            v |= 1;
        } else {
            v &= ~static_cast<uintptr_t>(1);
        }
        parentAndColor = v;
    }
};

extern void BSTIntrusiveRBTree_Rotate_BSSystemFileStreamer_2(TaggedRBNode*& root, TaggedRBNode* node);

static inline void RotateInline(TaggedRBNode*& root, TaggedRBNode* node) {
    TaggedRBNode* y = node->left;
    TaggedRBNode* p = node->GetParent();
    TaggedRBNode* yl = y->right;
    y->right = node;
    node->SetParent(y);
    node->left = yl;
    if (yl != 0) {
        yl->SetParent(node);
    }
    if (p == 0) {
        root = y;
    } else if (p->right == node) {
        p->right = y;
    } else {
        p->left = y;
    }
    y->SetParent(p);
}

// src: reasoned name (intrusive red-black tree delete fixup, right case)
bool FixupTaggedRBDeleteRight(TaggedRBNode*& root, TaggedRBNode*& x, TaggedRBNode*& xParent) {
    TaggedRBNode* w = xParent->left;
    if (w->IsRed()) {
        w->parentAndColor |= 1;
        xParent->parentAndColor &= ~static_cast<uintptr_t>(1);
        RotateInline(root, xParent);
        w = xParent->left;
    }
    TaggedRBNode* wl = w->right;
    TaggedRBNode* wr = w->left;
    bool done = false;
    if ((wl == 0 || wl->IsBlack()) && (wr == 0 || wr->IsBlack())) {
        w->parentAndColor &= ~static_cast<uintptr_t>(1);
        x = xParent;
        xParent = xParent->GetParent();
    } else {
        if (wr == 0 || wr->IsBlack()) {
            wl->parentAndColor |= 1;
            w->parentAndColor &= ~static_cast<uintptr_t>(1);
            BSTIntrusiveRBTree_Rotate_BSSystemFileStreamer_2(root, w);
            w = xParent->left;
        }
        w->SetBlackMasked(xParent->IsBlack());
        xParent->parentAndColor |= 1;
        if (w->left != 0) {
            w->left->parentAndColor |= 1;
        }
        RotateInline(root, xParent);
        done = true;
    }
    return done;
}
}   // namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_BSSystemFileStreamer_4

// @f4 0x141b49200
namespace ns_BSTIntrusiveRBTree_ResolveInsertUpwards_BSSystemFileStreamer {
struct RbNode {
    void* m_f00;            // 0x00
    void* m_f08;            // 0x08
    void* m_f10;            // 0x10
    void* m_f18;            // 0x18
    RbNode* m_left;         // 0x20
    RbNode* m_right;         // 0x28
    void* m_f30;            // 0x30
    union {
        unsigned __int64 m_parentColor;  // 0x38, parent pointer | colour
        RbNode* m_parent;
        unsigned char m_colorByte;
        struct {
            unsigned char m_color : 1;
        };
    };
};

struct RbTree {
    RbNode* m_root;         // 0x00
};

bool BSTIntrusiveRBTree_ResolveInsertUpwards_BSSystemFileStreamer(RbTree* self, RbNode** a, RbNode** b, RbNode* node) {
    RbNode* uncle = node->m_right;
    if (uncle != 0 && (unsigned char)(uncle->m_colorByte ^ 1) & 1) {
        (*b)->m_parentColor |= 1;
        uncle->m_parentColor |= 1;
        RbNode* grand = (RbNode*)(node->m_parentColor & ~(unsigned __int64)1);
        *b = grand;
        if (grand == 0)
            return true;
        *a = node;
        node->m_parentColor &= ~(unsigned __int64)1;
        return (*b)->m_color;
    }

    RbNode* n = *b;
    if (*a == n->m_right) {
        RbNode* y = n->m_right;
        RbNode* middle = y->m_left;
        unsigned __int64 parent = n->m_parentColor;
        y->m_left = n;
        n->m_parentColor &= 1;
        n->m_parentColor |= (unsigned __int64)y;
        parent &= ~(unsigned __int64)1;
        n->m_right = middle;
        if (middle != 0) {
            middle->m_parentColor &= 1;
            middle->m_parentColor |= (unsigned __int64)n;
        }
        if (parent == 0)
            self->m_root = y;
        else if (((RbNode*)parent)->m_left == n)
            ((RbNode*)parent)->m_left = y;
        else
            ((RbNode*)parent)->m_right = y;
        y->m_parentColor &= 1;
        y->m_parentColor |= parent;
        RbNode* oldA = *a;
        RbNode* oldB = *b;
        *b = oldA;
        *a = oldB;
    }

    RbNode* top = *b;
    top->m_parentColor |= 1;
    node->m_parentColor &= ~(unsigned __int64)1;
    RbNode* l = node->m_left;
    RbNode* lr = l->m_right;
    unsigned __int64 parent2 = node->m_parentColor;
    l->m_right = node;
    node->m_parentColor &= 1;
    node->m_parentColor |= (unsigned __int64)l;
    parent2 &= ~(unsigned __int64)1;
    node->m_left = lr;
    if (lr != 0) {
        lr->m_parentColor &= 1;
        lr->m_parentColor |= (unsigned __int64)node;
    }
    if (parent2 == 0)
        self->m_root = l;
    else if (((RbNode*)parent2)->m_right == node)
        ((RbNode*)parent2)->m_right = l;
    else
        ((RbNode*)parent2)->m_left = l;
    l->m_parentColor &= 1;
    l->m_parentColor |= (unsigned __int64)(RbNode*)parent2;
    return true;
}
}   // namespace ns_BSTIntrusiveRBTree_ResolveInsertUpwards_BSSystemFileStreamer

// @f4 0x141b49340
namespace ns_BSTIntrusiveRBTree_ResolveInsertUpwards_BSSystemFileStreamer_2 {
struct Node
{
    Node* unk00;
    Node* unk08;
    uint64_t unk10;
    uintptr_t link;
};

static inline bool invertedBit(Node* node)
{
    uint8_t bits = (uint8_t)node->link;
    uint8_t inverted = (uint8_t)~bits;
    return (inverted & 1) != 0;
}

static inline Node* parentOf(Node* node)
{
    return (Node*)(node->link & ~(uintptr_t)1);
}

static inline void setParent(Node* node, Node* parent)
{
    node->link = (node->link & 1) | (uintptr_t)parent;
}

// src: PC_PDB_2019 0x141b49340
bool BSTIntrusiveRBTree_ResolveInsertUpwards_BSSystemFileStreamer_2(Node** root, Node** a, Node** b, Node* node)
{
    Node* right = node->unk08;
    if (right != 0 && invertedBit(right))
    {
        Node* first = *b;
        first->link |= 1;
        right->link |= 1;
        Node* p = parentOf(node);
        *b = p;
        if (p == 0)
            return true;
        *a = node;
        node->link &= ~(uintptr_t)1;
        return (*b)->link & 1;
    }

    Node* cur = *b;
    Node* next = cur->unk08;
    if (*a == next)
    {
        Node* carry = next->unk00;
        uintptr_t bits = cur->link;
        next->unk00 = cur;
        setParent(cur, next);
        Node* p = (Node*)(bits & ~(uintptr_t)1);
        cur->unk08 = carry;
        if (carry != 0)
            setParent(carry, cur);
        if (p == 0)
            *root = next;
        else if (p->unk00 == cur)
            p->unk00 = next;
        else
            p->unk08 = next;
        setParent(next, p);
        Node* oldA = *a;
        Node* oldB = *b;
        *b = oldA;
        *a = oldB;
    }

    Node* last = *b;
    last->link |= 1;
    uintptr_t pv = node->link & ~(uintptr_t)1;
    (&node->link)[0] = pv;
    Node* left = (&node->unk00)[0];
    Node* p = (Node*)(pv & ~(uintptr_t)1);
    Node* pAgain = (Node*)((&node->link)[0] & ~(uintptr_t)1);
    Node* inner = left->unk08;
    left->unk08 = node;
    setParent(node, left);
    node->unk00 = inner;
    if (inner != 0)
        setParent(inner, node);
    if (p == 0)
    {
        *root = left;
        setParent(left, pAgain);
        return true;
    }
    if (p->unk08 == node)
    {
        p->unk08 = left;
        setParent(left, p);
        return true;
    }
    p->unk00 = left;
    setParent(left, p);
    return true;
}
}   // namespace ns_BSTIntrusiveRBTree_ResolveInsertUpwards_BSSystemFileStreamer_2

// @f4 0x141b49480
namespace ns_BSTIntrusiveRBTree_ResolveInsertUpwards_BSSystemFileStreamer_3 {
struct RbNode {
    void* m_f00;            // 0x00
    void* m_f08;            // 0x08
    void* m_f10;            // 0x10
    void* m_f18;            // 0x18
    RbNode* m_left;         // 0x20
    RbNode* m_right;         // 0x28
    void* m_f30;            // 0x30
    union {
        unsigned __int64 m_parentColor;  // 0x38, parent pointer | colour
        RbNode* m_parent;
        unsigned char m_colorByte;
        struct {
            unsigned char m_color : 1;
        };
    };
};

struct RbTree {
    RbNode* m_root;         // 0x00
};

bool BSTIntrusiveRBTree_ResolveInsertUpwards_BSSystemFileStreamer_3(RbTree* self, RbNode** a, RbNode** b, RbNode* node) {
    RbNode* uncle = node->m_left;
    if (uncle != 0 && (unsigned char)(uncle->m_colorByte ^ 1) & 1) {
        (*b)->m_parentColor |= 1;
        uncle->m_parentColor |= 1;
        RbNode* grand = (RbNode*)(node->m_parentColor & ~(unsigned __int64)1);
        *b = grand;
        if (grand == 0)
            return true;
        *a = node;
        node->m_parentColor &= ~(unsigned __int64)1;
        return (*b)->m_color;
    }

    RbNode* n = *b;
    if (*a == n->m_left) {
        RbNode* y = n->m_left;
        RbNode* middle = y->m_right;
        unsigned __int64 parent = n->m_parentColor;
        y->m_right = n;
        n->m_parentColor &= 1;
        n->m_parentColor |= (unsigned __int64)y;
        parent &= ~(unsigned __int64)1;
        n->m_left = middle;
        if (middle != 0) {
            middle->m_parentColor &= 1;
            middle->m_parentColor |= (unsigned __int64)n;
        }
        if (parent == 0)
            self->m_root = y;
        else if (((RbNode*)parent)->m_right == n)
            ((RbNode*)parent)->m_right = y;
        else
            ((RbNode*)parent)->m_left = y;
        y->m_parentColor &= 1;
        y->m_parentColor |= parent;
        RbNode* oldA = *a;
        RbNode* oldB = *b;
        *b = oldA;
        *a = oldB;
    }

    RbNode* top = *b;
    top->m_parentColor |= 1;
    node->m_parentColor &= ~(unsigned __int64)1;
    RbNode* l = node->m_right;
    RbNode* lr = l->m_left;
    unsigned __int64 parent2 = node->m_parentColor;
    l->m_left = node;
    node->m_parentColor &= 1;
    node->m_parentColor |= (unsigned __int64)l;
    parent2 &= ~(unsigned __int64)1;
    node->m_right = lr;
    if (lr != 0) {
        lr->m_parentColor &= 1;
        lr->m_parentColor |= (unsigned __int64)node;
    }
    if (parent2 == 0)
        self->m_root = l;
    else if (((RbNode*)parent2)->m_left == node)
        ((RbNode*)parent2)->m_left = l;
    else
        ((RbNode*)parent2)->m_right = l;
    l->m_parentColor &= 1;
    l->m_parentColor |= (unsigned __int64)(RbNode*)parent2;
    return true;
}
}   // namespace ns_BSTIntrusiveRBTree_ResolveInsertUpwards_BSSystemFileStreamer_3

// @f4 0x141b495c0
namespace ns_BSTIntrusiveRBTree_ResolveInsertUpwards_BSSystemFileStreamer_4 {
struct Node
{
    Node* left;
    Node* right;
    uint64_t unk10;
    union
    {
        uintptr_t parent;
        uint8_t flag;
    };
};

static inline void SetParent(Node* node, Node* parent)
{
    node->parent &= 1;
    node->parent |= (uintptr_t)parent;
}

// src: PC_PDB_2019 0x141b495c0
bool BSTIntrusiveRBTree_ResolveInsertUpwards_BSSystemFileStreamer_4(Node** result, Node** second, Node** root, Node* node)
{
    Node* left = node->left;
    if (left != 0 && ((uint8_t)~left->flag & 1))
    {
        (*root)->parent |= 1;
        left->parent |= 1;
        uintptr_t parentBits = node->parent & ~(uintptr_t)1;
        *root = (Node*)parentBits;
        if (parentBits == 0)
            return true;
        *second = node;
        node->parent &= ~(uintptr_t)1;
        return (*root)->parent & 1;
    }

    Node* currentRoot = *root;
    Node* rootLeft = currentRoot->left;
    if (*second == rootLeft)
    {
        Node* pivot = rootLeft;
        Node* pivotNext = pivot->right;
        uintptr_t oldParent = currentRoot->parent;
        pivot->right = currentRoot;
        SetParent(currentRoot, pivot);
        oldParent &= ~(uintptr_t)1;
        currentRoot->left = pivotNext;
        if (pivotNext != 0)
            SetParent(pivotNext, currentRoot);
        if (oldParent == 0)
            *result = pivot;
        else if (((Node*)oldParent)->right == currentRoot)
            ((Node*)oldParent)->right = pivot;
        else
            ((Node*)oldParent)->left = pivot;
        SetParent(pivot, (Node*)oldParent);

        Node* savedSecond = *second;
        Node* savedRoot = *root;
        *root = savedSecond;
        *second = savedRoot;
    }

    (*root)->parent |= 1;
    uintptr_t pv = node->parent & ~(uintptr_t)1;
    (&node->parent)[0] = pv;
    Node* child = (&node->right)[0];
    uintptr_t parentBits = pv & ~(uintptr_t)1;
    Node* parentAgain = (Node*)((&node->parent)[0] & ~(uintptr_t)1);
    Node* childLeft = child->left;
    child->left = node;
    SetParent(node, child);
    node->right = childLeft;
    if (childLeft != 0)
        SetParent(childLeft, node);

    if (parentBits == 0)
    {
        *result = child;
        SetParent(child, parentAgain);
        return true;
    }
    if (((Node*)parentBits)->left == node)
    {
        ((Node*)parentBits)->left = child;
        SetParent(child, (Node*)parentBits);
        return true;
    }
    ((Node*)parentBits)->right = child;
    SetParent(child, (Node*)parentBits);
    return true;
}
}   // namespace ns_BSTIntrusiveRBTree_ResolveInsertUpwards_BSSystemFileStreamer_4

// @f4 0x141b49700
namespace ns_BSTIntrusiveRBTree_Rotate_BSSystemFileStreamer {
// src: REASONED rotates the selected node and preserves the color bit in every parent link.
void RotateTreeLeftWithParentTagAt38(uintptr_t* root, uintptr_t* node) {
    uintptr_t* pivot = reinterpret_cast<uintptr_t*>(node[5]);
    const uintptr_t oldParentAndColor = node[7];
    const uintptr_t moved = pivot[4];
    pivot[4] = reinterpret_cast<uintptr_t>(node);
    node[7] = (node[7] & 1) | reinterpret_cast<uintptr_t>(pivot);
    const uintptr_t oldParent = oldParentAndColor & ~uintptr_t(1);
    node[5] = moved;
    if (moved) {
        uintptr_t* child = reinterpret_cast<uintptr_t*>(moved);
        child[7] = (child[7] & 1) | reinterpret_cast<uintptr_t>(node);
    }
    uintptr_t* parent = reinterpret_cast<uintptr_t*>(oldParent);
    const uintptr_t replacement = reinterpret_cast<uintptr_t>(pivot);
    const uintptr_t original = reinterpret_cast<uintptr_t>(node);
    if (!parent) {
        *root = replacement;
    } else if (parent[4] == original) {
        parent[4] = replacement;
    } else {
        parent[5] = replacement;
    }
    pivot[7] = (pivot[7] & 1) | oldParent;
}
}   // namespace ns_BSTIntrusiveRBTree_Rotate_BSSystemFileStreamer

// @f4 0x141b49770
namespace ns_BSTIntrusiveRBTree_Rotate_BSSystemFileStreamer_2 {
struct TreeNode
{
    TreeNode* left;
    TreeNode* right;
    void* value;
    uintptr_t parentAndColor;

    TreeNode* Parent() const
    {
        return reinterpret_cast<TreeNode*>(parentAndColor & ~uintptr_t(1));
    }

    void SetParent(TreeNode* parent)
    {
        parentAndColor &= 1;
        parentAndColor |= reinterpret_cast<uintptr_t>(parent);
    }
};

struct Tree
{
    TreeNode* root;
};

void BSTIntrusiveRBTree_Rotate_BSSystemFileStreamer_2(Tree* tree, TreeNode* node)
{
    TreeNode* pivot = node->right;
    TreeNode* parent = node->Parent();
    TreeNode* inner = pivot->left;
    pivot->left = node;
    node->SetParent(pivot);
    node->right = inner;
    if (inner)
        inner->SetParent(node);
    if (!parent)
        tree->root = pivot;
    else if (parent->left == node)
        parent->left = pivot;
    else
        parent->right = pivot;
    pivot->SetParent(parent);
}
}   // namespace ns_BSTIntrusiveRBTree_Rotate_BSSystemFileStreamer_2

// @f4 0x141b497d0
namespace ns_BSTIntrusiveRBTree_Rotate_BSSystemFileStreamer_3 {
// src: REASONED rotates the selected node and preserves the color bit in every parent link.
void RotateTreeRightWithParentTagAt38(uintptr_t* root, uintptr_t* node) {
    uintptr_t* pivot = reinterpret_cast<uintptr_t*>(node[4]);
    const uintptr_t oldParentAndColor = node[7];
    const uintptr_t moved = pivot[5];
    pivot[5] = reinterpret_cast<uintptr_t>(node);
    node[7] = (node[7] & 1) | reinterpret_cast<uintptr_t>(pivot);
    const uintptr_t oldParent = oldParentAndColor & ~uintptr_t(1);
    node[4] = moved;
    if (moved) {
        uintptr_t* child = reinterpret_cast<uintptr_t*>(moved);
        child[7] = (child[7] & 1) | reinterpret_cast<uintptr_t>(node);
    }
    uintptr_t* parent = reinterpret_cast<uintptr_t*>(oldParent);
    const uintptr_t replacement = reinterpret_cast<uintptr_t>(pivot);
    const uintptr_t original = reinterpret_cast<uintptr_t>(node);
    if (!parent) {
        *root = replacement;
    } else if (parent[5] == original) {
        parent[5] = replacement;
    } else {
        parent[4] = replacement;
    }
    pivot[7] = (pivot[7] & 1) | oldParent;
}
}   // namespace ns_BSTIntrusiveRBTree_Rotate_BSSystemFileStreamer_3

// @f4 0x141b49840
namespace ns_BSTIntrusiveRBTree_Rotate_BSSystemFileStreamer_4 {
// src: REASONED rotates the selected node and preserves the color bit in every parent link.
void RotateTreeRightWithParentTagAt18(uintptr_t* root, uintptr_t* node) {
    uintptr_t* pivot = reinterpret_cast<uintptr_t*>(node[0]);
    const uintptr_t oldParentAndColor = node[3];
    const uintptr_t moved = pivot[1];
    pivot[1] = reinterpret_cast<uintptr_t>(node);
    node[3] = (node[3] & 1) | reinterpret_cast<uintptr_t>(pivot);
    const uintptr_t oldParent = oldParentAndColor & ~uintptr_t(1);
    node[0] = moved;
    if (moved) {
        uintptr_t* child = reinterpret_cast<uintptr_t*>(moved);
        child[3] = (child[3] & 1) | reinterpret_cast<uintptr_t>(node);
    }
    uintptr_t* parent = reinterpret_cast<uintptr_t*>(oldParent);
    const uintptr_t replacement = reinterpret_cast<uintptr_t>(pivot);
    const uintptr_t original = reinterpret_cast<uintptr_t>(node);
    if (!parent) {
        *root = replacement;
    } else if (parent[1] == original) {
        parent[1] = replacement;
    } else {
        parent[0] = replacement;
    }
    pivot[3] = (pivot[3] & 1) | oldParent;
}
}   // namespace ns_BSTIntrusiveRBTree_Rotate_BSSystemFileStreamer_4

// @f4 0x141b498a0
namespace ns_BSTScatterTableKernel_SetAtIfNotPresent_BSSystemFileStreamer {
struct KeyObj { void* pData; };
extern "C" void BSFixedString_ctor_BSFixedString(KeyObj* dst, const KeyObj* src);

struct ScatterEntry;
extern "C" void BSTScatterTableKernel_ConstructEntry_BSSystemFileStreamer(ScatterEntry* dst, ScatterEntry* next, const KeyObj* key, const uint32_t* value);

struct ScatterEntry {
    KeyObj key;
    uint32_t value;
    ScatterEntry* next;
    __forceinline ScatterEntry(ScatterEntry* nextEntry, const KeyObj& newKey, const uint32_t& newValue) {
        BSFixedString_ctor_BSFixedString(&key, &newKey);
        value = newValue;
        next = nextEntry;
    }
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSSystemFileStreamer(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* outHash, void* key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;
    int SetAtIfNotPresent(ScatterEntry* entries, uint32_t hash, const KeyObj* key, const uint32_t* value, uint32_t* prevVal);
};

// src: PC_PDB_2019 0x141b498a0
int ScatterTable::SetAtIfNotPresent(ScatterEntry* entries, uint32_t hash, const KeyObj* key, const uint32_t* value, uint32_t* prevVal) {
    int result = 0;
    if (entries) {
        ScatterEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(sentinel, *key, *value);
            --freeCount;
            result = 1;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key.pData == key->pData) {
                    *prevVal = cur->value;
                    result = -1;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSSystemFileStreamer(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&existingHash, entry->key.pData, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry_BSSystemFileStreamer(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry_BSSystemFileStreamer(entry, sentinel, key, value);
                    }
                    result = 1;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAtIfNotPresent_BSSystemFileStreamer

// @f4 0x141b49a10
namespace ns_BSTScatterTableBase_SetAtIfNotPresentImpl_BSFixedString_u_int_u_int {
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* a_hash, uint64_t a_key, uint32_t a_seed);

struct HashMap_141b49a10
{
    uint32_t unk00;     // 00
    uint32_t capacity;  // 04
    uint64_t unk08;     // 08
    void* sentinel;     // 10
    uint64_t unk18;     // 18
    void* entries;      // 20

    int BSTScatterTableKernel_SetAtIfNotPresent_BSSystemFileStreamer(void* a_entries, uint32_t a_hash, void** a_key, void* a_value, void* a_extra);
    void BSTScatterTableBase_Rehash_BSSystemFileStreamer();
    static uint32_t CalculateHash(void* a_key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, (uint64_t)a_key, 0);
        return hash;
    }

    bool BSTScatterTableBase_SetAtIfNotPresentImpl_BSFixedString_u_int_u_int(void** a_key, void* a_value, void* a_extra);
};

bool HashMap_141b49a10::BSTScatterTableBase_SetAtIfNotPresentImpl_BSFixedString_u_int_u_int(void** a_key, void* a_value, void* a_extra)
{
    uint32_t hash = CalculateHash(*a_key);
    int result = BSTScatterTableKernel_SetAtIfNotPresent_BSSystemFileStreamer(entries, hash, a_key, a_value, a_extra);
    while (result == 0) {
        BSTScatterTableBase_Rehash_BSSystemFileStreamer();
        result = BSTScatterTableKernel_SetAtIfNotPresent_BSSystemFileStreamer(entries, hash, a_key, a_value, a_extra);
    }
    return result == 1;
}
}   // namespace ns_BSTScatterTableBase_SetAtIfNotPresentImpl_BSFixedString_u_int_u_int

// @f4 0x141b49b60
namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_unsigned_int_ctor {
extern void* BSFixedString_ctor_BSFixedString(void* dest, const uintptr_t* source);

// src: REASONED retains the source name and initializes the accompanying fields.
uint8_t* InitializeRetainedNameAndMetadataAt8(uint8_t* fields, const uintptr_t* name, const uint32_t* metadata) {
    BSFixedString_ctor_BSFixedString(fields, name);
    *reinterpret_cast<uint32_t*>(fields + 8) = *metadata;
    return fields;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_unsigned_int_ctor

// @f4 0x141b49b90
namespace ns_BSTScatterTableEntry_ctor_BSSystemFileStreamer {
extern void* BSFixedString_ctor_BSFixedString(void* dest, const uintptr_t* source);

// src: REASONED retains the source name and initializes the accompanying fields.
uint8_t* InitializeRetainedNameAndMetadataAt8WithOwner(uint8_t* fields, const void* owner, const uintptr_t* name, const uint32_t* metadata) {
    BSFixedString_ctor_BSFixedString(fields, name);
    *reinterpret_cast<uint32_t*>(fields + 8) = *metadata;
    *reinterpret_cast<const void**>(fields + 16) = owner;
    return fields;
}
}   // namespace ns_BSTScatterTableEntry_ctor_BSSystemFileStreamer

// @f4 0x141b49c10
namespace ns_BSTLocklessQueue_ObjMultiProdCons_ctor_BSSystemFileStreamer {
void BSTLocklessQueue_ObjQueueBase_ctor_BSSystemFileStreamer(void* apThis);

void* BSTLocklessQueue_ObjMultiProdCons_ctor_BSSystemFileStreamer(void* apThis)
{
	BSTLocklessQueue_ObjQueueBase_ctor_BSSystemFileStreamer(apThis);
	return apThis;
}
}   // namespace ns_BSTLocklessQueue_ObjMultiProdCons_ctor_BSSystemFileStreamer

// @f4 0x141b49c30
namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_BSSystemFileStreamer {
class BSEventFlag;
class BSSystemFile;
namespace BSSystemFileStreamer {
struct ControlRequestTreeNode {
    void* pLeft;
    void* pRight;
    void** ppRoot;
    uint64_t uiParentAndBlack;
};
struct ControlRequest {
    ControlRequestTreeNode TRPrio;
    ControlRequestTreeNode TRFile;
    BSEventFlag* pEventFlag;
    uint64_t uiSize;
    uint64_t uiOffset;
    ControlRequest* pLeft;
    ControlRequest* pRight;
    const BSSystemFile* pFile;
    volatile uint32_t* puiSignal;
    uint64_t* puiRead;
    void* pDest;
    uint32_t uiID;
    uint32_t uiPriority;
    uint32_t ArrivalID;
    bool bCache;
    bool bFileTreeNode;
};
}  // namespace BSSystemFileStreamer
namespace BSTLocklessQueue {

template <class T, uint32_t CAPACITY, uint32_t UNKNOWN>
class PtrMultiProdCons {
public:
    PtrMultiProdCons() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
        uiQueueFetched = 0;
        uiQueueAlloced = 0;
    }
    void Add(T* apObj);

    T* QueueA[CAPACITY];
    __declspec(align(128)) volatile uint32_t uiQueueStart;
    __declspec(align(128)) volatile uint32_t uiQueueFetched;
    __declspec(align(128)) volatile uint32_t uiQueueEnd;
    __declspec(align(128)) volatile uint32_t uiQueueAlloced;
};

template <class T, uint32_t CAPACITY>
class PtrSingleProdCons {
public:
    PtrSingleProdCons() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
    }
    void Add(T* apObj);

    T* QueueA[CAPACITY];
    __declspec(align(128)) volatile uint32_t uiQueueStart;
    __declspec(align(128)) volatile uint32_t uiQueueEnd;
};

template <class QueueContainer, class T, uint32_t COUNT, uint32_t UNKNOWN>
class ObjQueueBase {
private:
    ObjQueueBase();

public:
    T ObjectA[COUNT];
    QueueContainer Queued;
    QueueContainer Free;
};

// src: PC_PDB_2019 0x141b49c30
template <>
ObjQueueBase<
    PtrMultiProdCons<BSSystemFileStreamer::ControlRequest, 16384, 0>,
    BSSystemFileStreamer::ControlRequest,
    8192,
    0>::ObjQueueBase() {
    for (uint32_t i = 0; i < 8192; ++i) {
        Free.Add(&ObjectA[i]);
    }
}

}  // namespace BSTLocklessQueue
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_BSSystemFileStreamer

// @f4 0x141b49de0
namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_BSSystemFileStreamer_2 {
class BSSystemFile;
namespace BSSystemFileStreamer {
struct Entry;
struct ControlRequest;
struct PhysicalRequest {
    uint64_t uiOffset;
    const BSSystemFile* pFile;
    Entry* pEntry;
    ControlRequest* pReq;
    uint32_t uiID;
};
}  // namespace BSSystemFileStreamer
namespace BSTLocklessQueue {

template <class T, uint32_t CAPACITY, uint32_t UNKNOWN>
class PtrMultiProdCons {
public:
    PtrMultiProdCons() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
        uiQueueFetched = 0;
        uiQueueAlloced = 0;
    }
    void Add(T* apObj);

    T* QueueA[CAPACITY];
    __declspec(align(128)) volatile uint32_t uiQueueStart;
    __declspec(align(128)) volatile uint32_t uiQueueFetched;
    __declspec(align(128)) volatile uint32_t uiQueueEnd;
    __declspec(align(128)) volatile uint32_t uiQueueAlloced;
};

template <class T, uint32_t CAPACITY>
class PtrSingleProdCons {
public:
    PtrSingleProdCons() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
    }
    void Add(T* apObj);

    T* QueueA[CAPACITY];
    __declspec(align(128)) volatile uint32_t uiQueueStart;
    __declspec(align(128)) volatile uint32_t uiQueueEnd;
};

template <class QueueContainer, class T, uint32_t COUNT, uint32_t UNKNOWN>
class ObjQueueBase {
private:
    ObjQueueBase();

public:
    T ObjectA[COUNT];
    QueueContainer Queued;
    QueueContainer Free;
};

// src: PC_PDB_2019 0x141b49de0
template <>
ObjQueueBase<
    PtrSingleProdCons<BSSystemFileStreamer::PhysicalRequest, 8>,
    BSSystemFileStreamer::PhysicalRequest,
    4,
    0>::ObjQueueBase() {
    for (uint32_t i = 0; i < 4; ++i) {
        Free.Add(&ObjectA[i]);
    }
}

}  // namespace BSTLocklessQueue
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_BSSystemFileStreamer_2

// @f4 0x141b49fc0
namespace ns_BSTLocklessQueue_ObjSingleProdCons_ctor {
void BSTLocklessQueue_ObjQueueBase_ctor_BSSystemFileStreamer_2(void* apThis);

void* BSTLocklessQueue_ObjSingleProdCons_ctor(void* apThis)
{
	BSTLocklessQueue_ObjQueueBase_ctor_BSSystemFileStreamer_2(apThis);
	return apThis;
}
}   // namespace ns_BSTLocklessQueue_ObjSingleProdCons_ctor

// @f4 0x141b49fe0
namespace ns_BSTLocklessQueue_PtrMultiProdCons_ctor_BSSystemFileStreamer {
// A fixed buffer followed by its counters.  src: reasoned name
struct Buffers {
    char data[0x20000];
    uint32_t count20000;
    char unknown20004[0x7c];
    uint32_t count20080;
    char unknown20084[0x7c];
    uint32_t count20100;
    char unknown20104[0x7c];
    uint32_t count20180;

    Buffers* BSTLocklessQueue_PtrMultiProdCons_ctor_BSSystemFileStreamer();
};

// Starts with a cleared buffer and every counter at zero.
Buffers* Buffers::BSTLocklessQueue_PtrMultiProdCons_ctor_BSSystemFileStreamer()
{
    memset(data, 0, sizeof(data));
    count20000 = 0;
    count20100 = 0;
    count20080 = 0;
    count20180 = 0;
    return this;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_ctor_BSSystemFileStreamer

// @f4 0x141b4b560
namespace ns_BSSystemFileStreamer_Streamer_FindBestRequest {
namespace BSSystemFileStreamer {

struct ControlRequest;

namespace ControlRequestTree {
    // src: PC_PDB_2019 (class key)
    struct Node {
        ControlRequest* pChildren[3];
        unsigned __int64 uiColor;
    };

    // The file tree's key: an offset within a file.  src: PC_PDB_2019 (class key; field order from the code)
    struct FileKey {
        unsigned __int64 uiOffset;    // 0x00
        unsigned int uiID;            // 0x08
    };
}

// src: PC_PDB_2019 (layout)
struct ControlRequest {
    ControlRequestTree::Node TRPrio;  // 0x00
    ControlRequestTree::Node TRFile;  // 0x20
    void* pEventFlag;                 // 0x40
    unsigned __int64 uiSize;          // 0x48
    unsigned __int64 uiOffset;        // 0x50
    ControlRequest* pLeft;            // 0x58
    ControlRequest* pRight;           // 0x60
    const void* pFile;                // 0x68
    volatile unsigned int* puiSignal; // 0x70
    unsigned __int64* puiRead;        // 0x78
    void* pDest;                      // 0x80
    unsigned int uiID;                // 0x88
    unsigned int uiPriority;          // 0x8c
    unsigned int ArrivalID;           // 0x90
    bool bCache;                      // 0x94
    bool bFileTreeNode;               // 0x95
};

// BSTIntrusiveRBTree<ControlRequest, ControlRequestTree::FileKey, ControlRequestTree::FileAccess>::Search
ControlRequest* BSTIntrusiveRBTree_Search_BSSystemFileStreamer(ControlRequest* apRoot, const ControlRequestTree::FileKey& arKey);

// src: PC_PDB_2019 (layout of the fields this function uses)
class Streamer {
public:
    ControlRequest* FindBestRequest(unsigned int aLastID, unsigned __int64 aLastFileOffset);

    char acUnknown[0x248];                // 0x000 (fields not needed here)
    ControlRequest* pActiveControl;       // 0x248
    ControlRequest* pPrioTree;            // 0x250
    ControlRequest* pLowestPrio;          // 0x258
    ControlRequest* pFileTree;            // 0x260
};

// The request to serve next: keep reading the same file near the last offset when that request is as urgent as the
// most urgent one, else start that one's file from the beginning.
// src: PC_PDB_2019 0x141b4b560
ControlRequest* Streamer::FindBestRequest(unsigned int aLastID, unsigned __int64 aLastFileOffset)
{
    ControlRequest* pBest = pLowestPrio;
    if (pBest) {
        ControlRequestTree::FileKey key;
        key.uiID = aLastID;
        key.uiOffset = aLastFileOffset;
        ControlRequest* pNext = BSTIntrusiveRBTree_Search_BSSystemFileStreamer(pFileTree, key);
        if (pNext && pNext->uiID == aLastID
            && (pNext->uiPriority == pBest->uiPriority || pNext->uiOffset - aLastFileOffset < 0x10000)) {
            pBest = pNext;
        } else {
            aLastID = pBest->uiID;   // Q14: the parameter is reused for the second search, as the game's register use shows
            key.uiID = aLastID;
            key.uiOffset = 0;
            ControlRequest* pFirst = BSTIntrusiveRBTree_Search_BSSystemFileStreamer(pFileTree, key);
            if (pFirst->uiID == aLastID && pFirst->uiPriority == pBest->uiPriority)
                pBest = pFirst;
        }
    }
    pActiveControl = pBest;
    return pBest;
}

} // namespace BSSystemFileStreamer
}   // namespace ns_BSSystemFileStreamer_Streamer_FindBestRequest

// @f4 0x141b4b640
namespace ns_BSSystemFileStreamer_Streamer_FindSlot {
// Cache entry of the system file streamer. // src: PDB 1.10.155
struct StreamerEntry
{
    void* pLeft;            // 0x00
    void* pRight;           // 0x08
    uint64_t uiPageNo;      // 0x10
    uint64_t uiTotalBytes;  // 0x18
    void** ppTableSlot;     // 0x20
    void* pBuffer;          // 0x28
    void* pWaiting;         // 0x30
    uint64_t uiFileVersion; // 0x38
    void* pReloadRight;     // 0x40
    uint32_t uiID;          // 0x48
    uint32_t uiBusy;        // 0x4C
    uint32_t PinCtrl;       // 0x50
    uint32_t Referenced;    // 0x54
    uint32_t IsHot;         // 0x58
};

// Streamer state used by the cache lookup. // src: PDB 1.10.155
struct StreamerState
{
    char Reserved[0x1F8];
    StreamerEntry** CacheTable;      // 0x1F8
    StreamerEntry* pAlloc;           // 0x200
    StreamerEntry* pAllocEnd;        // 0x208
    StreamerEntry* pTombstone;       // 0x210
    StreamerEntry** ppTombstoneSlot; // 0x218
};

// Finds the cache slot for a file/page pair, reusing a free slot if present. // src: PDB 1.10.155
StreamerEntry** BSSystemFileStreamer_Streamer_FindSlot(StreamerState* streamer, unsigned int auiID, uint64_t auiPageNo)
{
    StreamerEntry** result = nullptr;
    if (auiID == 0xFFFFFFFFu)
        return streamer->ppTombstoneSlot;

    char found = 0;
    uint64_t index = auiPageNo & 0x3FFF;
    uint64_t count = 0x4000;
    do
    {
        if (found)
            return result;

        StreamerEntry* entry = streamer->CacheTable[index];
        if (entry == nullptr)
        {
            if (result == nullptr)
                result = &streamer->CacheTable[index];
            found = true;
        }
        else if (entry == streamer->pTombstone)
        {
            if (result == nullptr)
                result = &streamer->CacheTable[index];
        }
        else if (entry->uiID == auiID && entry->uiPageNo == auiPageNo)
        {
            result = &streamer->CacheTable[index];
            found = true;
        }
        index = (5 * index + 1) & 0x3FFF;
    } while (--count);

    return result;
}
}   // namespace ns_BSSystemFileStreamer_Streamer_FindSlot

// @f4 0x141b4b710
namespace ns_BSSystemFileStreamer_Streamer_GetEntry {
extern "C" __declspec(dllimport) void *__stdcall
VirtualAlloc(void *, size_t, unsigned long, unsigned long);
extern BSFixedString AllocNameC_BSSystemFileStreamer;
extern void BSReadWriteLock_LockForRead(BSReadWriteLock *);
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock *);
template <class T> class BSTAtomicValue {
public:
  T Value;
  long *interlocked() { return reinterpret_cast<long *>(&Value); }
};
namespace BSSystemFileStreamer {
struct ControlRequest;
struct Entry {
  Entry *pLeft, *pRight;
  unsigned __int64 uiPageNo;
  unsigned __int64 uiTotalBytes;
  Entry **ppTableSlot;
  void *pBuffer;
  ControlRequest *pWaiting;
  unsigned __int64 uiFileVersion;
  Entry *pReloadRight;
  unsigned uiID;
  volatile unsigned uiBusy;
  BSTAtomicValue<unsigned> PinCtrl;
  BSTAtomicValue<unsigned> Referenced;
  unsigned IsHot;
  void unlock() {
    long observed = PinCtrl.Value, old;
    do {
      old = observed;
      observed = _InterlockedCompareExchange(PinCtrl.interlocked(),
                                             old + 0x80000000U, old);
    } while (observed != old);
  }
  Entry *acquire(Entry *const &pTombstone) {
    Entry *result = 0;
    if (_InterlockedCompareExchange(PinCtrl.interlocked(), 0x80000000U, 0) ==
        0) {
      if (!uiTotalBytes ||
          _InterlockedIncrement(Referenced.interlocked()) == 1) {
        *ppTableSlot = pTombstone;
        result = this;
      } else
        unlock();
    }
    return result;
  }
};
struct Streamer {
  static const size_t pageSize = 64 * 1024;
  void *vtable;
  char RegisteredPaths[0x30];
  BSTArray<unsigned __int64, BSTArrayHeapAllocator> FileVersionA;
  BSReadWriteLock FileVersionProtect;
  char Control[0x60], PhysicalRead[0x60];
  char threadState[0x1f0 - 0x118];
  Entry *Entries;
  Entry **CacheTable;
  Entry *pAlloc, *pAllocEnd, *pTombstone;
  Entry **ppTombstoneSlot;
  Entry *pOldestEntry, *pOldestHot;
  void *pPageMemAddr;
  char *pPageMemAlloc;
  char *pPageMemEnd;
  ControlRequest *pActiveControl, *pPrioTree, *pLowestPrio, *pFileTree;
  unsigned uiCurrentID, ThreadEventTls;
  unsigned HotEntryCount;

private:
  void MakeHot(Entry *);

public:
  static void append(Entry *&head, Entry *p) {
    if (head) {
      p->pRight = head;
      p->pLeft = head->pLeft;
      head->pLeft->pRight = p;
      head->pLeft = p;
    } else {
      p->pRight = p;
      p->pLeft = p;
      head = p;
    }
  }
  static void unlink(Entry *&head, Entry *p) {
    Entry *pRight = p->pRight;
    if (pRight == p)
      head = 0;
    else {
      if (p == head)
        head = pRight;
      pRight->pLeft = p->pLeft;
      p->pLeft->pRight = pRight;
    }
  }

private:
  Entry *GetEntry(unsigned, unsigned __int64, Entry **);
};
// src: PC_PDB_2019 0x141b4b710
Entry *Streamer::GetEntry(unsigned aID, unsigned __int64 aPageNo,
                          Entry **appTableSlot) {
  Entry *page = 0;
  if (aID != ~0U) {
    if (pAlloc < pAllocEnd) {
      AllocNameC_BSSystemFileStreamer.QString();
      if (VirtualAlloc(pPageMemAlloc, pageSize, 0x1000, 4)) {
        page = pAlloc++;
        void **buffer = &page->pBuffer;
        *buffer = pPageMemAlloc;
        page->PinCtrl.Value = 0x80000000U;
        page->pLeft = page->pRight = 0;
        pPageMemAlloc += pageSize;
      }
    }
    if (!page) {
      Entry *scan = pOldestEntry;
      do {
        if (HotEntryCount > 2048) {
          Entry *old = pOldestHot;
          unlink(pOldestHot, old);
          page = old->acquire(pTombstone);
          --HotEntryCount;
          old->IsHot = 0;
          if (page)
            break;
          _InterlockedExchange(old->Referenced.interlocked(), 0);
          if (scan) {
            old->pRight = scan;
            old->pLeft = scan->pLeft;
            scan->pLeft->pRight = old;
            scan->pLeft = old;
          } else {
            old->IsHot = 0;
            if (!old->uiTotalBytes)
              MakeHot(old);
            else
              append(pOldestEntry, old);
          }
        }
        if (scan) {
          page = scan->acquire(pTombstone);
          if (page) {
            unlink(pOldestEntry, page);
            pOldestEntry = page->pRight;
            break;
          }
          _InterlockedExchange(scan->Referenced.interlocked(), 0);
          scan = scan->pRight;
        }
      } while (scan != pOldestEntry);
      if (page) {
        page->pRight = 0;
        page->pLeft = 0;
      }
    }
    if (page) {
      page->uiPageNo = aPageNo;
      page->ppTableSlot = appTableSlot;
      page->uiID = aID;
      page->pWaiting = 0;
      page->uiTotalBytes = 0;
      page->uiBusy = 1;
      BSReadWriteLock *lock = &FileVersionProtect;
      BSReadWriteLock_LockForRead(lock);
      unsigned __int64 version =
          static_cast<unsigned __int64 *>(FileVersionA.data)[aID];
      if (lock)
        BSReadWriteLock_UnlockRead(lock);
      page->uiFileVersion = version;
      page->Referenced.Value = page->IsHot = 0;
      _mm_mfence();
      *appTableSlot = page;
      page->unlock();
    }
  }
  return page;
}
} // namespace BSSystemFileStreamer
}   // namespace ns_BSSystemFileStreamer_Streamer_GetEntry

// @f4 0x141b4ba50
namespace ns_BSSystemFileStreamer_Streamer_GetFileVersion {
void BSReadWriteLock_LockForRead(void* lock);
void BSReadWriteLock_UnlockRead(void* lock);

struct ScopedReadLock
{
    ScopedReadLock(void* lock) : held(lock)
    {
        BSReadWriteLock_LockForRead(lock);
    }

    ~ScopedReadLock()
    {
        if (held != 0)
            BSReadWriteLock_UnlockRead(held);
    }

    void* held;
};

struct LookupTable
{
    char pad00[0x38];
    void** entries;
};

struct Owner
{
    char pad00[0x38];
    void** entries;
    char pad40[0x10];
    void* lock;
};

void* BSSystemFileStreamer_Streamer_GetFileVersion(Owner* self, uint32_t index)
{
    ScopedReadLock guard(&self->lock);

    return self->entries[index];
}
}   // namespace ns_BSSystemFileStreamer_Streamer_GetFileVersion

// @f4 0x141b4baa0
namespace ns_BSTScatterTableKernel_GetNewEntry_BSSystemFileStreamer {
// BSTScatterTableEntry<BSFixedString, uint>: one slot of the hash table.
struct BSFixedStringUintEntry {
    void* key;
    uint32_t value;
    BSFixedStringUintEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values uint: the counts of a hash table.
struct BSFixedStringUintEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringUintEntry* GetNewEntry(BSFixedStringUintEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringUintEntry* BSFixedStringUintEntryKernel::GetNewEntry(BSFixedStringUintEntry* entries)
{
    BSFixedStringUintEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSSystemFileStreamer

// @f4 0x141b4bb10
namespace ns_BSTIntrusiveRBTree_GetSuccessor_BSSystemFileStreamer_ControlRequest {
// src: REASONED finds the neighboring node in tree order, ignoring the tagged parent color.
const uintptr_t* FindNextTreeNodeWithParentTagAt18(const uintptr_t* node) {
    const uintptr_t* result = nullptr;
    if (node) {
        const uintptr_t* branch = reinterpret_cast<const uintptr_t*>(node[1]);
        if (branch) {
            const uintptr_t* child = reinterpret_cast<const uintptr_t*>(branch[0]);
            if (child) {
                do {
                    node = child;
                    child = reinterpret_cast<const uintptr_t*>(child[0]);
                } while (child);
                return node;
            }
            return branch;
        }
        const uintptr_t* parent = reinterpret_cast<const uintptr_t*>(node[3] & ~uintptr_t(1));
        while (parent && !result) {
            if (parent[0] == reinterpret_cast<uintptr_t>(node)) {
                result = parent;
            } else {
                node = parent;
                parent = reinterpret_cast<const uintptr_t*>(parent[3] & ~uintptr_t(1));
            }
        }
    }
    return result;
}
}   // namespace ns_BSTIntrusiveRBTree_GetSuccessor_BSSystemFileStreamer_ControlRequest

// @f4 0x141b4bb80
namespace ns_BSSystemFileStreamer_Streamer_GetThreadEventFlag {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// src: reasoned layout: a TLS slot index at +0x26c
struct Context {
    char unk000[0x26c];
    unsigned long tlsIndex;  // 26c
};

// src: Windows import (TlsGetValue); this thread value for the context TLS slot. Name unknown.
void* BSSystemFileStreamer_Streamer_GetThreadEventFlag(const Context* context)
{
    return TlsGetValue(context->tlsIndex);
}
}   // namespace ns_BSSystemFileStreamer_Streamer_GetThreadEventFlag

// @f4 0x141b4bb90
namespace ns_BSTScatterTableKernel_HashToEntry_BSSystemFileStreamer {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BSSystemFileStreamer(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);

    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return rdx + (offset * 8);
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_BSSystemFileStreamer

// @f4 0x141b4bbb0
namespace ns_BSTAtomicValue_unsigned_int64_Increment {
// src: reasoned; atomically increments the 64-bit counter and returns the new value. Name unknown.
long long BSTAtomicValue_unsigned_int64_Increment(volatile long long* counter)
{
    return _InterlockedIncrement64(counter);
}
}   // namespace ns_BSTAtomicValue_unsigned_int64_Increment

// @f4 0x141b4bbc0
namespace ns_BSTScatterTableKernel_InitializeTable_BSSystemFileStreamer {
struct ArrayObject
{
    int32_t unk0;
    int32_t count;
};

void BSTScatterTableKernel_InitializeTable_BSSystemFileStreamer(ArrayObject* obj, void** data)
{
    if (!data)
        return;
    if (obj->count == 0)
        return;

    void** p = (void**)((uint8_t*)data + 0x10);
    int count = obj->count;
    while (count--)
    {
        *p = nullptr;
        p = (void**)((uint8_t*)p + 0x18);
    }
}
}   // namespace ns_BSTScatterTableKernel_InitializeTable_BSSystemFileStreamer

// @f4 0x141b4bbe0
namespace ns_BSTIntrusiveRBTree_Insert_BSSystemFileStreamer {

// src: PC_PDB_2019 0x141b4bbe0
struct BSEventFlag;
struct BSSystemFile;

namespace BSSystemFileStreamer
{
    struct ControlRequest;
    namespace ControlRequestTree
    {
        struct FileKey
        {
            uint64_t uiOffset;
            unsigned int uiID;
        };
        struct FileAccess;
        // src: reasoned from the two child links, root reference, and tagged parent.
        struct Node
        {
            ControlRequest* pLeft;
            ControlRequest* pRight;
            ControlRequest** ppTreeRoot;
            uintptr_t parentAndColor;
        };
    }

    struct ControlRequest
    {
        ControlRequestTree::Node TRPrio;
        ControlRequestTree::Node TRFile;
        BSEventFlag* pEventFlag;
        uint64_t uiSize;
        uint64_t uiOffset;
        ControlRequest* pLeft;
        ControlRequest* pRight;
        const BSSystemFile* pFile;
        volatile unsigned int* puiSignal;
        uint64_t* puiRead;
        void* pDest;
        unsigned int uiID;
        unsigned int uiPriority;
        unsigned int ArrivalID;
        bool bCache;
        bool bFileTreeNode;
    };
}

template<class T, class Key, class Access>
class BSTIntrusiveRBTree
{
public:
    static void Insert(T*& arpTreeRoot, T* apInsertNode, T*& arpCurrent);

private:
    struct LeftRight;
    struct RightLeft;

    template<class Direction>
    static bool ResolveInsertUpwards(T*&, T*&, T*&, T*);
};

using BSSystemFileStreamer::ControlRequest;
namespace ControlRequestTree = BSSystemFileStreamer::ControlRequestTree;

// A duplicate sets arpCurrent. Otherwise retain the parent for linking and rebalancing.
static __forceinline bool FindParent(ControlRequest*& parent, ControlRequest*& rebalanceParent,
    ControlRequest*& arpCurrent, ControlRequest* pnode, ControlRequest* apInsertNode, unsigned int uiID)
{
    unsigned __int64 uiOffset = apInsertNode->uiOffset;
    bool found = false;
    while (true)
    {
        parent = pnode;
        unsigned int uiNodeID = pnode->uiID;
        unsigned __int64 uiNodeOffset = pnode->uiOffset;

        rebalanceParent = parent;

        bool isLess = ((uiID == uiNodeID) & (uiOffset < uiNodeOffset)) | (uiID < uiNodeID); // Q14: Keep both key comparisons eager.

        if (isLess)
        {
            pnode = pnode->TRFile.pLeft;
        }
        else
        {
            bool isGreater = ((uiID == uiNodeID) & (uiOffset > uiNodeOffset)) | (uiID > uiNodeID); // Q14: Keep both key comparisons eager.

            if (isGreater)
            {
                pnode = pnode->TRFile.pRight;
            }
            else
            {
                arpCurrent = pnode;
                found = true;
            }
        }

        if (!pnode)
            break;
        if (found)
            return true;
    }
    return found;
}

// src: PC_PDB_2019 0x141b4bbe0
template<>
void BSTIntrusiveRBTree<ControlRequest, ControlRequestTree::FileKey, ControlRequestTree::FileAccess>::Insert(
    ControlRequest*& arpTreeRoot, ControlRequest* apInsertNode, ControlRequest*& arpCurrent)
{
    ControlRequest* pnode = arpTreeRoot;
    ControlRequest* rebalanceParent;

    if (!arpTreeRoot)
    {
        apInsertNode->TRFile.pLeft = nullptr;
        apInsertNode->TRFile.pRight = nullptr;
        // Q14: Bind the tagged parent and root link before writing them.
        uintptr_t* taggedParent = &apInsertNode->TRFile.parentAndColor;
        ControlRequest*** treeLink = &apInsertNode->TRFile.ppTreeRoot;
        *taggedParent = 1;
        *treeLink = &arpTreeRoot;
        arpTreeRoot = apInsertNode;
        arpCurrent = apInsertNode;
        return;
    }

    unsigned int uiID = apInsertNode->uiID;
    unsigned __int64 uiOffset = apInsertNode->uiOffset;
    ControlRequest* parent;
    bool found = FindParent(parent, rebalanceParent, arpCurrent, pnode, apInsertNode, uiID);
    if (found)
        return;

    ControlRequest* pcurrent = apInsertNode;
    apInsertNode->TRFile.pLeft = nullptr;
    apInsertNode->TRFile.pRight = nullptr;
    apInsertNode->TRFile.parentAndColor = reinterpret_cast<uintptr_t>(parent) & ~uintptr_t(1);
    // Q14: Use the same root link as in the empty-tree case.
    ControlRequest*** treeLink = &apInsertNode->TRFile.ppTreeRoot;
    *treeLink = &arpTreeRoot;

    // File keys sort by ID, then offset.
    const ControlRequestTree::FileKey parentKey = {parent->uiOffset, parent->uiID}; // Q14: Preserve the final comparison order.
    bool isBefore = ((uiID == parentKey.uiID) & (uiOffset < parentKey.uiOffset)) | (uiID < parentKey.uiID); // Q14: Keep both key comparisons eager.

    if (isBefore)
    {
        parent->TRFile.pLeft = apInsertNode;
    }
    else
    {
        parent->TRFile.pRight = apInsertNode;
    }

    // The low bit of the parent word is set on black nodes.
    if (~parent->TRFile.parentAndColor & 1) // Q14: Complement the color word before testing its low bit.
    {
        while (true)
        {
            ControlRequest* grandparent = reinterpret_cast<ControlRequest*>(parent->TRFile.parentAndColor & ~uintptr_t(1));
            bool resolved = parent == grandparent->TRFile.pLeft
                ? ResolveInsertUpwards<LeftRight>(arpTreeRoot, pcurrent, rebalanceParent, grandparent)
                : ResolveInsertUpwards<RightLeft>(arpTreeRoot, pcurrent, rebalanceParent, grandparent);
            if (resolved)
            {
                break;
            }
            parent = rebalanceParent;
        }
    }

    arpCurrent = apInsertNode;
}
}   // namespace ns_BSTIntrusiveRBTree_Insert_BSSystemFileStreamer

// @f4 0x141b4bd50
namespace ns_BSTIntrusiveRBTree_Insert_BSSystemFileStreamer_2 {
namespace BSSystemFileStreamer
{
    struct ControlRequest;
}

struct RequestNode
{
    BSSystemFileStreamer::ControlRequest* pLeft;
    BSSystemFileStreamer::ControlRequest* pRight;
    BSSystemFileStreamer::ControlRequest** volatile ppRoot;
    unsigned __int64 ParentAndBlack;
};

namespace BSSystemFileStreamer
{
    struct ControlRequest
    {
        RequestNode TRPrio;
        RequestNode TRFile;
        void* pEventFlag;
        unsigned __int64 uiSize;
        unsigned __int64 uiOffset;
        ControlRequest* pLeft;
        ControlRequest* pRight;
        void* pFile;
        volatile unsigned int* puiSignal;
        unsigned __int64* puiRead;
        void* pDest;
        unsigned int uiID;
        unsigned int uiPriority;
        unsigned int ArrivalID;
        bool bCache;
        bool bFileTreeNode;
    };
}

extern "C"
{
    bool BSTIntrusiveRBTree_ResolveInsertUpwards_BSSystemFileStreamer_2(BSSystemFileStreamer::ControlRequest*& arpTreeRoot,
                       BSSystemFileStreamer::ControlRequest*& pcurrent,
                       BSSystemFileStreamer::ControlRequest*& pparent,
                       BSSystemFileStreamer::ControlRequest* apNode);
    bool BSTIntrusiveRBTree_ResolveInsertUpwards_BSSystemFileStreamer_4(BSSystemFileStreamer::ControlRequest*& arpTreeRoot,
                       BSSystemFileStreamer::ControlRequest*& pcurrent,
                       BSSystemFileStreamer::ControlRequest*& pparent,
                       BSSystemFileStreamer::ControlRequest* apNode);
}

// src: PC_PDB_2019 0x141b4bd50
void BSTIntrusiveRBTree_Insert_BSSystemFileStreamer_2(BSSystemFileStreamer::ControlRequest*& arpTreeRoot,
                   BSSystemFileStreamer::ControlRequest* apInsertNode,
                   BSSystemFileStreamer::ControlRequest*& arpCurrent)
{
    BSSystemFileStreamer::ControlRequest* pRight = arpTreeRoot;
    if (arpTreeRoot == nullptr)
    {
        apInsertNode->TRPrio.pLeft = nullptr;
        apInsertNode->TRPrio.pRight = nullptr;
        std::atomic_signal_fence(std::memory_order_seq_cst);
        apInsertNode->TRPrio.ParentAndBlack = 1;
        apInsertNode->TRPrio.ppRoot = &arpTreeRoot;
        arpTreeRoot = apInsertNode;
        arpCurrent = apInsertNode;
        return;
    }

    unsigned __int64 insertKey = ((unsigned __int64)apInsertNode->uiPriority << 32) | apInsertNode->ArrivalID;
    bool found = false;
    BSSystemFileStreamer::ControlRequest* pparent;
    BSSystemFileStreamer::ControlRequest* parent;
    while (true)
    {
        unsigned __int64 nodeKey = ((unsigned __int64)pRight->uiPriority << 32) | pRight->ArrivalID;
        pparent = pRight;
        if (insertKey < nodeKey)
            pRight = pRight->TRPrio.pLeft;
        else if (insertKey > nodeKey)
            pRight = pRight->TRPrio.pRight;
        else
        {
            arpCurrent = pRight;
            found = true;
        }
        if (pRight == nullptr)
            break;
        if (found)
            return;
    }

    parent = pparent;
    if (!found)
    {
        BSSystemFileStreamer::ControlRequest* pcurrent = apInsertNode;
        apInsertNode->TRPrio.pLeft = nullptr;
        apInsertNode->TRPrio.pRight = nullptr;
        apInsertNode->TRPrio.ParentAndBlack = (unsigned __int64)parent & 0xFFFFFFFFFFFFFFFEuLL;
        apInsertNode->TRPrio.ppRoot = &arpTreeRoot;
        unsigned __int64 parentKey = ((unsigned __int64)parent->uiPriority << 32) | parent->ArrivalID;
        if (insertKey < parentKey)
            parent->TRPrio.pLeft = apInsertNode;
        else
            parent->TRPrio.pRight = apInsertNode;

        bool isBlack = !(parent->TRPrio.ParentAndBlack & 1);
        if (isBlack)
        {
            while (true)
            {
                BSSystemFileStreamer::ControlRequest* grandparent =
                    (BSSystemFileStreamer::ControlRequest*)(parent->TRPrio.ParentAndBlack & 0xFFFFFFFFFFFFFFFEuLL);
                bool rebalanced = (parent == grandparent->TRPrio.pLeft)
                    ? BSTIntrusiveRBTree_ResolveInsertUpwards_BSSystemFileStreamer_2(arpTreeRoot, pcurrent, pparent, grandparent)
                    : BSTIntrusiveRBTree_ResolveInsertUpwards_BSSystemFileStreamer_4(arpTreeRoot, pcurrent, pparent, grandparent);
                if (rebalanced)
                    break;
                parent = pparent;
            }
        }
        arpCurrent = apInsertNode;
    }
}
}   // namespace ns_BSTIntrusiveRBTree_Insert_BSSystemFileStreamer_2

// @f4 0x141b4bf60
namespace ns_BSSystemFileStreamer_Streamer_MakeHot {
// BSSystemFileStreamer::Entry layout.
struct StreamEntry
{
	StreamEntry* pLeft;
	StreamEntry* pRight;
	char gap10[8];
	uint64_t uiTotalBytes;
	char gap20[0x38];
	int IsHot;
};

// BSSystemFileStreamer::Streamer layout.
struct FileStreamer
{
	char gap0[0x228];
	StreamEntry* pOldestHot;
	char gap230[0x40];
	int HotEntryCount;
};

// src: PDB 1.10.155 BSSystemFileStreamer::Streamer::MakeHot
void BSSystemFileStreamer_Streamer_MakeHot(FileStreamer* self, StreamEntry* apEntry)
{
	StreamEntry* pOldestHot = self->pOldestHot;
	++self->HotEntryCount;
	if (pOldestHot != nullptr)
	{
		apEntry->pRight = pOldestHot;
		apEntry->pLeft = self->pOldestHot->pLeft;
		self->pOldestHot->pLeft->pRight = apEntry;
		self->pOldestHot->pLeft = apEntry;
		if (apEntry->uiTotalBytes == 0)
			self->pOldestHot = apEntry;
		apEntry->IsHot = 1;
	}
	else
	{
		apEntry->pRight = apEntry;
		apEntry->pLeft = apEntry;
		self->pOldestHot = apEntry;
		apEntry->IsHot = 1;
	}
}
}   // namespace ns_BSSystemFileStreamer_Streamer_MakeHot

// @f4 0x141b4bfd0
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Next_BSSystemFileStreamer {
// Lock-free bounded ring queue: claim a slot at the head index with a CAS,
// detach the entry, then advance the reclaim index while released slots are empty.
// src: reasoned name
struct RingQueue {
    void* slots[16384];
    volatile long head;
    char pad1[124];
    volatile long reclaim;
    char pad2[124];
    volatile long tail;
};

void* RingQueuePop(RingQueue* q)
{
    long head = q->head;
    long tail = q->tail;
    for (;;) {
        if (head == tail)
            return nullptr;
        if (_InterlockedCompareExchange(&q->head, head + 1, head) == head)
            break;
        head = q->head;
        tail = q->tail;
    }

    void** slot = q->slots + ((unsigned long)head & 0x3fff);
    void* item = *slot;
    *slot = nullptr;

    long n = q->reclaim;
    for (;;) {
        if (q->slots[q->reclaim & 0x3fff] != nullptr)
            break;
        if (q->reclaim == q->head)
            break;
        if (_InterlockedCompareExchange(&q->reclaim, n + 1, n) != n)
            break;
        n = q->reclaim;
    }
    return item;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Next_BSSystemFileStreamer

// @f4 0x142bfdd60
namespace ns_atexit_BSSystemFileStreamer_AllocNameC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AllocNameC_BSSystemFileStreamer;
void BSFixedString_dtor(void *object);

void atexit_BSSystemFileStreamer_AllocNameC() { BSFixedString_dtor(&AllocNameC_BSSystemFileStreamer); }
}   // namespace ns_atexit_BSSystemFileStreamer_AllocNameC

// @f4 0x142bfdd70
namespace ns_atexit_BSTSingletonImplicit_instance_BSSystemFileStreamer {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSTSingletonImplicit_BSSystemFileStreamer_Streamer_QInstance_instance;
void BSSystemFileStreamer_Streamer_dtor(void *object);

void atexit_BSTSingletonImplicit_instance_BSSystemFileStreamer() { BSSystemFileStreamer_Streamer_dtor(&BSTSingletonImplicit_BSSystemFileStreamer_Streamer_QInstance_instance); }
}   // namespace ns_atexit_BSTSingletonImplicit_instance_BSSystemFileStreamer
