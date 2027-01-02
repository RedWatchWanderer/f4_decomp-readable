// Functions of bnet/VCCS/Catalog/ListItemsResult in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <new>
#include <type_traits>
#include <vector>

// @f4 0x14268f540
struct Callback
{
    void* ctx;
    void (*fn)(void*);
    Callback(Callback& o) : ctx(o.ctx), fn(o.fn) { o.fn = 0; o.ctx = 0; }
    ~Callback() { if (fn) fn(ctx); ctx = 0; }
};

struct Pair
{
    void* a;
    void* b;
};

struct Holder
{
    void* ctx;
    void (*fn)(void*);
    Pair p;
};

Holder* bnet_VCCS_Catalog_ListItemsResult_ctor(Holder* self, Callback c, const Pair& pp)
{
    self->ctx = c.ctx;
    self->fn = c.fn;
    c.fn = 0;
    c.ctx = 0;
    self->p = pp;
    return self;
}

// @f4 0x14268f950
// Private stand-in (Q5 debt): a one-slot owner block cleared on destruction.
struct OwnerSlot58A {
    void* next;                      // 0x00
    void (*release)(void*);          // 0x08
};

// Destroys the block: hand the tracked entry to the release routine when one
// is installed, then clear the slot either way.
void bnet_VCCS_Catalog_ListItemsResult_dtor(OwnerSlot58A* self)
{
    if (self->release != NULL) {
        self->release(self->next);
        self->next = NULL;
    } else {
        self->next = NULL;
    }
}

// @f4 0x142690a40
struct Object;
struct Object2;

struct Object
{
    void* m_itemArray_m_ptr;
    void* m_itemArray_m_deleter;
    void* m10;
    void* m18;
};

struct Object2
{
    void* m_itemArray_m_ptr;
    void* m_itemArray_m_deleter;
    void* m_pageInfo_m_startRow;
    void* m18;
};

Object2* bnet_VCCS_Catalog_ListItemsResult_operator_assign(Object2* apArg1, Object* apArg2)
{
    void* value = apArg1->m_itemArray_m_deleter;
    apArg1->m_itemArray_m_deleter = apArg2->m_itemArray_m_deleter;
    void* value2 = apArg2->m_itemArray_m_ptr;
    apArg2->m_itemArray_m_deleter = value;
    void* value3 = apArg1->m_itemArray_m_ptr;
    apArg1->m_itemArray_m_ptr = value2;
    void* deleter = apArg2->m_itemArray_m_deleter;
    apArg2->m_itemArray_m_ptr = value3;
    if (deleter != 0)
    {
        ((void (*)(void*, Object*, void*))deleter)(value3, apArg2, value);
    }
    (&apArg2->m_itemArray_m_ptr)[0] = 0;
    apArg1->m_pageInfo_m_startRow = apArg2->m10;
    apArg1->m18 = apArg2->m18;
    return apArg1;
}
