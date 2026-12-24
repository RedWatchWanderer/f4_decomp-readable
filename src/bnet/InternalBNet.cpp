// Functions of bnet/InternalBNet in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <assert.h>
#include <intrin.h>
#include <type_traits>
#include <atomic>
#include <memory>
#include <chrono>
#include <vector>
#include <algorithm>
#include <cstring>
#include <stdexcept>
#include <bitset>

// @f4 0x1425afa20
namespace ns_bnet_InternalBNet_dtor {
extern "C" {
extern const unsigned char bnet_IProducerConsumerQueue_bnet_UniquePtr_bnet_Job_vftable[];
typedef void (*ReleaseFn)(void*);
extern ReleaseFn bnet_impl_detail_ToValue_ctor_helper_address;
void bnet_detail_Composite_dtor(void*);
}

namespace bnet_ProducerConsumerQueue_QueueInternal_ThreadSafe_dtor_Slot {
struct Slot {
    unsigned char data[0x40];
    ~Slot();
};
}

struct CompositeBase {
    unsigned char pad[0xe8];
    ~CompositeBase() { bnet_detail_Composite_dtor(this); }
};

struct QueueVft {
    const unsigned char* vftable;
    ~QueueVft() { vftable = bnet_IProducerConsumerQueue_bnet_UniquePtr_bnet_Job_vftable; }
};

struct QueueBody : QueueVft {
    unsigned __int64 unk08;
    bnet_ProducerConsumerQueue_QueueInternal_ThreadSafe_dtor_Slot::Slot jobs[2];
    ~QueueBody() {}
};

struct UserQueueT : CompositeBase {
    QueueBody queue;
    ~UserQueueT() {}
};

struct SmartRef {
    void* ptr;
    void* unk08;
    void* unk10;
    ~SmartRef()
    {
        if (ptr) {
            bnet_impl_detail_ToValue_ctor_helper_address(ptr);
            ptr = 0;
            unk08 = 0;
            unk10 = 0;
        }
    }
};

namespace CryptLibrary_Hasher_160_dtor_Base {
struct HasherBase {
    ~HasherBase();
};
}

struct HasherT : CryptLibrary_Hasher_160_dtor_Base::HasherBase {
    unsigned char unk00[0x20];
    SmartRef ptr;
    unsigned char unk38[0x1400];
};

namespace bnet_Thread_dtor_Thread {
struct ThreadT {
    unsigned char unk00[0x660];
    ~ThreadT();
};
}

namespace bnet_Network_dtor_Network {
struct NetworkT {
    ~NetworkT();
};
}

namespace bnet {
struct InternalBNet : bnet_Network_dtor_Network::NetworkT {
    unsigned char unk00000[0x1a950];
    UserQueueT queueA;
    bnet_Thread_dtor_Thread::ThreadT thread;
    SmartRef handleA;
    unsigned char gapA[0x10];
    SmartRef handleB;
    unsigned char gapB[0x50];
    HasherT hasher;
    UserQueueT queueB;
    unsigned char gapC[0x8];
    SmartRef handleC;
    unsigned char gapD[0x50];
    SmartRef handleD;
    ~InternalBNet();
};
}

// src: PDB 1.10.155
bnet::InternalBNet::~InternalBNet()
{
}
}   // namespace ns_bnet_InternalBNet_dtor

// @f4 0x1425b02e0
namespace ns_bnet_InternalBNet_GetLanguage {
struct Object {
    uint8_t pad0[0x1b120];
    long value;
};

long bnet_InternalBNet_GetLanguage(Object* obj)
{
    return _InterlockedOr(&obj->value, 0);
}
}   // namespace ns_bnet_InternalBNet_GetLanguage

// @f4 0x1425b0320
namespace ns_bnet_InternalBNet_GetNetwork {
void* bnet_InternalBNet_GetNetwork(void* value)
{
    return value;
}
}   // namespace ns_bnet_InternalBNet_GetNetwork

// @f4 0x1425de030
namespace ns_bnet_InternalBNet_GetPlatform {
struct Obj {
    char m_pad_0x0[0x1c7d0];
    int m_value;
};

int bnet_InternalBNet_GetPlatform(Obj* self) { return self->m_value; }
}   // namespace ns_bnet_InternalBNet_GetPlatform

