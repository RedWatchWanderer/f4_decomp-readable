// Functions of gamebryo/corelibs/nisystem/NiMemoryDefines in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdexcept>
#include <stdlib.h>
#include <string.h>
#include <string>
#include "BSSimpleList.h"
#include <emmintrin.h>
#include <stdint.h>

// @f4 0x141b3a690
namespace ns_std_Tree_erase_2 {
struct TreeNode
{
    TreeNode* left;
    TreeNode* parent;
    TreeNode* right;
    char color;
    char isNil;
};

struct TreeIterator
{
    TreeNode* node;

    TreeIterator() : node(0) {}
    TreeIterator(TreeNode* value) : node(value) {}

    bool operator==(const TreeIterator& other) const
    {
        return node == other.node;
    }

    bool operator!=(const TreeIterator& other) const
    {
        return node != other.node;
    }

    TreeIterator& operator++()
    {
        if (node->isNil)
            return *this;
        if (!node->right->isNil)
        {
            node = leftmost(node->right);
        }
        else
        {
            TreeNode* parent;
            while (!(parent = node->parent)->isNil && node == parent->right)
                node = parent;
            node = parent;
        }
        return *this;
    }

    static TreeNode* leftmost(TreeNode* start)
    {
        while (!start->left->isNil)
            start = start->left;
        return start;
    }
    TreeIterator operator++(int)
    {
        TreeIterator previous = *this;
        ++*this;
        return previous;
    }
};

struct Tree
{
    TreeNode* head;
    size_t count;

    void _Erase(TreeNode* node);
    TreeIterator std_Tree_erase_3(TreeIterator position);
    TreeIterator erase(TreeIterator first, TreeIterator last);
};

// Erases the range [first, last) of a tree and returns the iterator after it.
TreeIterator Tree::erase(TreeIterator first, TreeIterator last)
{
    if (first.node == head->left && last.node == head)
    {
        _Erase(head->parent);
        head->parent = head;
        head->left = head;
        head->right = head;
        count = 0;
        return TreeIterator(head->left);
    }
    while (first != last)
        std_Tree_erase_3(first++);
    return first;
}
}   // namespace ns_std_Tree_erase_2

// @f4 0x141b3a790
namespace ns_std_Tree_erase_3 {
// Reference: FNV idvspline_ob1_variant.cpp; target red-black layout and wide-string payload cleanup.
extern void (*std_Alloc_destroy_Fn_data)(void*);
inline void FreeTreeMemory(void* p){if(std_Alloc_destroy_Fn_data)std_Alloc_destroy_Fn_data(p);else free(p);}
struct String {union {wchar_t buffer[8];wchar_t* pointer;};size_t size,capacity;};
struct EraseNode {EraseNode *_Left,*_Parent,*_Right;char _Color,_Isnil;unsigned short field1a;unsigned int field1c;String text;};
template<class T> inline void SwapValue(T& a,T& b){T t=a;a=b;b=t;}
struct EraseTree {typedef EraseNode* _Nodeptr;EraseNode* _Myhead;size_t _Mysize;
    enum
    {
        _Red,
        _Black
    };
    static char& _Color(_Nodeptr _Pnode)
    {
        return _Pnode->_Color;
    }
    static char& _Isnil(_Nodeptr _Pnode)
    {
        return _Pnode->_Isnil;
    }
    static _Nodeptr& _Left(_Nodeptr _Pnode)
    {
        return _Pnode->_Left;
    }
    static _Nodeptr& _Right(_Nodeptr _Pnode)
    {
        return _Pnode->_Right;
    }
    static _Nodeptr& _Parent(_Nodeptr _Pnode)
    {
        return _Pnode->_Parent;
    }
    static _Nodeptr _Min(_Nodeptr _Pnode)
    {
        while (!_Isnil(_Left(_Pnode)))
            _Pnode = _Left(_Pnode);
        return _Pnode;
    }
    static _Nodeptr _Max(_Nodeptr _Pnode)
    {
        while (!_Isnil(_Right(_Pnode)))
            _Pnode = _Right(_Pnode);
        return _Pnode;
    }
    _Nodeptr& _Root() const
    {
        return _Parent(_Myhead);
    }
    _Nodeptr& _Lmost() const
    {
        return _Left(_Myhead);
    }
    _Nodeptr& _Rmost() const
    {
        return _Right(_Myhead);
    }
struct const_iterator {_Nodeptr _Ptr;_Nodeptr _Mynode()const{return _Ptr;} void Increment(){if(!_Isnil(_Right(_Ptr)))_Ptr=_Min(_Right(_Ptr));else{EraseNode* p;while(!_Isnil(p=_Parent(_Ptr))&&_Ptr==_Right(p))_Ptr=p;_Ptr=p;}}};
struct iterator {_Nodeptr _Ptr;iterator(_Nodeptr p):_Ptr(p){}};
iterator _Make_iter(const_iterator where)const {return iterator(where._Ptr);}
void std_Tree_Lrotate(_Nodeptr);void std_Tree_Rrotate(_Nodeptr);
iterator std_Tree_erase_3(const_iterator);
};
EraseTree::iterator EraseTree::std_Tree_erase_3(const_iterator _Where)
{  // erase element at _Where

    if (_Isnil(_Where._Mynode()))

        std::_Xout_of_range("invalid map/set<T> iterator");

    _Nodeptr _Erasednode = _Where._Mynode();  // node to erase

    _Where.Increment();                       // save successor iterator for return

    _Nodeptr _Fixnode;        // the node to recolor as needed

    _Nodeptr _Fixnodeparent;  // parent of _Fixnode (which may be nil)

    _Nodeptr _Pnode = _Erasednode;

    if (_Isnil(_Left(_Pnode)))

        _Fixnode = _Right(_Pnode);  // must stitch up right subtree

    else if (_Isnil(_Right(_Pnode)))

        _Fixnode = _Left(_Pnode);  // must stitch up left subtree

    else

    {                               // two subtrees, must lift successor node to replace erased

        _Pnode = _Where._Mynode();  // _Pnode is successor node

        _Fixnode = _Right(_Pnode);  // _Fixnode is its only subtree

    }

    if (_Pnode == _Erasednode)

    {  // at most one subtree, relink it

        _Fixnodeparent = _Parent(_Erasednode);

        if (!_Isnil(_Fixnode))

            _Parent(_Fixnode) = _Fixnodeparent;  // link up

        if (_Root() == _Erasednode)

            _Root() = _Fixnode;  // link down from root

        else if (_Left(_Fixnodeparent) == _Erasednode)

            _Left(_Fixnodeparent) = _Fixnode;  // link down to left

        else

            _Right(_Fixnodeparent) = _Fixnode;  // link down to right

        if (_Lmost() == _Erasednode)

            _Lmost() = _Isnil(_Fixnode) ? _Fixnodeparent   // smallest is parent of erased node

                                        : _Min(_Fixnode);  // smallest in relinked subtree

        if (_Rmost() == _Erasednode)

            _Rmost() = _Isnil(_Fixnode) ? _Fixnodeparent   // largest is parent of erased node

                                        : _Max(_Fixnode);  // largest in relinked subtree

    }

    else

    {                                          // erased has two subtrees, _Pnode is successor to erased

        _Parent(_Left(_Erasednode)) = _Pnode;  // link left up

        _Left(_Pnode) = _Left(_Erasednode);    // link successor down

        if (_Pnode == _Right(_Erasednode))

            _Fixnodeparent = _Pnode;  // successor is next to erased

        else

        {                                      // successor further down, link in place of erased

            _Fixnodeparent = _Parent(_Pnode);  // parent is successor's

            if (!_Isnil(_Fixnode))

                _Parent(_Fixnode) = _Fixnodeparent;  // link fix up

            _Left(_Fixnodeparent) = _Fixnode;        // link fix down

            _Right(_Pnode) = _Right(_Erasednode);    // link successor down

            _Parent(_Right(_Erasednode)) = _Pnode;   // link right up

        }

        if (_Root() == _Erasednode)

            _Root() = _Pnode;  // link down from root

        else if (_Left(_Parent(_Erasednode)) == _Erasednode)

            _Left(_Parent(_Erasednode)) = _Pnode;  // link down to left

        else

            _Right(_Parent(_Erasednode)) = _Pnode;  // link down to right

        _Parent(_Pnode) = _Parent(_Erasednode);          // link successor up

        SwapValue(_Color(_Pnode), _Color(_Erasednode));  // recolor it

    }

    if (_Color(_Erasednode) == _Black)

    {  // erasing black link, must recolor/rebalance tree

        for (; _Fixnode != _Root() && _Color(_Fixnode) == _Black; _Fixnodeparent = _Parent(_Fixnode))

            if (_Fixnode == _Left(_Fixnodeparent))

            {  // fixup left subtree

                _Pnode = _Right(_Fixnodeparent);

                if (_Color(_Pnode) == _Red)

                {  // rotate red up from right subtree

                    _Color(_Pnode) = _Black;

                    _Color(_Fixnodeparent) = _Red;

                    std_Tree_Lrotate(_Fixnodeparent);

                    _Pnode = _Right(_Fixnodeparent);

                }

                if (_Isnil(_Pnode))

                    _Fixnode = _Fixnodeparent;  // shouldn't happen

                else if (_Color(_Left(_Pnode)) == _Black && _Color(_Right(_Pnode)) == _Black)

                {  // redden right subtree with black children

                    _Color(_Pnode) = _Red;

                    _Fixnode = _Fixnodeparent;

                }

                else

                {  // must rearrange right subtree

                    if (_Color(_Right(_Pnode)) == _Black)

                    {  // rotate red up from left sub-subtree

                        _Color(_Left(_Pnode)) = _Black;

                        _Color(_Pnode) = _Red;

                        std_Tree_Rrotate(_Pnode);

                        _Pnode = _Right(_Fixnodeparent);

                    }

                    _Color(_Pnode) = _Color(_Fixnodeparent);

                    _Color(_Fixnodeparent) = _Black;

                    _Color(_Right(_Pnode)) = _Black;

                    std_Tree_Lrotate(_Fixnodeparent);

                    break;  // tree now recolored/rebalanced

                }

            }

            else

            {  // fixup right subtree

                _Pnode = _Left(_Fixnodeparent);

                if (_Color(_Pnode) == _Red)

                {  // rotate red up from left subtree

                    _Color(_Pnode) = _Black;

                    _Color(_Fixnodeparent) = _Red;

                    std_Tree_Rrotate(_Fixnodeparent);

                    _Pnode = _Left(_Fixnodeparent);

                }

                if (_Isnil(_Pnode))

                    _Fixnode = _Fixnodeparent;  // shouldn't happen

                else if (_Color(_Right(_Pnode)) == _Black && _Color(_Left(_Pnode)) == _Black)

                {  // redden left subtree with black children

                    _Color(_Pnode) = _Red;

                    _Fixnode = _Fixnodeparent;

                }

                else

                {  // must rearrange left subtree

                    if (_Color(_Left(_Pnode)) == _Black)

                    {  // rotate red up from right sub-subtree

                        _Color(_Right(_Pnode)) = _Black;

                        _Color(_Pnode) = _Red;

                        std_Tree_Lrotate(_Pnode);

                        _Pnode = _Left(_Fixnodeparent);

                    }

                    _Color(_Pnode) = _Color(_Fixnodeparent);

                    _Color(_Fixnodeparent) = _Black;

                    _Color(_Left(_Pnode)) = _Black;

                    std_Tree_Rrotate(_Fixnodeparent);

                    break;  // tree now recolored/rebalanced

                }

            }

        _Color(_Fixnode) = _Black;  // ensure stopping node is black

    }

    void (*deallocate)(void*);
    if(_Erasednode->text.capacity>=8){deallocate=std_Alloc_destroy_Fn_data;
        if(deallocate){deallocate(_Erasednode->text.pointer);deallocate=std_Alloc_destroy_Fn_data;}
        else free(_Erasednode->text.pointer);
    }else deallocate=std_Alloc_destroy_Fn_data;
    _Erasednode->text.capacity=7;
    _Erasednode->text.size=0;
    _Erasednode->text.buffer[0]=0;
    if(deallocate)deallocate(_Erasednode);else free(_Erasednode);

    if (0 < _Mysize)

        --_Mysize;

    return (_Make_iter(_Where));  // return successor iterator

}
}   // namespace ns_std_Tree_erase_3

