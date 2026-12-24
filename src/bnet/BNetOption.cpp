// Functions of bnet/BNetOption in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <bitset>
#include <new>
#include <memory>
#include <assert.h>
#include <intrin.h>
#include <type_traits>
#include <algorithm>
#include <cstring>

// @f4 0x1425ae1f0
namespace ns_bnet_BNetOption_ctor {
namespace bnet_Allocator_ctor_bnet_Allocator { struct Base { Base(uint64_t,uint64_t,uint32_t); }; }
struct Held {
    uint64_t value;
    Held() : value(0) {}
};
// Two slots that are emptied when the client goes away.
struct UserSlot
{
    UserSlot() : p(0) {}
    ~UserSlot() { p = 0; }
    void* p;
    char text[0x100];
};
struct HeaderSlot
{
    HeaderSlot() : p(0) {}
    ~HeaderSlot() { p = 0; }
    void* p;
    char text[0x80];
};
struct OptionalTimeout
{
    OptionalTimeout(const __int64& aValue) : hasValue(true) { value = aValue; }
    ~OptionalTimeout() { if (hasValue) hasValue = false; }
    __int64 value;
    bool hasValue;
};
struct Object : bnet_Allocator_ctor_bnet_Allocator::Base {
    uint64_t unk00; uint64_t unk08; Held unk10; uint64_t unk18;
    uint32_t unk20; uint32_t unk24; void (*unk28)(); uint32_t unk30; uint32_t unk34;
    UserSlot unk38; HeaderSlot unk140;
    uint32_t unk1c8; uint16_t unk1cc; uint8_t unk1ce[0xa]; uint64_t unk1d8;
    uint8_t unk1e0; uint8_t unk1e1[0xf]; uint8_t unk1f0; uint8_t unk1f1[0x7];
    OptionalTimeout unk1f8; uint32_t unk208;
    uint8_t unk20c[0xc]; uint64_t unk218; uint8_t unk220; uint8_t unk221[0x10f];
    uint64_t unk330; uint64_t unk338; uint64_t unk340; uint64_t unk348; uint32_t unk350;

    Object(uint64_t a2, uint64_t a3, uint32_t a4, uint8_t a5);
};
extern __int64 bnet_BNetOption_ctor_data;
void bnet_DefaultAssertHandler();
uint32_t bnet_GetDefaultPlatform();
void bnet_BNetOption_UpdateArraySizes(void* self);

Object::Object(uint64_t a2, uint64_t a3, uint32_t a4, uint8_t a5) : bnet_Allocator_ctor_bnet_Allocator::Base(a2,a3,a4),
      unk18(a3), unk20(2), unk28(bnet_DefaultAssertHandler), unk30(a4), unk1c8(10), unk1cc(0), unk1d8(0),
      unk1f8((unk1e0 = 0, unk1f0 = a5, bnet_BNetOption_ctor_data)), unk208(226), unk218(0)
{
    unk220 = 0;
    unk330 = 0;
    unk338 = 0;
    unk340 = 0;
    unk348 = 0;
    unk350 = bnet_GetDefaultPlatform();
    bnet_BNetOption_UpdateArraySizes(this);
    unk10.value = 0;
}
}   // namespace ns_bnet_BNetOption_ctor

// @f4 0x1425ae2f0
namespace ns_bnet_BNetOption_ctor_void {
// src: reasoned. A bnet client-settings object: logging callback/level, a 30 s timeout read from a global default,
// and a few buffers, set up by its constructor; no name is known, so the class keeps its FUN_ address.
// Field names other than the logging callback and the timeout are guesses from their initial values.

// The base part's constructor and destructor (not yet named).
void bnet_Allocator_ctor_void(void* apThis);

// The owned request handle; released by its destructor.
struct RequestHandle
{
    RequestHandle() : p(0) {}

    void* p;
};

// Logging callback (prints "(%s, line %d ) %s : %s").
void bnet_DefaultAssertHandler(const char* apFile, int aLine, const char* apFunc, const char* apMessage);

int bnet_GetDefaultPlatform();                    // returns the default protocol version
extern __int64 bnet_BNetOption_ctor_data;           // default timeout (ms)

struct ClientBase
{
    ClientBase() { bnet_Allocator_ctor_void(this); }

    void* pImpl;      // 00
    void* pOwner;     // 08
};

// Two slots that are emptied when the client goes away.
struct UserSlot
{
    UserSlot() : p(0) {}
    ~UserSlot() { p = 0; }
    void* p;
    char text[0x100];
};
struct HeaderSlot
{
    HeaderSlot() : p(0) {}
    ~HeaderSlot() { p = 0; }
    void* p;
    char text[0x80];
};
struct OptionalTimeout
{
    OptionalTimeout(const __int64& aValue) : hasValue(true) { value = aValue; }
    ~OptionalTimeout() { if (hasValue) hasValue = false; }
    __int64 value;
    bool hasValue;
};
class bnet_BNetOption_ctor_void_Client : public ClientBase
{
public:
    bnet_BNetOption_ctor_void_Client();
    void bnet_BNetOption_UpdateArraySizes();   // resets the connection state