// @f4 0x1425df950
namespace ns_bnet_InternalBNet_GetProduct {
struct Obj { char m_pad[1]; };
Obj* bnet_InternalBNet_GetProduct(Obj* self) { return (Obj*)((char*)self + 0x1aae8); }
}   // namespace ns_bnet_InternalBNet_GetProduct

// @f4 0x1425fa2a0
namespace ns_bnet_InternalBNet_AddUser {
struct bnet_InternalBNet_AddUser_Owner;

struct bnet_InternalBNet_AddUser_Table
{
    void bnet_UserProcessorCollection_AddUser(void* key, bnet_InternalBNet_AddUser_Owner** owner);
};

// Reasoned: registers this object in its table under the key.
struct bnet_InternalBNet_AddUser_Owner
{
    void bnet_InternalBNet_AddUser(void* key);

    uint8_t             unk00000[0x1a950];
    bnet_InternalBNet_AddUser_Table table; // 0x1a950
};

void bnet_InternalBNet_AddUser_Owner::bnet_InternalBNet_AddUser(void* key)
{
    bnet_InternalBNet_AddUser_Owner* self = this;
    table.bnet_UserProcessorCollection_AddUser(key, &self);
}
}   // namespace ns_bnet_InternalBNet_AddUser

// @f4 0x1425faa90
namespace ns_bnet_InternalBNet_ClearUserBUID {
extern char string_2;

struct StreamCursor
{
    void* unk00;
    void* unk08;
    void* unk10;
    uint64_t unk18;
    uint8_t unk20;
};

struct StreamHolder
{
    uint8_t unk00[0x1c7d8];
    StreamCursor cursor;
};

int bnet_impl_StringUtil_AsciiCaseCompare_char_char(void* buffer);
uint64_t bnet_impl_StringUtil_CodePointLength_char(char* name);
void bnet_impl_detail_FixedString_Append_3(StreamCursor* cursor, char* name, uint64_t value);

void bnet_InternalBNet_ClearUserBUID(StreamHolder* holder)
{
    StreamCursor* cursor = &holder->cursor;
    void* source = cursor->unk00;
    if (cursor->unk10 == source)
    {
        source = &cursor->unk20;
    }

    if (bnet_impl_StringUtil_AsciiCaseCompare_char_char(source) != 0)
    {
        return;
    }

    uint8_t* flag = &cursor->unk20;
    cursor->unk18 = 0;
    *flag = 0;
    cursor->unk08 = cursor->unk00;

    char* name = &string_2;
    uint64_t hash = bnet_impl_StringUtil_CodePointLength_char(name);
    bnet_impl_detail_FixedString_Append_3(cursor, name, hash);
}
}   // namespace ns_bnet_InternalBNet_ClearUserBUID

// @f4 0x1425fada0
namespace ns_bnet_InternalBNet_GetHeartbeatInterval {
extern int64_t bnet_InternalBNet_GetHeartbeatInterval_data;

struct bnet_InternalBNet_GetHeartbeatInterval_Seconds
{
    bnet_InternalBNet_GetHeartbeatInterval_Seconds() {}
    bnet_InternalBNet_GetHeartbeatInterval_Seconds(const bnet_InternalBNet_GetHeartbeatInterval_Seconds& o) : value(o.value) {}
    double value;
};

// Reasoned: the elapsed time in seconds (milliseconds / 1000).
struct bnet_InternalBNet_GetHeartbeatInterval_Clock
{
    bnet_InternalBNet_GetHeartbeatInterval_Seconds bnet_InternalBNet_GetHeartbeatInterval() const;
};

bnet_InternalBNet_GetHeartbeatInterval_Seconds bnet_InternalBNet_GetHeartbeatInterval_Clock::bnet_InternalBNet_GetHeartbeatInterval() const
{
    int64_t perSecond = 1000;
    bnet_InternalBNet_GetHeartbeatInterval_Seconds s;
    s.value = (double)bnet_InternalBNet_GetHeartbeatInterval_data / (double)perSecond;
    return s;
}
}   // namespace ns_bnet_InternalBNet_GetHeartbeatInterval