// @f4 0x141b3ab20
namespace ns_std_basic_string_erase_u_int64_u_int64 {
struct WideString
{
    union
    {
        wchar_t inlineBuffer[8];
        wchar_t* heapBuffer;
    } storage;
    size_t size;
    size_t capacity;

    wchar_t* Data()
    {
        return capacity >= 8 ? storage.heapBuffer : storage.inlineBuffer;
    }

    void SetSize(size_t length)
    {
        size = length;
        Data()[length] = L'\0';
    }
};

WideString& std_basic_string_erase(WideString& text, size_t offset, size_t count)
{
    size_t oldSize = text.size;
    if (oldSize < offset)
        std::_Xout_of_range("invalid string position");

    if (oldSize - offset <= count)
        text.SetSize(offset);
    else if (count > 0)
    {
        wchar_t* destination = text.Data() + offset;
        size_t newSize = oldSize - count;
        size_t remaining = newSize - offset;
        if (remaining)
            memmove(destination, destination + count, remaining * sizeof(wchar_t));
        text.SetSize(newSize);
    }
    return text;
}
}   // namespace ns_std_basic_string_erase_u_int64_u_int64

// @f4 0x141b3ac20
namespace ns_std_Tree_find_basic_string_wchar_t_char_traits_wchar_t_myallocator_wchar_t {
// Wide string value stored in the set's tree nodes.
struct WideString {
    char opaque[0x20];
};

// A tree node; the stored value begins at offset 0x20.
struct SetNode {
    char opaque[0x20];
    WideString value;
};

// An iterator over the set, holding the node it points at.
struct TreeIterator {
    SetNode* ptr;
    TreeIterator(SetNode* node) : ptr(node) {}
};

struct SetTree {
    SetNode* head;
    TreeIterator std_Tree_find(WideString* key);
};

extern "C" {
// Returns the lower-bound node for a key, or the sentinel node.
SetNode* std_Tree_Lbound_basic_string_wchar_t_char_traits_wchar_t_myallocator_wchar_t(SetTree* tree, WideString* key);
// Compares two wide strings; negative when the first is less than the second.
int std_basic_string_compare(WideString* lhs, WideString* rhs);
}

// std::_Tree<std::_Tset_traits<std::basic_string<wchar_t> > >::find  // src: PDB 1.10.155
TreeIterator SetTree::std_Tree_find(WideString* key)
{
    SetNode* node = std_Tree_Lbound_basic_string_wchar_t_char_traits_wchar_t_myallocator_wchar_t(this, key);
    TreeIterator result = (node == head || std_basic_string_compare(key, &node->value) < 0)
        ? TreeIterator(head) : TreeIterator(node);
    return result;
}
}   // namespace ns_std_Tree_find_basic_string_wchar_t_char_traits_wchar_t_myallocator_wchar_t

// @f4 0x141b3acf0
namespace ns_StartAddress_helper_10 {
struct KeyRecord
{
    void* pActive;                 // 0x00
    char pad08[0x20 - 0x08];
    uint16_t idA;                  // 0x20
    uint16_t idB;                  // 0x22
    uint32_t idC;                  // 0x24
    char pad28;
    uint8_t key[0x1e8 - 0x29];     // 0x29
};

extern KeyRecord libpadDisconnect_data[8];

bool isJedi_u_short_u_short_int(uint16_t a, uint16_t b, uint32_t c);

KeyRecord* StartAddress_helper_10(const uint8_t* key, uint8_t keyLen)
{
    uint8_t i = 0;
    while (i < keyLen && key[i] == 0)
        i++;
    if (i == keyLen)
        return 0;
    for (int n = 0; n < 8; n++)
    {
        KeyRecord* rec = &libpadDisconnect_data[n];
        if (rec->pActive && isJedi_u_short_u_short_int(rec->idA, rec->idB, rec->idC))
        {
            uint8_t j = 0;
            while (j < keyLen && rec->key[j] == key[j])
                j++;
            if (j == keyLen)
                return rec;
        }
    }
    return 0;
}
}   // namespace ns_StartAddress_helper_10

