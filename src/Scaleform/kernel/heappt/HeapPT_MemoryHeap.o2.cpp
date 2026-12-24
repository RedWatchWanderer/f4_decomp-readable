// Functions of Scaleform/kernel/heappt/HeapPT_MemoryHeap in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142121020
namespace ns_Scaleform_MemoryHeapPT_SetTracer {
class DebugText;

// src: RTTI (slot 67 of DebugText's vtable); the function's name is not known. It does nothing (an empty virtual function).
void Scaleform_MemoryHeapPT_SetTracer(DebugText* object)
{
}
}   // namespace ns_Scaleform_MemoryHeapPT_SetTracer

// @f4 0x142121030
namespace ns_Scaleform_MemoryHeapPT_VisitHeapSegments {
// src: Scaleform GFx 4.3.28, Src/Kernel/HeapPT/HeapPT_MemoryHeap.cpp, MemoryHeapPT::VisitHeapSegments
// src: PC_PDB_2019 0x142121030

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);

namespace Scaleform {

namespace Heap {
class SegVisitor;
}

namespace HeapPT {
class AllocEngine;
}

class MemoryHeapPT {
public:
    class Locker {
        void* pLock;
    public:
        Locker(void* lock) : pLock(lock) { EnterCriticalSection(pLock); }
        ~Locker() { LeaveCriticalSection(pLock); }
    };
    void VisitHeapSegments(Heap::SegVisitor* visitor) const;
};

}  // namespace Scaleform

extern "C" void Scaleform_HeapPT_AllocEngine_VisitSegments(void* engine, Scaleform::Heap::SegVisitor* visitor);

void Scaleform::MemoryHeapPT::VisitHeapSegments(Heap::SegVisitor* visitor) const
{
    Locker locker((void*)((const char*)this + 0x98));
    Scaleform_HeapPT_AllocEngine_VisitSegments(*(void**)((const char*)this + 0xc8), visitor);
}
}   // namespace ns_Scaleform_MemoryHeapPT_VisitHeapSegments

// @f4 0x142121080
namespace ns_Scaleform_MemoryHeapPT_VisitMem {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* section);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* section);

struct ScopedCS
{
    explicit ScopedCS(void* cs) throw() : section(cs) { EnterCriticalSection(section); }
    ~ScopedCS() throw() { LeaveCriticalSection(section); }
    void* section;
};

struct Target;
void Scaleform_HeapPT_AllocEngine_VisitMem(Target* target, void* a, uint32_t b) throw();

struct Owner
{
    char pad00[0x98];
    char lock[0x30];                // 0x98: CRITICAL_SECTION
    Target* target;       // 0xc8

    void Scaleform_MemoryHeapPT_VisitMem(void* a, uint32_t b);
};

void Owner::Scaleform_MemoryHeapPT_VisitMem(void* a, uint32_t b)
{
    ScopedCS guard(lock);
    Scaleform_HeapPT_AllocEngine_VisitMem(target, a, b);
}
}   // namespace ns_Scaleform_MemoryHeapPT_VisitMem

// @f4 0x1421210e0
namespace ns_Scaleform_MemoryHeapPT_VisitRootSegments {
extern void* Scaleform_HeapPT_GlobalRoot;
void Scaleform_HeapPT_HeapRoot_VisitSegments(void*);

void Scaleform_MemoryHeapPT_VisitRootSegments()
{
    Scaleform_HeapPT_HeapRoot_VisitSegments(Scaleform_HeapPT_GlobalRoot);
}
}   // namespace ns_Scaleform_MemoryHeapPT_VisitRootSegments

// @f4 0x1421210f0
namespace ns_Scaleform_MemoryHeapPT_allocMem_void_u_int64_u_int64_Scaleform_AllocInfo {
struct Object;

struct Object
{
	char pad00[0xc8];
	unsigned __int64 uc8;
};

void Scaleform_HeapPT_AllocEngine_Alloc_u_int64_u_int64(unsigned __int64, unsigned __int64, unsigned __int64);

void Scaleform_MemoryHeapPT_allocMem_void_u_int64_u_int64_Scaleform_AllocInfo(Object* apThis, void*, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	Scaleform_HeapPT_AllocEngine_Alloc_u_int64_u_int64(apThis->uc8, auiArg2, auiArg3);
}
}   // namespace ns_Scaleform_MemoryHeapPT_allocMem_void_u_int64_u_int64_Scaleform_AllocInfo

