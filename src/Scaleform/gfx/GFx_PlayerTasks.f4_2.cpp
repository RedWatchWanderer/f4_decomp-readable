// Functions of Scaleform/gfx/GFx_PlayerTasks in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <intrin.h>

// @f4 0x142273250
namespace ns_Scaleform_GFx_LoadQueueEntryMT_LoadBinary_LoadFinished {
namespace Scaleform
{
	typedef size_t UPInt;
	typedef unsigned char UByte;

	struct AllocInfo;
	struct HeapDesc;
	class SysAllocPaged;

	// src: Scaleform 4 SDK (virtual function order; MSVC places the two Alloc overloads in reverse order)
	class MemoryHeap
	{
	public:
		class LimitHandler;

		virtual ~MemoryHeap();
		virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc);
		virtual void DestroyArena(UPInt arena);
		virtual bool ArenaIsEmpty(UPInt arena);
		virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc);
		virtual void SetLimitHandler(LimitHandler* handler);
		virtual void SetLimit(UPInt newLimit);
		virtual void AddRef();
		virtual void Release();
		virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
		virtual void* Alloc(UPInt size, UPInt align, const AllocInfo* info = 0);
		virtual void* Realloc(void* oldPtr, UPInt newSize);
		virtual void Free(void* ptr);
	};

	extern MemoryHeap* Scaleform_Memory_pGlobalHeap; // Memory::pGlobalHeap

	template <class T, int SID> struct AllocatorGH_POD
	{
		static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
	};

	struct ArrayDefaultPolicy
	{
		UPInt Capacity;
	};

	template <class T, class Allocator, class SizePolicy> struct ArrayData
	{
		ArrayData() : Data(0), Size(0) { Policy.Capacity = 0; }
		~ArrayData()
		{
			if (Data)
				Allocator::Free(Data);
		}
		void Resize(UPInt newSize);

		T* Data;
		UPInt Size;
		SizePolicy Policy;
	};

	template <class T, int SID = 2> class ArrayPOD
	{
	public:
		void Resize(UPInt newSize) { Data.Resize(newSize); }
		T* GetDataPtr() { return Data.Data; }

		ArrayData<T, AllocatorGH_POD<T, SID>, ArrayDefaultPolicy> Data;
	};

	template <class C> class Ptr
	{
	public:
		C* operator->() const { return pObject; }

		C* pObject;
	};

	namespace GFx
	{
		class LoadStates;

		class LoadQueueEntry
		{
		public:
			char pad00[0x25];
			bool Canceled;
		};

		class ASMovieRootBase
		{
		public:
			virtual void V00();
			virtual void V01();
			virtual void V02();
			virtual void V03();
			virtual void V04();
			virtual void V05();
			virtual void V06();
			virtual void V07();
			virtual void V08();
			virtual void V09();
			virtual void V10();
			virtual void V11();
			virtual void V12();
			virtual void V13();
			virtual void V14();
			virtual void V15();
			virtual void V16();
			virtual void V17();
			virtual void V18();
			virtual void V19();
			virtual void V20();
			virtual void V21();
			virtual void V22();
			virtual void V23();
			virtual void V24();
			virtual void V25();
			virtual void V26();
			virtual void V27();
			virtual void V28();
			virtual void V29();
			virtual void V30();
			virtual void V31();
			virtual void V32();
			virtual void V33();
			virtual void V34();
			virtual void V35();
			virtual void V36();
			virtual void V37();
			virtual void ProcessLoadBinary(LoadQueueEntry* pEntry, LoadStates* pls, const ArrayPOD<UByte>& data, UPInt fileLen,
				bool succeeded);
		};

		class MovieImpl
		{
		public:
			char pad00[0x18];
			Ptr<ASMovieRootBase> pASMovieRoot;
		};

		class LoadBinaryTask
		{
		public:
			bool GetData(ArrayPOD<UByte>* data, int& fileLen, bool& succeeded) const
			{
				if (Done != 1)
					return false;
				data->Resize(DataSize);
				memcpy(data->GetDataPtr(), pData, DataSize);
				fileLen = FileLen;
				succeeded = Succeeded;
				return true;
			}

			char pad00[0x30];
			UByte* pData;
			UPInt DataSize;
			char pad40[0x48 - 0x40];
			int FileLen;
			volatile unsigned Done;
			bool Succeeded;
		};

		class LoadQueueEntryMT
		{
		public:
			virtual ~LoadQueueEntryMT();
			virtual bool LoadFinished() = 0;

			LoadQueueEntryMT* pNext;
			LoadQueueEntryMT* pPrev;
			MovieImpl* pMovieImpl;
			LoadQueueEntry* pQueueEntry;
		};

		class LoadQueueEntryMT_LoadBinary : public LoadQueueEntryMT
		{
		public:
			virtual bool LoadFinished();

			Ptr<LoadBinaryTask> pTask;
			Ptr<LoadStates> pLoadStates;
		};

		// src: PC_PDB_2019 0x142273250 (Scaleform 4 GFx_PlayerTasks.cpp)
		bool LoadQueueEntryMT_LoadBinary::LoadFinished()
		{
			ArrayPOD<UByte> data;
			int fileLen;
			bool succeeded;
			bool btaskDone = pTask->GetData(&data, fileLen, succeeded);
			if (pQueueEntry->Canceled && btaskDone)
				return true;
			if (!btaskDone)
				return false;
			pMovieImpl->pASMovieRoot->ProcessLoadBinary(pQueueEntry, pLoadStates.pObject, data, fileLen, succeeded);
			return true;
		}
	}
}
}   // namespace ns_Scaleform_GFx_LoadQueueEntryMT_LoadBinary_LoadFinished