// @f4 0x141b3add0
namespace ns_FindNamedEntry {
struct NamedEntry {
    void* value;
    const wchar_t* name;
};

// Four-entry table of named values.
extern NamedEntry StartAddress_data_4[4];

// Returns the table entry whose name equals the given wide string, or null.
NamedEntry* FindNamedEntry(const wchar_t* name)
{
    for (int i = 0; i < 4; ++i) {
        NamedEntry* entry = &StartAddress_data_4[i];
        if (entry->name && wcscmp(entry->name, name) == 0)
            return entry;
    }
    return 0;
}
}   // namespace ns_FindNamedEntry

// @f4 0x141b3ae30
namespace ns_StartAddress_helper_11 {
// One line of a four-entry name table: a byte that is not compared, a name of up to seven bytes, and a flag
// that says whether the line is in use.
struct Entry
{
    uint8_t code;
    uint8_t name[7];
    uint64_t unk08;
};

extern Entry StartAddress_data_4[4];

// Finds the table line whose name equals the text. The leading zero bytes of the text are skipped first.
Entry* StartAddress_helper_11(const uint8_t* str, uint8_t length)
{
    uint8_t index = 0;

    while (index < length && str[index] == 0)
        ++index;

    if (index == length)
        return nullptr;

    for (int i = 0; i < 4; ++i)
    {
        Entry* e = &StartAddress_data_4[i];

        if (e->unk08 != 0)
        {
            index = 0;
            while (index < length && e->name[index] == str[index])
                ++index;
        }

        if (index == length)
            return e;
    }

    return nullptr;
}
}   // namespace ns_StartAddress_helper_11

// @f4 0x141b3be10
namespace ns_InitLibpad {
// src: strings in the executable ("LibpadOutput", "Libpad", "CreateSemaphore error")
// InitLibpad: sets up the gamepad output semaphore and the 32-slot submission list.

struct Item {
    int index;
    void* handle;
    unsigned short flags;
    void* data;
};

typedef BSSimpleList<Item> Node;

extern "C" {
__declspec(dllimport) void* __stdcall CreateSemaphoreW(void*, long, long, const wchar_t*);
__declspec(dllimport) int __stdcall MessageBoxW(void*, const wchar_t*, const wchar_t*, unsigned);
__declspec(dllimport) void __stdcall InitializeCriticalSection(void*);
__declspec(dllimport) void __stdcall EnterCriticalSection(void*);
__declspec(dllimport) void __stdcall LeaveCriticalSection(void*);

extern void* hObject_2;
extern unsigned char libpadSendOutputReportAsync_data[0x28];
extern Node PadQueueNodes[32];
extern __declspec(align(16)) unsigned char libpadSendOutputReportAsync_data_2[16];
extern const wchar_t string_1909[];
extern const wchar_t string_1910[];
extern const wchar_t string_1911[];
}

extern "C" void InitLibpad() {
    hObject_2 = CreateSemaphoreW(nullptr, 0, 0x20, string_1909);
    if (!hObject_2) {
        MessageBoxW(nullptr, string_1911, string_1910, 0x10);
        return;
    }
    InitializeCriticalSection(libpadSendOutputReportAsync_data);
    *reinterpret_cast<__m128i*>(libpadSendOutputReportAsync_data_2) = _mm_setzero_si128();
    intptr_t cursor = reinterpret_cast<intptr_t>(PadQueueNodes);
    do {
        Node* node = reinterpret_cast<Node*>(cursor - 0x10);
        node->m_item.handle = nullptr;
        node->m_item.flags = 0;
        node->m_pkNext = nullptr;
        node->m_item.data = nullptr;
        node->m_item.index = -1;
        EnterCriticalSection(libpadSendOutputReportAsync_data);
        node->m_pkNext = nullptr;
        Node* tail = PadQueueNodes[31].m_pkNext;
        if (!tail) { PadQueueNodes[31].m_pkNext = node; }
        else { while (tail->m_pkNext) tail = tail->m_pkNext; tail->m_pkNext = node; }
        LeaveCriticalSection(libpadSendOutputReportAsync_data);
        cursor += 0x28;
    } while (cursor < reinterpret_cast<intptr_t>(PadQueueNodes) + 0x28*32);
}
}   // namespace ns_InitLibpad

// @f4 0x141b3bf20
namespace ns_std_Tree_insert_basic_string_wchar_t_char_traits_wchar_t_myallocator_wchar_t {
struct Localm18;
struct Result0;
struct Arg1;

struct Localm18
{
	char pad00[0x10];
};

struct Result0
{
	unsigned __int64 u0;
	unsigned char u8;
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned char u8;
};

extern unsigned char StartAddress_data_3;
Result0* std_Tree_Insert_nohint(unsigned __int64, void*, unsigned int, unsigned __int64, unsigned char);

Arg1* std_Tree_insert_basic_string_wchar_t_char_traits_wchar_t_myallocator_wchar_t(unsigned __int64 auiArg0, Arg1* apArg1, unsigned __int64 auiArg2)
{
	Localm18 kLocalm18;
	Result0* r0 = std_Tree_Insert_nohint(auiArg0, &kLocalm18, 0, auiArg2, (unsigned char)StartAddress_data_3);
	unsigned __int64 v0 = r0->u0;
	apArg1->u8 = (unsigned char)r0->u8;
	apArg1->u0 = v0;
	return apArg1;
}
}   // namespace ns_std_Tree_insert_basic_string_wchar_t_char_traits_wchar_t_myallocator_wchar_t

// @f4 0x141b3bf60
namespace ns_std_set_insert_basic_string_wchar_t_char_traits_wchar_t_myallocator_wchar_t {
// Result of inserting a wide string into the set; node is the tree node, flag is a flag.
struct InsertResult
{
    void* node;
    unsigned char flag;

    InsertResult() {}
    InsertResult(const InsertResult& other) : node(other.node), flag(other.flag) {}
};

extern unsigned char StartAddress_data_3;

extern "C" {
InsertResult* std_Tree_Insert_nohint(void* tree, InsertResult* out, int zero, void* extra, unsigned char flag);
}

// std::set<std::basic_string<wchar_t>>::insert  // src: PDB 1.10.155
InsertResult* std_set_insert_basic_string_wchar_t_char_traits_wchar_t_myallocator_wchar_t(void* tree, InsertResult* __restrict output, void* extra)
{
    InsertResult local;
    InsertResult result = *std_Tree_Insert_nohint(tree, &local, 0, extra, StartAddress_data_3);
    output->node = result.node;
    output->flag = result.flag;
    return output;
}
}   // namespace ns_std_set_insert_basic_string_wchar_t_char_traits_wchar_t_myallocator_wchar_t

// @f4 0x141b3d040
namespace ns_gbeUpdate_helper {
struct Vec3A
{
    char unk00[0x10];
    float x;
    float y;
    float z;
};

struct Vec3
{
    float x;
    float y;
    float z;
};

void gbeUpdate_helper(const Vec3A* a, const Vec3* b, Vec3* out)
{
    out->x = (a->x > b->x) ? -(a->x - b->x) : (b->x - a->x);
    out->y = (a->y > b->y) ? -(a->y - b->y) : (b->y - a->y);
    out->z = (a->z > b->z) ? -(a->z - b->z) : (b->z - a->z);
}
}   // namespace ns_gbeUpdate_helper