// @f4 0x14264bae0
namespace ns_bnet_InternalBNet_GetBeamKey {
// src: reasoned name
struct Item {
    char unknown000[1];
};

// Two item pointers and inline storage.  src: reasoned name
struct Slots {
    char unknown000[0x1b150];
    Item* first;
    char unknown1b158[0x8];
    Item* other;
    char unknown1b168[0x8];
    Item storage;

    Item* bnet_InternalBNet_GetBeamKey();
};

// The first item, or the inline storage when both pointers agree.
Item* Slots::bnet_InternalBNet_GetBeamKey()
{
    return other != first ? first : &storage;
}
}   // namespace ns_bnet_InternalBNet_GetBeamKey

// @f4 0x14264bb40
namespace ns_bnet_InternalBNet_GetCountry {
struct Obj {
    char m_pad_0x0[0x1b124];
    int m_value;
};

int bnet_InternalBNet_GetCountry(Obj* self) { return self->m_value; }
}   // namespace ns_bnet_InternalBNet_GetCountry

// @f4 0x14264bb80
namespace ns_bnet_InternalBNet_GetDefaultLegalDocumentFormat {
// src: reasoned name
struct Item {
    char unknown000[1];
};

// Two item pointers and inline storage.  src: reasoned name
struct Slots {
    char unknown000[0x1b128];
    Item* first;
    char unknown1b130[0x8];
    Item* other;
    char unknown1b140[0x8];
    Item storage;

    Item* bnet_InternalBNet_GetDefaultLegalDocumentFormat();
};

// The first item, or the inline storage when both pointers agree.
Item* Slots::bnet_InternalBNet_GetDefaultLegalDocumentFormat()
{
    return other != first ? first : &storage;
}
}   // namespace ns_bnet_InternalBNet_GetDefaultLegalDocumentFormat

// @f4 0x14264bbc0
namespace ns_bnet_InternalBNet_GetFingerprint {
struct Object;

struct Object
{
    uint8_t pad0[0x1b1b8];
    unsigned char m1b1b8; // +0x1b1b8
};

void bnet_Fingerprint_c_str(void*);

void bnet_InternalBNet_GetFingerprint(Object* apArg1)
{
    bnet_Fingerprint_c_str(&apArg1->m1b1b8);
}
}   // namespace ns_bnet_InternalBNet_GetFingerprint

// @f4 0x14264bc30
namespace ns_bnet_InternalBNet_GetPlatformOptions {
struct Obj { char m_pad[1]; };
Obj* bnet_InternalBNet_GetPlatformOptions(Obj* self) { return (Obj*)((char*)self + 0x1c5ec); }
}   // namespace ns_bnet_InternalBNet_GetPlatformOptions

// @f4 0x14264bc80
namespace ns_bnet_InternalBNet_GetSuspendTimePoint {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x1c7b8];
	unsigned __int64 u1c7b8;
};

struct Arg1
{
	unsigned __int64 u0;
};

Arg1* bnet_InternalBNet_GetSuspendTimePoint(Object* apThis, Arg1* apArg1)
{
	apArg1->u0 = apThis->u1c7b8;
	return apArg1;
}
}   // namespace ns_bnet_InternalBNet_GetSuspendTimePoint

// @f4 0x14264bca0
namespace ns_bnet_InternalBNet_GetUserQueue {
struct Obj { char m_pad[1]; };
Obj* bnet_InternalBNet_GetUserQueue(Obj* self) { return (Obj*)((char*)self + 0x1a950); }
}   // namespace ns_bnet_InternalBNet_GetUserQueue

// @f4 0x14264bd40
namespace ns_bnet_InternalBNet_HasDefaultLegalDocumentFormat {
// src: REASONED compares the selected unsigned field with zero.
bool IsQwordAt1B140Positive(const uint64_t* fields) {
    return fields[13864] > 0;
}
}   // namespace ns_bnet_InternalBNet_HasDefaultLegalDocumentFormat

// @f4 0x14264bdb0
namespace ns_bnet_InternalBNet_IsSystemActive {
struct Object
{
    bool bnet_InternalBNet_IsSystemActive(int position) const;

    uint8_t        unk00[0x1a948];
    std::bitset<20> flags; // 0x1a948
};

// Tests one of the object's 20 flags (throws out_of_range past the end).
bool Object::bnet_InternalBNet_IsSystemActive(int position) const
{
    return flags.test(position);
}
}   // namespace ns_bnet_InternalBNet_IsSystemActive