// @f4 0x142273320
namespace ns_Scaleform_GFx_LoadQueueEntryMT_LoadVars_LoadFinished {
// src: PC_PDB_2019 0x142273320
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_PlayerTasks.cpp line 170 (LoadQueueEntryMT_LoadVars::LoadFinished)
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_PlayerTasks.cpp line 139 (LoadVarsTask::GetData, inlined in the original)
// Layouts: GFx_PlayerTasks.h (LoadQueueEntryMT, LoadQueueEntryMT_LoadVars, LoadVarsTask), SF_RefCount.h (Ptr)
// Note: volatile is copied from the library's own declaration: Done (GFx/GFx_PlayerTasks.h:188)

namespace Scaleform {

typedef size_t UPInt;

template<class C>
class Ptr
{
protected:
    C* pObject;

public:
    Ptr() : pObject(0) { }
    C* operator->() const { return pObject; }
    C* GetPtr() const { return pObject; }
};

namespace GFx {

class MemoryHeapStub
{
public:
    virtual void Reserved0() { }
    virtual void Reserved1() { }
    virtual void Reserved2() { }
    virtual void Reserved3() { }
    virtual void Reserved4() { }
    virtual void Reserved5() { }
    virtual void Reserved6() { }
    virtual void Reserved7() { }
    virtual void Reserved8() { }
    virtual void Reserved9() { }
    virtual void Reserved10() { }
    virtual void Reserved11() { }
    virtual void Free(void* p);
};

extern MemoryHeapStub* Scaleform_Memory_pGlobalHeap;

struct DataDescStub
{
    UPInt Reserved0;
    long  RefCount;
};

class String
{
public:
    union
    {
        DataDescStub* pData;
        UPInt         HeapTypeBits;
    };
    String() { Scaleform_String_ctor_void(); }
    ~String()
    {
        DataDescStub* p = (DataDescStub*)(HeapTypeBits & ~UPInt(3));
        if (_InterlockedDecrement(&p->RefCount) == 0)
            Scaleform_Memory_pGlobalHeap->Free(p);
        return;
    }
    void Scaleform_String_ctor_void();
    String& operator=(const String& o) { Scaleform_String_operator_assign_Scaleform_String(o); return *this; }
    void Scaleform_String_operator_assign_Scaleform_String(const String& o);
};

class LoadStates { };

class LoadVarsTask
{
public:
    char     Stub0[0x30];
    String   Data;
    int      FileLen;
    // Scaleform GFx 4.3.28, Src/GFx/GFx_PlayerTasks.h:188 (LoadVarsTask::Done)
    volatile unsigned Done;
    bool     Succeeded;