// @f4 0x141b3d0c0
namespace ns_GetSquaredEndpointDistances {
struct PointCoordinates
{
    float x;
    float y;
    float z;
};

struct GridCoordinates
{
    int32_t x;
    int32_t y;
    int32_t z;
};

struct GridRegion
{
    uint8_t regionHeader[0x6c];
    GridCoordinates lower;
    GridCoordinates upper;
};

inline float SquaredEndpointDistances(float coordinate, int32_t lower, int32_t upper)
{
    float lowerDistance = static_cast<float>(lower) - coordinate;
    float upperDistance = coordinate - static_cast<float>(upper);
    return upperDistance * upperDistance + lowerDistance * lowerDistance;
}

void GetSquaredEndpointDistances(const GridRegion* region, PointCoordinates* distances, const PointCoordinates* point)
{
    distances->x = SquaredEndpointDistances(point->x, region->lower.x, region->upper.x);
    distances->y = SquaredEndpointDistances(point->y, region->lower.y, region->upper.y);
    distances->z = SquaredEndpointDistances(point->z, region->lower.z, region->upper.z);
}
}   // namespace ns_GetSquaredEndpointDistances

// @f4 0x141b3d150
namespace ns_MoveTowardPointClamped {
struct Vec3 { float x, y, z; };

struct Point
{
    char pad00[0x10];
    float x, y, z;      // 0x10

    void MoveTowardPointClamped(Vec3* out, const Vec3* other, const Vec3* limit);
};

void Point::MoveTowardPointClamped(Vec3* out, const Vec3* other, const Vec3* limit)
{
    float dx = x - other->x;
    if (dx > limit->x)
        dx = limit->x;
    else if (dx < -limit->x)
        dx = -limit->x;
    out->x = x - dx;

    float dy = y - other->y;
    if (dy > limit->y)
        dy = limit->y;
    else if (dy < -limit->y)
        dy = -limit->y;
    out->y = y - dy;

    float dz = z - other->z;
    if (dz > limit->z)
        dz = limit->z;
    else if (dz < -limit->z)
        dz = -limit->z;
    out->z = z - dz;
}
}   // namespace ns_MoveTowardPointClamped

// @f4 0x141b3d1e0
namespace ns_GetLowestBit {
// Reasoned: bit 0 of the flags as 0 or 1.
int32_t GetLowestBit(uint8_t flags)
{
    int32_t result = 0;
    if (flags & 1)
        result = 1;
    return result;
}
}   // namespace ns_GetLowestBit

// @f4 0x141b3d1f0
namespace ns_IsEveryCoordinateGreater {
struct Point {
    float x;
    float y;
    float z;
};

// src: reasoned; 1 when every coordinate of a is greater than b's. Name unknown.
int IsEveryCoordinateGreater(const Point* a, const Point* b)
{
    int result = 0;
    if (a->x > b->x && a->y > b->y && a->z > b->z) {
        result = 1;
    }
    return result;
}
}   // namespace ns_IsEveryCoordinateGreater

// @f4 0x141b3d220
namespace ns_ClearStateFields {
#pragma pack(push, 1)
struct Object
{
	char pad00[0x6c];
	unsigned __int64 u6c;
	unsigned __int64 u74;
	unsigned __int64 u7c;
	unsigned __int64 u84;
	unsigned int u8c;
	char pad90[0x2];
	unsigned short u92;
};
#pragma pack(pop)

void ClearStateFields(Object* apThis)
{
	apThis->u92 = 0;
	apThis->u6c = 0;
	apThis->u74 = 0;
	apThis->u7c = 0;
	apThis->u84 = 0;
	apThis->u8c = 0;
}
}   // namespace ns_ClearStateFields

// @f4 0x141b3d250
namespace ns_SetVectorAt10 {
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
};

struct SourceStruct
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
};

extern "C" void SetVectorAt10(TargetStruct* dest, SourceStruct* src)
{
    dest->unk10 = src->unk00;
    dest->unk14 = src->unk04;
    dest->unk18 = src->unk08;
}
}   // namespace ns_SetVectorAt10

// @f4 0x141b3d270
namespace ns_gbeUpdate_helper_2 {
// Integer 3D point.
struct IntPoint
{
    int x;
    int y;
    int z;
};

// Running bounds and sum of the points added so far.
struct PointAccumulator
{
    uint8_t header[0x6c];
    IntPoint maximum;  // 0x6c
    IntPoint minimum;  // 0x78
    IntPoint sum;      // 0x84
    uint8_t pad90[2];
    uint16_t count;    // 0x92

    void gbeUpdate_helper_2(int16_t x, int16_t y, int16_t z);
};

// Adds a point: updates the count, the sum and the bounding box.
void PointAccumulator::gbeUpdate_helper_2(int16_t x, int16_t y, int16_t z)
{
    ++count;
    sum.x += x;
    sum.y += y;
    sum.z += z;
    if (count == 1)
    {
        maximum.x = x;
        maximum.y = y;
        maximum.z = z;
        minimum.x = x;
        minimum.y = y;
        minimum.z = z;
    }
    else
    {
        if (maximum.x < x)
            maximum.x = x;
        if (minimum.x > x)
            minimum.x = x;
        if (maximum.y < y)
            maximum.y = y;
        if (minimum.y > y)
            minimum.y = y;
        if (maximum.z < z)
            maximum.z = z;
        if (minimum.z > z)
            minimum.z = z;
    }
}
}   // namespace ns_gbeUpdate_helper_2

// @f4 0x141b3d300
namespace ns_gbeInit {
// gbeInit: clears a 0x94-byte object and resets its leading count field.
// src: reasoned name (the symbol is unknown; the behaviour follows from the object layout)
struct NiZeroedObject {
    uint32_t count;
};

void gbeInit(NiZeroedObject* object) {
    if (object == nullptr) {
        return;
    }
    memset(object, 0, 0x94);
    object->count = 0;
}
}   // namespace ns_gbeInit

// @f4 0x141b3d360
namespace ns_gbeSetup {
// A packed integer segment: start point, end point and the number of steps between them.
struct PackedSegment
{
    int16_t sStartX;
    int16_t sStartY;
    int16_t sStartZ;
    int16_t sEndX;
    int16_t sEndY;
    int16_t sEndZ;
    int16_t sSteps;
    int16_t sCount;
};

// Per-step stepping parameters derived from a packed segment.
struct SegmentStepper
{
    uint32_t uiActive;
    float fStepX;
    float fStepY;
    float fStepZ;
    float fStartX;
    float fStartY;
    float fStartZ;
    uint32_t uiValid;
    uint8_t pad20[0x30];
    float fRangeX;
    float fRangeY;
    float fRangeZ;
    float fSpreadX;
    float fSpreadY;
    float fSpreadZ;
    float fWeight;
    uint8_t pad6c[0x24];
    uint16_t usLifetime;
};


// Absolute distance per step along one axis.
inline float StepLength(int32_t iDelta, int32_t iSteps)
{
    float fDistance = static_cast<float>(iDelta);
    fDistance = fDistance < 0.0f ? -fDistance : fDistance;
    return fDistance / static_cast<float>(iSteps);
}
// src: reasoned name unknown; kept as the placeholder.
void gbeSetup(SegmentStepper* apStepper, const PackedSegment* apSegment)
{
    if (apSegment->sSteps == 0 || apSegment->sCount == 0)
    {
        return;
    }

    apStepper->uiValid = 1;
    apStepper->fStartX = static_cast<float>(apSegment->sStartX);
    apStepper->fStartY = static_cast<float>(apSegment->sStartY);
    apStepper->fStartZ = static_cast<float>(apSegment->sStartZ);
    apStepper->fStepX = StepLength(apSegment->sEndX - apSegment->sStartX, apSegment->sSteps);
    apStepper->fStepY = StepLength(apSegment->sEndY - apSegment->sStartY, apSegment->sSteps);
    apStepper->fStepZ = StepLength(apSegment->sEndZ - apSegment->sStartZ, apSegment->sSteps);
    apStepper->fWeight = 1.0f;
    apStepper->uiActive = 1;
    apStepper->usLifetime = 250;
    apStepper->fRangeX = apStepper->fStepX * 6.0f;
    apStepper->fRangeY = apStepper->fStepY * 6.0f;
    apStepper->fRangeZ = apStepper->fStepZ * 6.0f;
    apStepper->fSpreadX = apStepper->fStepX * apStepper->fStepX;
    apStepper->fSpreadX += apStepper->fSpreadX;
    apStepper->fSpreadY = apStepper->fStepY * apStepper->fStepY;
    apStepper->fSpreadY += apStepper->fSpreadY;
    apStepper->fSpreadZ = apStepper->fStepZ * apStepper->fStepZ;
    apStepper->fSpreadZ += apStepper->fSpreadZ;
}
}   // namespace ns_gbeSetup