// @f4 0x142121110
namespace ns_Scaleform_MemoryHeapPT_allocMem_void_u_int64_Scaleform_AllocInfo {
struct Object;

struct Object
{
	char pad00[0xc8];
	unsigned __int64 uc8;
};

void Scaleform_HeapPT_AllocEngine_Alloc_u_int64(unsigned __int64, unsigned __int64);

void Scaleform_MemoryHeapPT_allocMem_void_u_int64_Scaleform_AllocInfo(Object* apThis, void*, unsigned __int64 auiArg2)
{
	Scaleform_HeapPT_AllocEngine_Alloc_u_int64(apThis->uc8, auiArg2);
}
}   // namespace ns_Scaleform_MemoryHeapPT_allocMem_void_u_int64_Scaleform_AllocInfo

// @f4 0x142121120
namespace ns_Scaleform_MemoryHeapPT_allocMem_u_int64_u_int64_Scaleform_AllocInfo {
struct Allocator;
void* Scaleform_HeapPT_AllocEngine_Alloc_u_int64_u_int64(Allocator* a_allocator, size_t a_size, size_t a_alignment);

struct AllocatorOwner
{
	void* Scaleform_MemoryHeapPT_allocMem_u_int64_u_int64_Scaleform_AllocInfo(size_t a_size, size_t a_alignment);

	void* unk000;  // 00
	void* unk008;  // 08
	void* unk010;  // 10
	void* unk018;  // 18
	void* unk020;  // 20
	void* unk028;  // 28
	void* unk030;  // 30
	void* unk038;  // 38
	void* unk040;  // 40
	void* unk048;  // 48
	void* unk050;  // 50
	void* unk058;  // 58
	void* unk060;  // 60
	void* unk068;  // 68
	void* unk070;  // 70
	void* unk078;  // 78
	void* unk080;  // 80
	void* unk088;  // 88
	void* unk090;  // 90
	void* unk098;  // 98
	void* unk0A0;  // A0
	void* unk0A8;  // A8
	void* unk0B0;  // B0
	void* unk0B8;  // B8
	void* unk0C0;  // C0
	Allocator* m_allocator;  // C8
};

// Allocates through the allocator held at +0xC8 (size and alignment passed on).
void* AllocatorOwner::Scaleform_MemoryHeapPT_allocMem_u_int64_u_int64_Scaleform_AllocInfo(size_t a_size, size_t a_alignment)
{
	return Scaleform_HeapPT_AllocEngine_Alloc_u_int64_u_int64(m_allocator, a_size, a_alignment);
}
}   // namespace ns_Scaleform_MemoryHeapPT_allocMem_u_int64_u_int64_Scaleform_AllocInfo

// @f4 0x142121130
namespace ns_Scaleform_MemoryHeapPT_allocMem_u_int64_Scaleform_AllocInfo {
// Scaleform_MemoryHeapPT_allocMem_u_int64_Scaleform_AllocInfo: passes the call on to the object held at +0xC8.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00

    void Scaleform_HeapPT_AllocEngine_Alloc_u_int64();
};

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
    Inner* inner;  // C8

    void Scaleform_MemoryHeapPT_allocMem_u_int64_Scaleform_AllocInfo();
};

void Object::Scaleform_MemoryHeapPT_allocMem_u_int64_Scaleform_AllocInfo()
{
    inner->Scaleform_HeapPT_AllocEngine_Alloc_u_int64();
}
}   // namespace ns_Scaleform_MemoryHeapPT_allocMem_u_int64_Scaleform_AllocInfo

