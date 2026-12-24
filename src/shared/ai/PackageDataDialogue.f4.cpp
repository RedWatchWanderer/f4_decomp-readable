// Functions of shared/ai/PackageDataDialogue in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "TESForm.h"
#include <stddef.h>

// @f4 0x140722c00
namespace ns_TESDialoguePackageData_LoadGame {
struct Buffer{void BGSLoadGameBuffer_LoadDataEndian(void*,unsigned,unsigned);void BGSLoadGameBuffer_LoadFormID(unsigned*);};
class TESTopic:public TESForm{};TESForm* TESForm_GetFormByNumericID(unsigned);
extern int MemoryManager_Instance_uiinitFence;struct Allocator{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);};extern Allocator MemoryManager_Instance_cbuffer;
struct Part_PackageLocation_ctor_void{char data[32];Part_PackageLocation_ctor_void();void PackageLocation_LoadGame(Buffer*);static void* operator new(size_t n){if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);return MemoryManager_Instance_cbuffer.MemoryManager_Allocate(n,0,false);}};
struct Object{void* p0;unsigned f8,fc;TESTopic* topic;Part_PackageLocation_ctor_void* part;unsigned char f20,f21,f22,f23;unsigned f24;unsigned char f28;unsigned f2c;void TESDialoguePackageData_LoadGame(Buffer*);};
void Object::TESDialoguePackageData_LoadGame(Buffer* b){b->BGSLoadGameBuffer_LoadDataEndian(&f8,4,4);b->BGSLoadGameBuffer_LoadDataEndian(&f20,1,1);b->BGSLoadGameBuffer_LoadDataEndian(&f21,1,1);b->BGSLoadGameBuffer_LoadDataEndian(&f22,1,1);b->BGSLoadGameBuffer_LoadDataEndian(&f24,4,4);b->BGSLoadGameBuffer_LoadDataEndian(&f28,1,1);b->BGSLoadGameBuffer_LoadDataEndian(&f2c,4,4);unsigned id=0;b->BGSLoadGameBuffer_LoadFormID(&id);topic=dynamic_cast<TESTopic*>(TESForm_GetFormByNumericID(id));bool present=false;b->BGSLoadGameBuffer_LoadDataEndian(&present,1,1);if(present){part=new Part_PackageLocation_ctor_void;part->PackageLocation_LoadGame(b);}}
}   // namespace ns_TESDialoguePackageData_LoadGame