// @f4 0x141b3d4b0
namespace ns_gbeUpdate {
// src: PDB 1.10.155 (type and member names)
struct GyroValF
{
    float fX;
    float fY;
    float fZ;
};

// src: PDB 1.10.155 (type and member names)
struct GyroBiasEstimatePrm
{
    int32_t iEnabled;                    // 0x00
    uint32_t unk04;                      // 0x04
    uint64_t unk08;                      // 0x08
    GyroValF kCurrent;                   // 0x10
    uint8_t ucFlags;                     // 0x1c
    uint8_t unk1D;                       // 0x1d
    uint16_t unk1E;                      // 0x1e
    uint64_t unk20;                      // 0x20
    uint64_t unk28;                      // 0x28
    uint64_t unk30;                      // 0x30
    uint64_t unk38;                      // 0x38
    uint64_t unk40;                      // 0x40
    uint64_t unk48;                      // 0x48
    float fMaxStep[3];                   // 0x50
    float fVarianceLimit[3];             // 0x5c
    uint32_t unk68;                      // 0x68
    int32_t iMaxSamples[3];              // 0x6c
    int32_t iMinSamples[3];              // 0x78
    int32_t iSums[3];                    // 0x84
    uint16_t usTargetCount;              // 0x90
    uint16_t usSampleCount;              // 0x92
};

// @f4-second-body 0x141b3d270
static void gbeUpdate_helper_2(GyroBiasEstimatePrm* apPrm, short asX, short asY, short asZ)
{
    apPrm->usSampleCount++;
    apPrm->iSums[0] += asX;
    apPrm->iSums[1] += asY;
    apPrm->iSums[2] += asZ;
    if (apPrm->usSampleCount == 1)
    {
        apPrm->iMaxSamples[0] = asX;
        apPrm->iMaxSamples[1] = asY;
        apPrm->iMaxSamples[2] = asZ;
        apPrm->iMinSamples[0] = asX;
        apPrm->iMinSamples[1] = asY;
        apPrm->iMinSamples[2] = asZ;
    }
    else
    {
        if (apPrm->iMaxSamples[0] < asX)
            apPrm->iMaxSamples[0] = asX;
        if (apPrm->iMinSamples[0] > asX)
            apPrm->iMinSamples[0] = asX;
        if (apPrm->iMaxSamples[1] < asY)
            apPrm->iMaxSamples[1] = asY;
        if (apPrm->iMinSamples[1] > asY)
            apPrm->iMinSamples[1] = asY;
        if (apPrm->iMaxSamples[2] < asZ)
            apPrm->iMaxSamples[2] = asZ;
        if (apPrm->iMinSamples[2] > asZ)
            apPrm->iMinSamples[2] = asZ;
    }
}

// @f4-second-body 0x141b3d040
static void gbeUpdate_helper(GyroBiasEstimatePrm* apPrm, GyroValF* apSource, GyroValF* apDelta)
{
    apDelta->fX = apPrm->kCurrent.fX > apSource->fX ? -(apPrm->kCurrent.fX - apSource->fX) : apSource->fX - apPrm->kCurrent.fX;
    apDelta->fY = apPrm->kCurrent.fY > apSource->fY ? -(apPrm->kCurrent.fY - apSource->fY) : apSource->fY - apPrm->kCurrent.fY;
    apDelta->fZ = apPrm->kCurrent.fZ > apSource->fZ ? -(apPrm->kCurrent.fZ - apSource->fZ) : apSource->fZ - apPrm->kCurrent.fZ;
}

// Folds one full window of gyro samples into the bias estimate; true when the estimate was updated.
// src: PDB 1.10.155 0x141b3d4b0
int gbeUpdate(GyroBiasEstimatePrm* apPrm, short asX, short asY, short asZ, GyroValF* apUpdated, GyroValF* apDelta)
{
    int iResult = 0;
    if (apPrm->iEnabled == 0)
        return 0;

    gbeUpdate_helper_2(apPrm, asX, asY, asZ);
    if (apPrm->usSampleCount == apPrm->usTargetCount)
    {
        unsigned int uiCount = apPrm->usTargetCount; // Q14: converted per division, a float local for the count compiles differently
        float fCenter[3]; // mean of the samples, per axis
        // spread of the samples around their mean, per axis
        float fVariance[3]; // Q14: kept as an array, as three locals the variances fold into the condition
        fCenter[0] = apPrm->iSums[0] / (float)uiCount;
        fCenter[1] = apPrm->iSums[1] / (float)uiCount;
        fCenter[2] = apPrm->iSums[2] / (float)uiCount;
        for (int iAxis = 0; iAxis < 3; iAxis++)
        {
            // squared distance from the mean up to the highest sample, then down to the lowest one;
            // Q14: added in two statements, as one expression the compiler orders them differently
            fVariance[iAxis] = (apPrm->iMaxSamples[iAxis] - fCenter[iAxis]) * (apPrm->iMaxSamples[iAxis] - fCenter[iAxis]);
            fVariance[iAxis] += (fCenter[iAxis] - apPrm->iMinSamples[iAxis]) * (fCenter[iAxis] - apPrm->iMinSamples[iAxis]);
        }

        if (fVariance[0] < apPrm->fVarianceLimit[0] && fVariance[1] < apPrm->fVarianceLimit[1]
            && fVariance[2] < apPrm->fVarianceLimit[2] && (apPrm->ucFlags & 1))
        {
            float fDeltaX = apPrm->kCurrent.fX - fCenter[0];
            if (fDeltaX > apPrm->fMaxStep[0])
                fDeltaX = apPrm->fMaxStep[0];
            else if (fDeltaX < -apPrm->fMaxStep[0])
                fDeltaX = -apPrm->fMaxStep[0];
            apUpdated->fX = apPrm->kCurrent.fX - fDeltaX;

            float fDeltaY = apPrm->kCurrent.fY - fCenter[1];
            if (fDeltaY > apPrm->fMaxStep[1])
                fDeltaY = apPrm->fMaxStep[1];
            else if (fDeltaY < -apPrm->fMaxStep[1])
                fDeltaY = -apPrm->fMaxStep[1];
            apUpdated->fY = apPrm->kCurrent.fY - fDeltaY;

            float fDeltaZ = apPrm->kCurrent.fZ - fCenter[2];
            if (fDeltaZ > apPrm->fMaxStep[2])
                fDeltaZ = apPrm->fMaxStep[2];
            else if (fDeltaZ < -apPrm->fMaxStep[2])
                fDeltaZ = -apPrm->fMaxStep[2];
            apUpdated->fZ = apPrm->kCurrent.fZ - fDeltaZ;

            gbeUpdate_helper(apPrm, apUpdated, apDelta);
            apPrm->kCurrent = *apUpdated;
            iResult = 1;
        }

        apPrm->usSampleCount = 0;
        memset(apPrm->iMaxSamples, 0, sizeof(apPrm->iMaxSamples));
        memset(apPrm->iMinSamples, 0, sizeof(apPrm->iMinSamples));
        memset(apPrm->iSums, 0, sizeof(apPrm->iSums));
    }
    return iResult;
}
}   // namespace ns_gbeUpdate