    RequestHandle request;                      // 010
    void* pResponse;                                      // 018
    int logTarget;                                        // 020
    void (*pLogCallback)(const char*, int, const char*, const char*);   // 028
    int logLevel;                                         // 030
    UserSlot url;                               // 038
    HeaderSlot host;                            // 140
    int maxRedirects;                                     // 1c8
    short port;                                           // 1cc
    char unknown1ce[0x1d8 - 0x1ce];
    void* pProxy;                                         // 1d8
    char proxyName[0x10];                                 // 1e0
    char proxyUser[0x8];                                  // 1f0
    OptionalTimeout timeout;                    // 1f8
    int bufferSize;                                       // 208
    char unknown20c[0x218 - 0x20c];
    void* pCertificate;                                   // 218
    char certificatePath[0x330 - 0x220];                  // 220
    void* pCallbacks[4];                                  // 330
    int protocolVersion;                                  // 350
};

// src: reasoned 0x1425ae2f0
bnet_BNetOption_ctor_void_Client::bnet_BNetOption_ctor_void_Client()
    : pResponse(0), logTarget(2), pLogCallback(bnet_DefaultAssertHandler), logLevel(4), maxRedirects(10), port(0), pProxy(0),
      timeout((proxyName[0] = 0, proxyUser[0] = 0, bnet_BNetOption_ctor_data)), bufferSize(0xe2), pCertificate(0)
{
    certificatePath[0] = 0;
    pCallbacks[0] = 0;
    pCallbacks[1] = 0;
    pCallbacks[2] = 0;
    pCallbacks[3] = 0;
    protocolVersion = bnet_GetDefaultPlatform();
    bnet_BNetOption_UpdateArraySizes();
    request.p = 0;
}
}   // namespace ns_bnet_BNetOption_ctor_void

// @f4 0x1425ae510
namespace ns_bnet_BNetOption_IsAnySystemEnabled {
// src: bitset<20> scan; reports whether any flag bit is set.
struct FlagSet20 {
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0C;
    unsigned int unk10;
    std::bitset<20> flags;

    bool bnet_BNetOption_IsAnySystemEnabled();
};

bool FlagSet20::bnet_BNetOption_IsAnySystemEnabled()
{
    bool found = false;
    for (int i = 0; !found && i < 20; ++i)
        found = flags.test(i);
    return found;
}
}   // namespace ns_bnet_BNetOption_IsAnySystemEnabled

// @f4 0x1425ae590
namespace ns_bnet_BNetOption_IsSystemEnabled {
struct Object
{
    bool bnet_BNetOption_IsSystemEnabled(int position) const;

    uint8_t        unk00[0x14];
    std::bitset<20> flags; // 0x14
};

// Tests one of the object's 20 flags (throws out_of_range past the end).
bool Object::bnet_BNetOption_IsSystemEnabled(int position) const
{
    return flags.test(position);
}
}   // namespace ns_bnet_BNetOption_IsSystemEnabled

// @f4 0x1425ae610
namespace ns_bnet_BNetOption_SetJobThreadCount {
struct InlineBufferPair {
    uint64_t state00;
    uint64_t state08;
    uint64_t state10;
    uint64_t state18;
    uint64_t state20;
    uint64_t state28;
    uint32_t requestedCount;
};

void bnet_BNetOption_UpdateArraySizes(InlineBufferPair* buffers);

InlineBufferPair* bnet_BNetOption_SetJobThreadCount(InlineBufferPair* buffers, uint32_t count)
{
    buffers->requestedCount = count;
    bnet_BNetOption_UpdateArraySizes(buffers);
    return buffers;
}
}   // namespace ns_bnet_BNetOption_SetJobThreadCount

// @f4 0x1425ae640
namespace ns_bnet_BNetOption_SetSystemEnabled {
struct BitsetOwner;

struct FlagBitset : std::bitset<20> {
    std::bitset<20>::reference std_bitset_20_operator_index(size_t aPos);
};

extern void bnet_BNetOption_UpdateSystemDependencies(BitsetOwner* apOwner, int aIndex);

struct BitsetOwner {
    uint64_t unk00;
    uint64_t unk08;
    FlagBitset m_bits;
    std::bitset<20> m_savedBits;

