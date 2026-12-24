// Functions of bsanimation/AnimationFileLookupSingleton in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <locale.h>
#include <windows.h>

// @f4 0x142ae0c80
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_AnimationFileLookupSingleton {
void atexit_BSResource_StreamerTraits_MaxKeyValue_AnimationFileLookupSingleton();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_AnimationFileLookupSingleton()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_AnimationFileLookupSingleton);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_AnimationFileLookupSingleton

// @f4 0x142ae0c90
namespace ns_init_EmptyAS {
extern unsigned char EmptyAS[];
extern unsigned char EmptyAS_iSize[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_EmptyAS();

void init_EmptyAS()
{
    BSTArrayHeapAllocator_ctor(EmptyAS);
    BSTArrayBase_ctor(EmptyAS_iSize);
    atexit_atonexit(atexit_EmptyAS);
}
}   // namespace ns_init_EmptyAS

// @f4 0x142ae0cc0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_AnimationFileLookupSingleton {
struct StaticObject;
extern StaticObject EmptyIdentifierSC_AnimationFileLookupSingleton;

void SubgraphIdentifier_ctor_u_int64(StaticObject* object, void* argument);

// Start-up initialiser: constructs a static object with a null argument.
void init_SubgraphDataUtils_EmptyIdentifierSC_AnimationFileLookupSingleton()
{
    SubgraphIdentifier_ctor_u_int64(&EmptyIdentifierSC_AnimationFileLookupSingleton, NULL);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_AnimationFileLookupSingleton

// @f4 0x142ae0cd0
namespace ns_init_ProjectFileInfoRootPathSC {
class BSFixedString;

extern BSFixedString ProjectFileInfoRootPathSC;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_ProjectFileInfoRootPathSC();
extern int atexit_atonexit(void (*cleanup)());

void init_ProjectFileInfoRootPathSC()
{
    BSFixedString_ctor_char(&ProjectFileInfoRootPathSC, "Meshes/AnimTextData/AnimationFileData/");
    atexit_atonexit(atexit_ProjectFileInfoRootPathSC);
}
}   // namespace ns_init_ProjectFileInfoRootPathSC