// @f4 0x141b3d6c0
namespace ns_NiMalloc {
// What an allocation or release is for (Gamebryo).  src: Gamebryo NiMemManager
enum NiMemEventType {
    NI_UNKNOWN,
    NI_OPER_NEW,
    NI_OPER_NEW_ALIGNED,
    NI_OPER_DELETE,
    NI_OPER_DELETE_ALIGNED,
    NI_MALLOC
};

// Gamebryo's allocator interface: slot 1 allocates.  src: Gamebryo NiAllocator
class NiAllocator {
public:
    virtual ~NiAllocator();
    virtual void* Allocate(size_t& sizeInBytes, size_t& alignment, NiMemEventType eventType, bool provideAccurateSizeOnDeallocate,
                           const char* file, int line, const char* function);
};

// Gamebryo's memory manager: its allocator first.  src: Gamebryo NiMemManager
class NiMemManager {
public:
    NiAllocator* m_pkAllocator;
};

extern NiMemManager* __restrict NiMemManager_ms_pkMemManager;

// Allocates memory through the Gamebryo allocator (at least one byte, 8-byte aligned).  src: modding community (CommonLibF4 + Address Library)
void* NiMalloc(size_t size)
{
    size_t alignment = 8;
    if (!size) {
        size = 1;
    }
    size_t bytes;
    bytes = size;
    return NiMemManager_ms_pkMemManager->m_pkAllocator->Allocate(bytes, alignment, NI_MALLOC, false, 0, -1, 0);
}
}   // namespace ns_NiMalloc

// @f4 0x141b3d720
namespace ns_NiAlignedMalloc {
class DispatchInterface_4d {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint64_t, uint64_t, uint32_t, uint8_t, uint64_t, uint32_t, uint64_t) = 0;
};

extern uint64_t NiMemManager_ms_pkMemManager;

uint64_t NiAlignedMalloc(uint64_t arg1, uint64_t arg2)
{
    uint64_t outputValue1;
    uint64_t outputValue2;
    outputValue1 = arg2;
    const uint64_t value2 = NiMemManager_ms_pkMemManager;
    outputValue2 = (arg1 == 0) ? static_cast<uint64_t>(1) : arg1;
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value2);
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface_4d*>(value4)->Invoke(reinterpret_cast<uintptr_t>(&outputValue2), reinterpret_cast<uintptr_t>(&outputValue1), static_cast<uint32_t>(static_cast<uint64_t>(0) + 0x7), static_cast<uint8_t>(0), static_cast<uint64_t>(0), 0xffffffffu, static_cast<uint64_t>(0));
    return callResult1;
}
}   // namespace ns_NiAlignedMalloc

// @f4 0x141b3d780
namespace ns_NiRealloc {
enum NiMemEventType
{
	kNiMemEvent_Reallocate = 6,
	kNiMemEvent_Free = 9
};

class NiAllocator  // src: RTTI
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Deallocate(void* a_memory, NiMemEventType a_event, size_t a_size);  // 10
	virtual void* Reallocate(void* a_memory, size_t& a_size, size_t& a_alignment, NiMemEventType a_event, bool a_provideAccurateSizeOnDeallocate, size_t a_currentSize, const char* a_file, int32_t a_line, const char* a_function);  // 18
};

struct NiMemManager
{
	NiAllocator* allocator;  // 00
};

extern NiMemManager* NiMemManager_ms_pkMemManager;

void* NiMalloc(size_t a_size);

void* _NiRealloc(void* a_memory, size_t a_size)
{
	if (a_size == 0 && a_memory) {
		NiMemManager_ms_pkMemManager->allocator->Deallocate(a_memory, kNiMemEvent_Free, static_cast<size_t>(-1));
		return 0;
	}
	if (!a_memory)
		return NiMalloc(a_size);
	{
		size_t size = a_size;
		NiAllocator* allocator = NiMemManager_ms_pkMemManager->allocator;
		size_t alignment = 8;
		return allocator->Reallocate(a_memory, size, alignment, kNiMemEvent_Reallocate, false, static_cast<size_t>(-1), 0, -1, 0);
	}
}
}   // namespace ns_NiRealloc

// @f4 0x141b3d830
namespace ns_NiAlignedRealloc {
struct NiAllocator
{
    virtual ~NiAllocator() {}
    virtual void* Allocate(uint64_t& stSizeInBytes, uint64_t& stAlignment, int32_t eEventType, bool bProvideAccurateSizeOnDeallocate, const char* pcFile, int32_t iLine, const char* pcFunction) = 0;
    virtual void Deallocate(void* pvMemory, int32_t eEventType, uint64_t stSizeInBytes) = 0;
    virtual void* Reallocate(void* pvMemory, uint64_t& stSizeInBytes, uint64_t& stAlignment, int32_t eEventType, bool bProvideAccurateSizeOnDeallocate, uint64_t stSizeCurrent, const char* pcFile, int32_t iLine, const int8_t* pcFunction) = 0;
};

extern NiAllocator** __restrict NiMemManager_ms_pkMemManager;

void* NiAlignedRealloc(void* pvMem, uint64_t stSizeInBytes, uint64_t stAlignment)
{
    uint64_t alignmentValue;
    uint64_t sizeValue;

    if (stSizeInBytes == 0 && pvMem != 0)
    {
        (*NiMemManager_ms_pkMemManager)->Deallocate(pvMem, 10, (int64_t)-1);
        return 0;
    }

    if (pvMem == 0)
    {
        sizeValue = stSizeInBytes == 0 ? 1 : stSizeInBytes;
        alignmentValue = stAlignment;
        return (*NiMemManager_ms_pkMemManager)->Allocate(sizeValue, alignmentValue, 7, false, 0, -1, 0);
    }

    sizeValue = stSizeInBytes;
    alignmentValue = stAlignment;
    return (*NiMemManager_ms_pkMemManager)->Reallocate(pvMem, sizeValue, alignmentValue, 8, false, (uint64_t)-1, 0, -1, 0);
}
}   // namespace ns_NiAlignedRealloc

// @f4 0x141b3d920
namespace ns_NiFree {
// What an allocation or release is for (Gamebryo).  src: Gamebryo NiMemManager
enum NiMemEventType {
    NI_UNKNOWN,
    NI_OPER_NEW,
    NI_OPER_NEW_ALIGNED,
    NI_OPER_DELETE,
    NI_OPER_DELETE_ALIGNED,
    NI_MALLOC,
    NI_REALLOC,
    NI_ALIGNEDMALLOC,
    NI_ALIGNEDREALLOC,
    NI_FREE,
    NI_ALIGNEDFREE
};

// Gamebryo's allocator interface: slot 2 releases memory.  src: Gamebryo NiAllocator
class NiAllocator {
public:
    virtual ~NiAllocator();
    virtual void* Allocate(size_t& sizeInBytes, size_t& alignment, NiMemEventType eventType, bool provideAccurateSizeOnDeallocate,
                           const char* file, int line, const char* function);
    virtual void Deallocate(void* memory, NiMemEventType eventType, size_t sizeInBytes);
};

// Gamebryo's memory manager: its allocator first.  src: Gamebryo NiMemManager
class NiMemManager {
public:
    NiAllocator* m_pkAllocator;
};

extern NiMemManager* NiMemManager_ms_pkMemManager;

// Releases memory from NiMalloc through the Gamebryo allocator (size unknown).  src: modding community (CommonLibF4 + Address Library)
void NiFree(void* memory)
{
    if (memory) {
        NiMemManager_ms_pkMemManager->m_pkAllocator->Deallocate(memory, NI_FREE, static_cast<size_t>(-1));
    }
}
}   // namespace ns_NiFree

// @f4 0x141b3d950
namespace ns_NiAlignedFree {
// src: reasoned; the global allocator interface (slots 2 and 5 free memory with a tag)
class Allocator {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02(void* memory, unsigned int tag, long long size);
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05(void* memory, unsigned int tag, long long size);
};

extern Allocator** NiMemManager_ms_pkMemManager;

// src: reasoned; frees the memory through slot 2 of the global allocator (tag 10, unknown size). Name unknown.
void _NiAlignedFree(void* memory)
{
    if (memory) {
        (*NiMemManager_ms_pkMemManager)->Slot02(memory, 10, -1);
    }
}
}   // namespace ns_NiAlignedFree

