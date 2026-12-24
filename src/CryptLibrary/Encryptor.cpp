// Functions of CryptLibrary/Encryptor in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <memory>
#include <new>
#include <utility>
#include <vector>

// @f4 0x142699350
namespace ns_CryptLibrary_Encryptor_CloseDecrypt {
void ctr_done_2();

int CryptLibrary_Encryptor_CloseDecrypt()
{
    ctr_done_2();
    return 0;
}
}   // namespace ns_CryptLibrary_Encryptor_CloseDecrypt

// @f4 0x142699520
namespace ns_CryptLibrary_Encryptor_StartDecrypt {
extern void* aes_desc;
extern void* string_2981;
void register_cipher(void*);
int find_cipher(void*);
int ctr_start_2(int, void*, void*, int, int, int, void*);
int CryptLibrary_Encryptor_StartDecrypt(void* a, size_t b, void* c, void* d)
{
    int b32 = static_cast<int>(b);
    register_cipher(&aes_desc);
    int type = find_cipher(&string_2981);
    return ctr_start_2(type, c, a, b32, 0, 0x1000, d) ? 2 : 0;
}
}   // namespace ns_CryptLibrary_Encryptor_StartDecrypt

// @f4 0x1426995a0
namespace ns_CryptLibrary_Encryptor_UpdateDecrypt {
int ctr_decrypt_2(void* a, void* b, int c, void* d);

int CryptLibrary_Encryptor_UpdateDecrypt(void* a, int c, void* d)
{
    return ctr_decrypt_2(a, a, c, d) != 0 ? 2 : 0;
}
}   // namespace ns_CryptLibrary_Encryptor_UpdateDecrypt
