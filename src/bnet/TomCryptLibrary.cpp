// Functions of bnet/TomCryptLibrary in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <windows.h>
#include <assert.h>
#include <atomic>
#include <new>

// @f4 0x1425fbaf0
namespace ns_bnet_TomCryptLibrary_IndexSha1 {
// mov eax, dword ptr [rip -> bnet_TomCryptLibrary_s_indexSha1]. // src: reasoned name

extern "C" { extern int bnet_TomCryptLibrary_s_indexSha1; }

int bnet_TomCryptLibrary_IndexSha1(void)
{
    return bnet_TomCryptLibrary_s_indexSha1;
}
}   // namespace ns_bnet_TomCryptLibrary_IndexSha1

// @f4 0x1425fbb00
namespace ns_bnet_TomCryptLibrary_Initialize {
extern int bnet_TomCryptLibrary_s_indexSha1;
extern unsigned char sha1_desc[];
int register_hash(void*);

void bnet_TomCryptLibrary_Initialize()
{
    bnet_TomCryptLibrary_s_indexSha1 = register_hash(sha1_desc);
}
}   // namespace ns_bnet_TomCryptLibrary_Initialize

// @f4 0x1425fbb20
namespace ns_bnet_TomCryptLibrary_Terminate {
// Does nothing (an empty override or callback).
void bnet_TomCryptLibrary_Terminate()
{
}
}   // namespace ns_bnet_TomCryptLibrary_Terminate