// @f4 0x141b3d980
namespace ns_NiExternalMalloc {
struct NiAllocator {
    virtual ~NiAllocator();
    virtual void* Allocate(uint64_t& stSizeInBytes, uint64_t& stAlignment, int32_t eEventType, bool bProvideAccurateSizeOnDeallocate, const char* pcFile, int32_t iLine, const char* pcFunction);
    virtual void Deallocate(void* pvMemory, int32_t eEventType, uint64_t stSizeInBytes);
    virtual void* Reallocate(void* pvMemory, uint64_t& stSizeInBytes, uint64_t& stAlignment, int32_t eEventType, bool bProvideAccurateSizeOnDeallocate, uint64_t stSizeCurrent, const char* pcFile, int32_t iLine, const int8_t* pcFunction);
    virtual void* ExternalAllocate(uint64_t& stSizeInBytes, uint64_t& stAlignment, int32_t eEventType, bool bProvideAccurateSizeOnDeallocate, const char* pcFile, int32_t iLine, const char* pcFunction);
};

struct NiMemManager {
    NiAllocator* m_pkAllocator;
};

extern NiMemManager* __restrict NiMemManager_ms_pkMemManager;

void* NiExternalMalloc(uint64_t stSizeInBytes)
{
    uint64_t sizeValue;
    uint64_t alignmentValue;
    uint64_t allocatorManager;
    uint64_t allocator;
    uint64_t vtable;

    sizeValue = stSizeInBytes == 0 ? 1 : stSizeInBytes;
    (&alignmentValue)[0] = 8;
    allocatorManager = (uint64_t)NiMemManager_ms_pkMemManager;
    allocator = *(uint64_t*)allocatorManager;
    vtable = *(uint64_t*)allocator;
    return ((NiAllocator*)allocator)->ExternalAllocate(sizeValue, alignmentValue, 11, false, 0, -1, 0);
}
}   // namespace ns_NiExternalMalloc

// @f4 0x141b3d9e0
namespace ns_NiExternalAlignedMalloc {
class DispatchInterface_4d {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke(uint64_t, uint64_t, uint32_t, uint8_t, uint64_t, uint32_t, uint64_t) = 0;
};

extern uint64_t NiMemManager_ms_pkMemManager;

uint64_t NiExternalAlignedMalloc(uint64_t arg1, uint64_t arg2)
{
    uint64_t outputValue1;
    uint64_t outputValue2;
    outputValue1 = arg2;
    const uint64_t value2 = NiMemManager_ms_pkMemManager;
    outputValue2 = (arg1 == 0) ? static_cast<uint64_t>(1) : arg1;
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value2);
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface_4d*>(value4)->Invoke(reinterpret_cast<uintptr_t>(&outputValue2), reinterpret_cast<uintptr_t>(&outputValue1), static_cast<uint32_t>(static_cast<uint64_t>(0) + 0xd), static_cast<uint8_t>(0), static_cast<uint64_t>(0), 0xffffffffu, static_cast<uint64_t>(0));
    return callResult1;
}
}   // namespace ns_NiExternalAlignedMalloc

// @f4 0x141b3da40
#pragma push_macro("NI_MEM_ALIGNMENT_DEFAULT")
#pragma push_macro("NI_MEM_DEALLOC_SIZE_DEFAULT")
#pragma push_macro("NI_MEM_FILE_DEFAULT")
#pragma push_macro("NI_MEM_FUNCTION_DEFAULT")
#pragma push_macro("NI_MEM_LINE_DEFAULT")
namespace ns_NiExternalRealloc {
enum NiMemEventType {
    NI_UNKNOWN = 0,
    NI_EXTERNAL_MALLOC = 11,
    NI_EXTERNAL_REALLOC = 12,
    NI_EXTERNAL_FREE = 15,
};

#define NI_MEM_ALIGNMENT_DEFAULT 8
#define NI_MEM_DEALLOC_SIZE_DEFAULT static_cast<size_t>(-1)
#define NI_MEM_FILE_DEFAULT 0
#define NI_MEM_LINE_DEFAULT -1
#define NI_MEM_FUNCTION_DEFAULT 0

class NiAllocator {
public:
    virtual ~NiAllocator();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void* Allocate(size_t& stSizeInBytes, size_t& stAlignment, NiMemEventType eEventType,
                           bool bProvideAccurateSizeOnDeallocate, const char* pcFile, int iLine,
                           const char* pcFunction) = 0;
    virtual void Deallocate(void* pvMemory, NiMemEventType eEventType, size_t stSizeInBytes) = 0;
    virtual void* Reallocate(void* pvMemory, size_t& stSizeInBytes, size_t& stAlignment, NiMemEventType eEventType,
                             bool bProvideAccurateSizeOnDeallocate, size_t stSizeCurrent, const char* pcFile,
                             int iLine, const char* pcFunction) = 0;
};

class NiMemManager {
public:
    static NiMemManager* GetMemManager();

    void Deallocate(void* pvMem, NiMemEventType eEventType, size_t stSizeInBytes = NI_MEM_DEALLOC_SIZE_DEFAULT) {
        m_pkAllocator->Deallocate(pvMem, eEventType, stSizeInBytes);
    }

    void* Reallocate(void* pvMem, size_t stSizeInBytes, size_t stAlignment, NiMemEventType eEventType,
                     bool bProvideAccurateSizeOnDeallocate, size_t stSizeCurrent,
                     const char* pcFile = NI_MEM_FILE_DEFAULT, int iLine = NI_MEM_LINE_DEFAULT,
                     const char* pcFunction = NI_MEM_FUNCTION_DEFAULT) {
        return m_pkAllocator->Reallocate(pvMem, stSizeInBytes, stAlignment, eEventType,
                                         bProvideAccurateSizeOnDeallocate, stSizeCurrent, pcFile, iLine, pcFunction);
    }

    NiAllocator* m_pkAllocator;
};

// The memory manager instance (uninitialized data, set at runtime).
extern NiMemManager* NiMemManager_ms_pkMemManager;

inline NiMemManager* NiMemManager::GetMemManager() { return NiMemManager_ms_pkMemManager; }

void* _NiExternalMalloc(size_t stSizeInBytes);

inline void _NiExternalFree(void* pvMem) {
    if (pvMem == 0) {
        return;
    }
    NiMemManager::GetMemManager()->Deallocate(pvMem, NI_EXTERNAL_FREE);
}

// src: PC_PDB_2019 0x141b3da40
void* _NiExternalRealloc(void* pvMem, size_t stSizeInBytes) {
    if (stSizeInBytes == 0 && pvMem != 0) {
        _NiExternalFree(pvMem);
        return 0;
    } else if (pvMem == 0) {
        return _NiExternalMalloc(stSizeInBytes);
    }

    size_t stAlignment = NI_MEM_ALIGNMENT_DEFAULT;
    return NiMemManager::GetMemManager()->Reallocate(pvMem, stSizeInBytes, stAlignment, NI_EXTERNAL_REALLOC, false,
                                                     NI_MEM_DEALLOC_SIZE_DEFAULT);
}
}   // namespace ns_NiExternalRealloc
#pragma pop_macro("NI_MEM_ALIGNMENT_DEFAULT")
#pragma pop_macro("NI_MEM_DEALLOC_SIZE_DEFAULT")
#pragma pop_macro("NI_MEM_FILE_DEFAULT")
#pragma pop_macro("NI_MEM_FUNCTION_DEFAULT")
#pragma pop_macro("NI_MEM_LINE_DEFAULT")

// @f4 0x141b3daf0
namespace ns_NiExternalAlignedRealloc {
// src: PC_PDB_2019 0x141b3daf0
// Gamebryo realloc for aligned memory owned outside the engine: a zero size frees, a null block allocates,
// anything else reallocates through the memory manager's allocator.

enum NiMemEventType
{
    NI_EXTERNALALIGNEDMALLOC = 13,
    NI_EXTERNALALIGNEDREALLOC = 14,
    NI_EXTERNALALIGNEDFREE = 16
};

class NiAllocator
{
public:
    virtual ~NiAllocator();
    virtual void* Allocate(size_t& stSizeInBytes, size_t& stAlignment, NiMemEventType eEventType,
        bool bProvideAccurateSizeOnDeallocate, const char* pcFile, int iLine, const char* pcFunction);
    virtual void Deallocate(void* pvMemory, NiMemEventType eEventType, size_t stSizeInBytes);
    virtual void* Reallocate(void* pvMemory, size_t& stSizeInBytes, size_t& stAlignment,
        NiMemEventType eEventType, bool bProvideAccurateSizeOnDeallocate, size_t stSizeCurrent,
        const char* pcFile, int iLine, const char* pcFunction);
    virtual void* ExternalAllocate(size_t& stSizeInBytes, size_t& stAlignment, NiMemEventType eEventType,
        bool bProvideAccurateSizeOnDeallocate, const char* pcFile, int iLine, const char* pcFunction);
    virtual void ExternalDeallocate(void* pvMemory, NiMemEventType eEventType, size_t stSizeInBytes);
    virtual void* ExternalReallocate(void* pvMemory, size_t& stSizeInBytes, size_t& stAlignment,
        NiMemEventType eEventType, bool bProvideAccurateSizeOnDeallocate, size_t stSizeCurrent,
        const char* pcFile, int iLine, const char* pcFunction);
};

class NiMemManager
{
public:
    static NiMemManager& GetMemManager();