    bool GetData(String* data, int* fileLen, bool* succeeded) const
    {
        if (Done != 1)
            return false;
        *data = Data;
        *fileLen = (int)FileLen;
        *succeeded = Succeeded;
        return true;
    }
};

class LoadQueueEntry
{
public:
    char Stub0[0x25];
    bool Canceled;
    uint8_t Stub1[0x2];
};

class MovieImpl;

class ASMovieRootBase
{
public:
    virtual void Reserved0() { }
    virtual void Reserved1() { }
    virtual void Reserved2() { }
    virtual void Reserved3() { }
    virtual void Reserved4() { }
    virtual void Reserved5() { }
    virtual void Reserved6() { }
    virtual void Reserved7() { }
    virtual void Reserved8() { }
    virtual void Reserved9() { }
    virtual void Reserved10() { }
    virtual void Reserved11() { }
    virtual void Reserved12() { }
    virtual void Reserved13() { }
    virtual void Reserved14() { }
    virtual void Reserved15() { }
    virtual void Reserved16() { }
    virtual void Reserved17() { }
    virtual void Reserved18() { }
    virtual void Reserved19() { }
    virtual void Reserved20() { }
    virtual void Reserved21() { }
    virtual void Reserved22() { }
    virtual void Reserved23() { }
    virtual void Reserved24() { }
    virtual void Reserved25() { }
    virtual void Reserved26() { }
    virtual void Reserved27() { }
    virtual void Reserved28() { }
    virtual void Reserved29() { }
    virtual void Reserved30() { }
    virtual void Reserved31() { }
    virtual void Reserved32() { }
    virtual void Reserved33() { }
    virtual void Reserved34() { }
    virtual void Reserved35() { }
    virtual void Reserved36() { }
    virtual void ProcessLoadVarsMT(LoadQueueEntry* pqueueEntry, LoadStates* pls, String& data, __int64 fileLen, char succeeded);
};

class MovieImpl
{
public:
    char Stub0[0x18];
    ASMovieRootBase* pASMovieRoot;
    char Stub1[0x8];
};

class LoadQueueEntryMT
{
public:
    virtual ~LoadQueueEntryMT() { }
    LoadQueueEntryMT* __restrict pPrev;
    LoadQueueEntryMT* pNext;
    MovieImpl*        pMovieImpl;
    LoadQueueEntry*   pQueueEntry;
};

class LoadQueueEntryMT_LoadVars : public LoadQueueEntryMT
{
    Ptr<LoadVarsTask> pTask;
    Ptr<LoadStates>   pLoadStates;

public:
    bool LoadFinished();
};

bool LoadQueueEntryMT_LoadVars::LoadFinished()
{
    String data;
    int32_t       fileLen;
    bool      succeeded;

    bool btaskDone = pTask->GetData(&data, &fileLen, &succeeded);
    if (pQueueEntry->Canceled && btaskDone != 0)
        return true;
    if (btaskDone == false)
        return false;
    pMovieImpl->pASMovieRoot->ProcessLoadVarsMT(pQueueEntry, pLoadStates.GetPtr(), data, (unsigned long long)fileLen, (char)succeeded);
    return true;
}

} // namespace GFx

} // namespace Scaleform
}   // namespace ns_Scaleform_GFx_LoadQueueEntryMT_LoadVars_LoadFinished
