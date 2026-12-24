// Functions of bnet/Fingerprint in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x1426482a0
namespace ns_bnet_Fingerprint_ctor_void {
// bnet::Fingerprint  // src: PDB 1.10.155
struct Fingerprint;

void CryptLibrary_Hasher_160_ctor(Fingerprint* self);
void bnet_Fingerprint_retrieveDeviceInformation(Fingerprint* self);
void bnet_Fingerprint_retrieveMachineGuid(Fingerprint* self);
void bnet_Fingerprint_retrieveMacAddress(Fingerprint* self);
void CryptLibrary_Hasher_160_EndDataAndGetHashString(Fingerprint* self, char* text, uint32_t capacity);
uint64_t bnet_impl_StringUtil_CodePointLength_char(const char* text);
void bnet_impl_FixedWString_49_1_1_bnet_impl_StdAllocator_wchar_t_Set_char_u_int64(void* dest, const char* text, uint64_t length);

// The hash as text, empty until the hash is known.
struct HashText {
    volatile uint64_t value;
    volatile uint64_t field28;
    uint64_t field30;
    uint64_t field38;
    uint16_t field40;

    HashText()
    {
        value = 0;
        field28 = 0;
        field30 = 0;
        field38 = 0;
        field40 = 0;
        field28 = value;
    }
    ~HashText();
};

struct HasherBase {
    uint64_t value;
    HasherBase() { CryptLibrary_Hasher_160_ctor(reinterpret_cast<Fingerprint*>(this)); }
    ~HasherBase();
};

struct Fingerprint : HasherBase {
    uint64_t field08;
    uint64_t field10;
    uint8_t field18;
    HashText field20;

    Fingerprint();
};

Fingerprint::Fingerprint()
    : field08(0), field10(0), field18(0)
{
    char hash[48];


    bnet_Fingerprint_retrieveDeviceInformation(this);
    bnet_Fingerprint_retrieveMachineGuid(this);
    bnet_Fingerprint_retrieveMacAddress(this);

    CryptLibrary_Hasher_160_EndDataAndGetHashString(this, hash, 41);
    uint64_t length = bnet_impl_StringUtil_CodePointLength_char(hash);
    bnet_impl_FixedWString_49_1_1_bnet_impl_StdAllocator_wchar_t_Set_char_u_int64(&this->field20, hash, length + 1);
}
}   // namespace ns_bnet_Fingerprint_ctor_void

// @f4 0x142648e10
namespace ns_bnet_Fingerprint_closeSha {
extern uint64_t security_cookie;
extern uint64_t bnet_impl_StringUtil_CodePointLength_char(uint64_t);
extern void CryptLibrary_Hasher_160_EndDataAndGetHashString(uint64_t, uint64_t, uint64_t);
extern void bnet_impl_FixedWString_49_1_1_bnet_impl_StdAllocator_wchar_t_Set_char_u_int64(uint64_t, uint64_t, uint64_t);

void bnet_Fingerprint_closeSha(int64_t argument1)
{
  int64_t value1;
  uint8_t buffer68 [32];
  uint8_t buffer48 [48];
  uint64_t frame18;

  frame18 = security_cookie ^ (uint64_t)buffer68;
  CryptLibrary_Hasher_160_EndDataAndGetHashString((uint64_t)(argument1), (uint64_t)(buffer48), (uint64_t)(0x29));
  value1 = bnet_impl_StringUtil_CodePointLength_char((uint64_t)(buffer48));
  bnet_impl_FixedWString_49_1_1_bnet_impl_StdAllocator_wchar_t_Set_char_u_int64((uint64_t)(argument1 + 0x20), (uint64_t)(buffer48), (uint64_t)(value1 + 1));
  return;
}
}   // namespace ns_bnet_Fingerprint_closeSha