    void* ExternalAllocate(size_t stSizeInBytes, size_t stAlignment, NiMemEventType eEventType,
        bool bProvideAccurateSizeOnDeallocate, const char* pcFile, int iLine, const char* pcFunction)
    {
        if (stSizeInBytes == 0)
            stSizeInBytes = 1;
        return m_pkAllocator->ExternalAllocate(stSizeInBytes, stAlignment, eEventType,
            bProvideAccurateSizeOnDeallocate, pcFile, iLine, pcFunction);
    }

    void* ExternalReallocate(void* pvMemory, size_t stSizeInBytes, size_t stAlignment, NiMemEventType eEventType,
        bool bProvideAccurateSizeOnDeallocate, size_t stSizeCurrent, const char* pcFile, int iLine,
        const char* pcFunction)
    {
        return m_pkAllocator->ExternalReallocate(pvMemory, stSizeInBytes, stAlignment, eEventType,
            bProvideAccurateSizeOnDeallocate, stSizeCurrent, pcFile, iLine, pcFunction);
    }

    NiAllocator* m_pkAllocator;
};

extern NiMemManager* NiMemManager_ms_pkMemManager;   // NiMemManager::ms_pkMemManager

inline NiMemManager& NiMemManager::GetMemManager()
{
    return *NiMemManager_ms_pkMemManager;
}

inline void* _NiExternalAlignedMalloc141b3daf0(size_t stSizeInBytes, size_t stAlignment)
{
    return NiMemManager::GetMemManager().ExternalAllocate(stSizeInBytes, stAlignment,
        NI_EXTERNALALIGNEDMALLOC, false, 0, -1, 0);
}

inline void _NiExternalAlignedFree141b3daf0(void* pvMemory)
{
    NiMemManager::GetMemManager().m_pkAllocator->ExternalDeallocate(pvMemory, NI_EXTERNALALIGNEDFREE,
        (size_t)-1);
}

void* _NiExternalAlignedRealloc(void* pvMem, size_t stSizeInBytes, size_t stAlignment)
{
    if (stSizeInBytes == 0 && pvMem != 0)
    {
        _NiExternalAlignedFree141b3daf0(pvMem);
        return 0;
    }
    else if (pvMem == 0)
    {
        return _NiExternalAlignedMalloc141b3daf0(stSizeInBytes, stAlignment);
    }

    return NiMemManager::GetMemManager().ExternalReallocate(pvMem, stSizeInBytes, stAlignment,
        NI_EXTERNALALIGNEDREALLOC, false, (size_t)-1, 0, -1, 0);
}
}   // namespace ns_NiExternalAlignedRealloc

// @f4 0x141b3dbe0
namespace ns_NiExternalFree {
// src: reasoned; the global allocator interface (slots 2 and 5 free memory with a tag)
class Allocator {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02(void* memory, unsigned int tag, long long size);
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05(void* memory, unsigned int tag, long long size);
};

extern Allocator** NiMemManager_ms_pkMemManager;

// src: reasoned; frees the memory through slot 5 of the global allocator (tag 15, unknown size). Name unknown.
void _NiExternalAlignedFree(void* memory)
{
    if (memory) {
        (*NiMemManager_ms_pkMemManager)->Slot05(memory, 15, -1);
    }
}
}   // namespace ns_NiExternalFree

// @f4 0x141b3dc10
namespace ns_NiExternalAlignedFree {
// src: reasoned; the global allocator interface (slots 2 and 5 free memory with a tag)
class Allocator {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02(void* memory, unsigned int tag, long long size);
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05(void* memory, unsigned int tag, long long size);
};

extern Allocator** NiMemManager_ms_pkMemManager;

// src: reasoned; frees the memory through slot 5 of the global allocator (tag 16, unknown size). Name unknown.
void _NiExternalAlignedFree(void* memory)
{
    if (memory) {
        (*NiMemManager_ms_pkMemManager)->Slot05(memory, 16, -1);
    }
}
}   // namespace ns_NiExternalAlignedFree

// @f4 0x141b3dc40
namespace ns_NiMemManager_Allocate {
struct Object;
class Type1_0;

struct Object
{
	Type1_0* p0;
};

class Type1_0
{

public:
	virtual void V0();
	virtual void V1(void*, void*, unsigned __int64, unsigned char, unsigned __int64, unsigned int, unsigned __int64);
};

void NiMemManager_Allocate(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned char auiArg4, unsigned __int64 auiArg5, unsigned int auiArg6, unsigned __int64 auiArg7)
{
	apThis->p0->V1(&auiArg1, &auiArg2, auiArg3, (unsigned char)((unsigned char)auiArg4), auiArg5, (unsigned int)auiArg6, auiArg7);
}
}   // namespace ns_NiMemManager_Allocate

// @f4 0x141b3dca0
namespace ns_NiMemManager_AllocateExternal {
class ForwardedInterface
{
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Forward(void* const& first, void* const& second, void* third, bool flag, void* fifth, uint32_t sixth,
                         void* seventh);
};

struct ForwardingWrapper {
    ForwardedInterface* target;
};

// Forwards the call to the wrapped interface, passing the first two arguments by reference.
void NiMemManager_AllocateExternal(ForwardingWrapper* wrapper, void* first, void* second, void* third, bool flag, void* fifth,
                   uint32_t sixth, void* seventh)
{
    wrapper->target->Forward(first, second, third, flag, fifth, sixth, seventh);
}
}   // namespace ns_NiMemManager_AllocateExternal

// @f4 0x141b3dd30
namespace ns_NiMemManager_Reallocate {
struct Object;
class Type1_0;

struct Object
{
	Type1_0* p0;
};

class Type1_0
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3(unsigned __int64, void*, void*, unsigned int, unsigned char, unsigned __int64, unsigned __int64, unsigned int, unsigned __int64);
};

void NiMemManager_Reallocate(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned int auiArg4, unsigned char auiArg5, unsigned __int64 auiArg6, unsigned __int64 auiArg7, unsigned int auiArg8, unsigned __int64 auiArg9)
{
	apThis->p0->V3(auiArg1, &auiArg2, &auiArg3, (unsigned int)auiArg4, (unsigned char)((unsigned char)auiArg5), auiArg6, auiArg7, (unsigned int)auiArg8, auiArg9);
}
}   // namespace ns_NiMemManager_Reallocate

// @f4 0x141b3dda0
namespace ns_NiMemManager_ReallocateExternal {
struct Object;
class Type1_0;

struct Object
{
	Type1_0* p0;
};

class Type1_0
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6(unsigned __int64, void*, void*, unsigned int, unsigned char, unsigned __int64, unsigned __int64, unsigned int, unsigned __int64);
};

void NiMemManager_ReallocateExternal(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned int auiArg4, unsigned char auiArg5, unsigned __int64 auiArg6, unsigned __int64 auiArg7, unsigned int auiArg8, unsigned __int64 auiArg9)
{
	apThis->p0->V6(auiArg1, &auiArg2, &auiArg3, (unsigned int)auiArg4, (unsigned char)((unsigned char)auiArg5), auiArg6, auiArg7, (unsigned int)auiArg8, auiArg9);
}
}   // namespace ns_NiMemManager_ReallocateExternal