// @f4 0x1421211d0
namespace ns_Scaleform_MemoryHeapPT_destroyItself {
extern "C" void* Scaleform_HeapPT_GlobalRoot;
extern "C" void Scaleform_HeapPT_HeapRoot_DestroyHeap(void* a, void* b);

struct Cls {
    uint8_t unk00[0x88];
    uint64_t unk88;
    uint64_t unk90;
};

extern "C" void Scaleform_MemoryHeapPT_destroyItself(Cls* self)
{
    void* rcx = reinterpret_cast<void*>(self->unk90);
    uint64_t* rdi = &self->unk88;
    for (;;) {
        uint64_t* rax;
        if (rdi != nullptr) {
            rax = rdi - 1;
        } else {
            rax = nullptr;
        }
        if (rcx == rax) {
            break;
        }
        void** vtable = *reinterpret_cast<void***>(rcx);
        void* rbx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rcx) + 0x10);
        reinterpret_cast<void(*)(void*)>(vtable[0x1d])(rcx);
        rcx = rbx;
    }
    Scaleform_HeapPT_HeapRoot_DestroyHeap(Scaleform_HeapPT_GlobalRoot, self);
}
}   // namespace ns_Scaleform_MemoryHeapPT_destroyItself

// @f4 0x142121240
namespace ns_Scaleform_MemoryHeapPT_dumpMemoryLeaks {
class DebugText;

// src: RTTI (slot 71 of DebugText's vtable); the function's name is not known. It returns false.
bool Scaleform_MemoryHeapPT_dumpMemoryLeaks(DebugText* object)
{
    return false;
}
}   // namespace ns_Scaleform_MemoryHeapPT_dumpMemoryLeaks

// @f4 0x142121300
namespace ns_Scaleform_SysAllocPaged_initHeapEngine {
extern uint8_t RootMem[];
extern uint64_t Scaleform_HeapPT_GlobalPageTable;
extern uint64_t Scaleform_HeapPT_GlobalRoot;
extern uint64_t Scaleform_MemoryHeap_CreateRootHeapPT(uint64_t);
extern void Scaleform_HeapPT_PageTable_Init(void);
extern void Scaleform_HeapPT_HeapRoot_ctor(uint64_t, uint64_t);

bool Scaleform_SysAllocPaged_initHeapEngine(uint64_t argument1,uint64_t argument2)
{
  int64_t value1;

  if ((Scaleform_HeapPT_GlobalPageTable == 0) && (Scaleform_HeapPT_GlobalRoot == 0)) {
    Scaleform_HeapPT_PageTable_Init();
    Scaleform_HeapPT_HeapRoot_ctor((uint64_t)(RootMem), (uint64_t)(argument1));
  }
  value1 = Scaleform_MemoryHeap_CreateRootHeapPT((uint64_t)(argument2));
  return value1 != 0;
}
}   // namespace ns_Scaleform_SysAllocPaged_initHeapEngine

// @f4 0x142121400
namespace ns_Scaleform_SysAllocPaged_shutdownHeapEngine {
extern void* Scaleform_HeapPT_GlobalPageTable;
extern void* Scaleform_HeapPT_GlobalRoot;

bool Scaleform_MemoryHeap_ReleaseRootHeapPT();
void Scaleform_HeapPT_HeapRoot_DestroyAllArenas(void* ptr);
void Scaleform_HeapPT_HeapRoot_dtor(void* ptr);

bool Scaleform_SysAllocPaged_shutdownHeapEngine()
{
    bool result = Scaleform_MemoryHeap_ReleaseRootHeapPT();
    if (Scaleform_HeapPT_GlobalPageTable != 0) {
        void* ptr = Scaleform_HeapPT_GlobalRoot;
        if (ptr != 0) {
            Scaleform_HeapPT_HeapRoot_DestroyAllArenas(ptr);
            Scaleform_HeapPT_GlobalPageTable = 0;
            Scaleform_HeapPT_HeapRoot_dtor(Scaleform_HeapPT_GlobalRoot);
            Scaleform_HeapPT_GlobalRoot = 0;
        }
    }
    return result;
}
}   // namespace ns_Scaleform_SysAllocPaged_shutdownHeapEngine

// @f4 0x142121460
namespace ns_Scaleform_MemoryHeapPT_ultimateCheck {
// Empty stub: returns immediately without touching any state.
void Scaleform_MemoryHeapPT_ultimateCheck() {
}
}   // namespace ns_Scaleform_MemoryHeapPT_ultimateCheck
