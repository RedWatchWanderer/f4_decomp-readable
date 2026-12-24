// Functions of bnet/Array in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include <atomic>
#include <vector>

// @f4 0x1425f0590
namespace ns_bnet_impl_Array_ctor_u_int64_bnet_Network_NetworkLoopArrayAllocator {
class Base_bnet_ConnectionInfo_ctor_bnet_ConnectionInfo
{
public:
    Base_bnet_ConnectionInfo_ctor_bnet_ConnectionInfo(const Base_bnet_ConnectionInfo_ctor_bnet_ConnectionInfo& other);
    ~Base_bnet_ConnectionInfo_ctor_bnet_ConnectionInfo();
    char pad[0xd028];
};

struct Header : Base_bnet_ConnectionInfo_ctor_bnet_ConnectionInfo
{
    uint32_t a;         // 0xd028
    uint32_t b;         // 0xd02c
    uint64_t c;         // 0xd030
    uint64_t d;         // 0xd038
    uint64_t e;         // 0xd040
};

class Object : public Header
{
public:
    Object(void* owner, const Object& other);

    void* owner;        // 0xd048
    void* handle;       // 0xd050
};

void* bnet_Network_NetworkLoopArrayAllocator_NewArray(Object* self, void* owner);

Object::Object(void* o, const Object& other)
    : Header(other), owner(o)
{
    handle = bnet_Network_NetworkLoopArrayAllocator_NewArray(this, o);
}
}   // namespace ns_bnet_impl_Array_ctor_u_int64_bnet_Network_NetworkLoopArrayAllocator

// @f4 0x1425f0630
namespace ns_bnet_impl_Array_ctor_u_int64_bnet_Network_ThreadContainer_ThreadAllocator {
extern void* bnet_Network_ThreadContainer_ThreadAllocator_NewArray(void*,void*);
extern "C" void bnet_Network_ThreadContainer_ThreadOptions_ctor_bnet_Network_ThreadContainer_ThreadOptions(void*,const void*);
struct MemberStore {  unsigned __int64 field00; unsigned __int64 field08; unsigned __int64 field10; unsigned __int64 field18; unsigned __int64 field20; unsigned __int64 field28; unsigned __int64 field30; unsigned __int64 field38; unsigned __int64 field40; unsigned __int64 field48; unsigned __int64 field50; unsigned __int64 field58; unsigned __int64 field60; unsigned __int64 field68; ~MemberStore(); };
struct EntryBase { unsigned __int64 field00,field08; MemberStore member; unsigned __int64 field80;
    EntryBase(const EntryBase& other) : field00(other.field00), field08(other.field08)
    {
        bnet_Network_ThreadContainer_ThreadOptions_ctor_bnet_Network_ThreadContainer_ThreadOptions(&member, &other.member);
        field80 = other.field80;
    }
    ~EntryBase();
};
class bnet_impl_Array_ctor_u_int64_bnet_Network_ThreadContainer_ThreadAllocator : public EntryBase { public: void* owner; void* field90;
    bnet_impl_Array_ctor_u_int64_bnet_Network_ThreadContainer_ThreadAllocator(void* owner, const bnet_impl_Array_ctor_u_int64_bnet_Network_ThreadContainer_ThreadAllocator& other);
};
bnet_impl_Array_ctor_u_int64_bnet_Network_ThreadContainer_ThreadAllocator::bnet_impl_Array_ctor_u_int64_bnet_Network_ThreadContainer_ThreadAllocator(void* sourceOwner, const bnet_impl_Array_ctor_u_int64_bnet_Network_ThreadContainer_ThreadAllocator& other) : EntryBase(other), owner(sourceOwner)
{
    field90 = bnet_Network_ThreadContainer_ThreadAllocator_NewArray(this, sourceOwner);
}
}   // namespace ns_bnet_impl_Array_ctor_u_int64_bnet_Network_ThreadContainer_ThreadAllocator

// @f4 0x1425f1bc0
namespace ns_bnet_impl_Array_dtor {
struct NetworkLoop {
    virtual ~NetworkLoop();
    char m_pad[0xa60];
};

void bnet_ConnectionInfo_Server_dtor();
void eh_vector_destructor_iterator(void*, int, int, void (*)());

extern void (*bnet_impl_detail_ToValue_ctor_helper_address)(void*);

struct NetworkLoopArray {
    char m_storage[0xd048];
    unsigned __int64 m_count;
    NetworkLoop* m_ptr;
    ~NetworkLoopArray()
    {
        eh_vector_destructor_iterator(this, 0xa68, 0x14, bnet_ConnectionInfo_Server_dtor);
    }
};

void bnet_impl_Array_dtor(NetworkLoopArray self)
{
    NetworkLoop* base = self.m_ptr;
    if (base != 0) {
        unsigned __int64 n = self.m_count;
        if (n != 0) {
            NetworkLoop* p = base;
            do {
                if (p != 0)
                    p->~NetworkLoop();
                p = (NetworkLoop*)((char*)p + 0xd590);
            } while (--n != 0);
        }
        bnet_impl_detail_ToValue_ctor_helper_address(base);
    }
    self.m_ptr = 0;
    self.m_count = 0;
}
}   // namespace ns_bnet_impl_Array_dtor

// @f4 0x1425f1c60
namespace ns_bnet_impl_Array_dtor_2 {
extern void (*bnet_impl_detail_ToValue_ctor_helper_address)(void*);

struct Elem_bnet_Thread_dtor
{
    char bytes[0x20];
    ~Elem_bnet_Thread_dtor();
};

struct Base_bnet_Network_ThreadContainer_ThreadOptions_dtor
{
    char bytes[0x78];
    ~Base_bnet_Network_ThreadContainer_ThreadOptions_dtor();
};

struct EntryBase
{
    char pad00[0x10];
    Base_bnet_Network_ThreadContainer_ThreadOptions_dtor base;        // 0x10
    ~EntryBase() {}
};

struct Holder : EntryBase
{
    uint64_t count;                 // 0x88
    Elem_bnet_Thread_dtor* items;      // 0x90

    ~Holder();
};

Holder::~Holder()
{
    Elem_bnet_Thread_dtor* p = items;
    if (p)
    {
        uint64_t n = count;
        if (n)
        {
            Elem_bnet_Thread_dtor* it = p;
            do
            {
                if (it)
                    it->~Elem_bnet_Thread_dtor();
                ++it;
                --n;
            } while (n);
        }
        bnet_impl_detail_ToValue_ctor_helper_address(p);
    }
    items = 0;
    count = 0;
}
}   // namespace ns_bnet_impl_Array_dtor_2