    BitsetOwner* bnet_BNetOption_SetSystemEnabled(int aIndex, bool abValue);
};

BitsetOwner* BitsetOwner::bnet_BNetOption_SetSystemEnabled(int aIndex, bool abValue) {
    m_bits.set(static_cast<size_t>(aIndex), abValue);
    m_savedBits.reset();
    m_savedBits = m_bits;
    for (size_t i = 0; i < 20; ++i) {
        if (m_bits.std_bitset_20_operator_index(i)) {
            bnet_BNetOption_UpdateSystemDependencies(this, static_cast<int>(i));
        }
    }
    return this;
}
}   // namespace ns_bnet_BNetOption_SetSystemEnabled

// @f4 0x1425ae720
namespace ns_bnet_BNetOption_UpdateArraySizes {
extern uint64_t bnet_BNetOption_THREAD_DEFAULT_AFFINITY;
extern uint32_t bnet_BNetOption_THREAD_DEFAULT_PRIORITY;

// Element types whose default constructor copies a global default value.
struct Element8
{
    uint64_t uiValue;
    Element8() : uiValue(bnet_BNetOption_THREAD_DEFAULT_AFFINITY) {}
};

struct Element4
{
    uint32_t uiValue;
    Element4() : uiValue(bnet_BNetOption_THREAD_DEFAULT_PRIORITY) {}
};

// Fixed-capacity array: a size followed by inline storage for N elements.
template <class T, size_t N>
struct FixedArray
{
    size_t uiSize;
    T data[N];

    // Grows by default-constructing the new elements (only up to the capacity), or shrinks by lowering the size.
    void Resize(size_t auiNewSize)
    {
        if (auiNewSize > uiSize)
        {
            if (auiNewSize <= N)
            {
                for (size_t i = uiSize; i < auiNewSize; ++i)
                    new (&data[i]) T;
                uiSize = auiNewSize;
            }
        }
        else
        {
            uiSize = auiNewSize;
        }
    }
};

struct Table
{
    uint8_t unk00[0x30];
    uint32_t uiCount;                                     // 30
    FixedArray<Element8, 32> kArray8; // 38
    FixedArray<Element4, 32> kArray4; // 140

    void ResizeArraysToCount();
};

// src: reasoned name (resizes both fixed arrays to the shared count at +0x30)
void Table::ResizeArraysToCount()
{
    kArray8.Resize(uiCount);
    kArray4.Resize(uiCount);
}
}   // namespace ns_bnet_BNetOption_UpdateArraySizes

// @f4 0x1425ae7c0
namespace ns_bnet_BNetOption_UpdateSystemDependencies {
std::bitset<20> bnet_GetDependencies();

// stand-in for the std::bitset<20> whose operator[] was not inlined
struct FlagBits : public std::bitset<20> {
    reference std_bitset_20_operator_index(size_t pos);
};

struct Target {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    FlagBits bits;

    void bnet_BNetOption_UpdateSystemDependencies(uint32_t index);
};

void Target::bnet_BNetOption_UpdateSystemDependencies(uint32_t)
{
    std::bitset<20> newBits = bnet_GetDependencies();
    if (newBits.any()) {
        for (size_t i = 0; i < 20; ++i) {
            if (newBits.test(i) && !bits.std_bitset_20_operator_index(i))
                bnet_BNetOption_UpdateSystemDependencies((uint32_t)i);
        }
        bits |= newBits;
    }
}
}   // namespace ns_bnet_BNetOption_UpdateSystemDependencies

// @f4 0x1425b0300
namespace ns_bnet_BNetOption_GetLogFct {
// A block whose third pointer slot sits at offset 0x18.
struct OwnedBlockC {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
};

// Returns the block's pointer field at 0x18.
void* bnet_BNetOption_GetLogFct(OwnedBlockC* self)
{
    return self->unk18;
}
}   // namespace ns_bnet_BNetOption_GetLogFct

// @f4 0x1425b0310
namespace ns_bnet_BNetOption_GetLogMinSeverity {
struct Record
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
};
int bnet_BNetOption_GetLogMinSeverity(const Record* record)
{
    return record->unk20;
}
}   // namespace ns_bnet_BNetOption_GetLogMinSeverity

// @f4 0x1425fadd0
namespace ns_bnet_BNetOption_GetPlatform {
struct Obj {
    char m_pad_0x0[0x350];
    int m_value;
};

int bnet_BNetOption_GetPlatform(Obj* self) { return self->m_value; }
}   // namespace ns_bnet_BNetOption_GetPlatform

// @f4 0x1425fae00
namespace ns_bnet_BNetOption_HasDefaultLegalDocumentFormat {
// bnet_BNetOption_HasDefaultLegalDocumentFormat: whether the 64-bit count at +0x1D8 is above zero.
// src: reasoned (name unknown)
struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t count;  // 1D8

    bool bnet_BNetOption_HasDefaultLegalDocumentFormat();
};

bool Object::bnet_BNetOption_HasDefaultLegalDocumentFormat()
{
    return count > 0;
}
}   // namespace ns_bnet_BNetOption_HasDefaultLegalDocumentFormat
