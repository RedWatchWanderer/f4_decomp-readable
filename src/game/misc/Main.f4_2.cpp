// Functions of game/misc/Main in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <windows.h>
#include <string.h>
#include <intrin.h>
#include "BSTArray_inst.h"
#include "MemoryManager.h"
#include "Setting.h"

// @f4 0x140d35c10
namespace ns_Main_ctor {
// src: PC_PDB_2019 0x140d35c10

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apAllocator);
void BSTArrayBase_ctor(BSTArrayBase* apBase);

extern __declspec(thread) uint32_t etMemContextS_2;

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS_2) { etMemContextS_2 = auiContext; }
    ~MemoryContextScope() { etMemContextS_2 = uiPrevious; }

    uint32_t uiPrevious;
};

struct BSTArrayHeapAllocatorPart : BSTArrayHeapAllocator {
    BSTArrayHeapAllocatorPart() { BSTArrayHeapAllocator_ctor(this); }
};

struct BSTArrayBasePart : BSTArrayBase {
    BSTArrayBasePart() { BSTArrayBase_ctor(this); }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public BSTArrayHeapAllocatorPart, public BSTArrayBasePart {
};

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual int ProcessEvent(const Event& arEvent, void* apSource) = 0;
};

template <class Event>
class BSTEventSource {
public:
    void RegisterSink(BSTEventSink<Event>* apSink);
};

struct PositionPlayerEvent;
struct BGSFootstepEvent;
struct Actor;

template <class A, class B>
struct BSTTuple {
    A first;
    B second;
};

template <uint32_t INDEX_BITS, uint32_t AGE_BITS>
class BSUntypedPointerHandle {
public:
    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
};

class ScrapHeap {
public:
    ScrapHeap(size_t auiMaxSize, size_t auiPageSize);
    virtual ~ScrapHeap();
    static uint32_t QMaxMemory();

    char pad08[0x88];
};

struct BSPackedTask {
    char data[0x80];
};

template <class T>
class BSTMessageQueue {
public:
    virtual ~BSTMessageQueue();
    virtual bool Push(const T& arMessage);
    virtual bool TryPush(const T& arMessage);
    virtual bool Pop(T& arMessage);
    virtual bool TryPop(T& arMessage);
};

template <class T>
class BSTCommonMessageQueue : public BSTMessageQueue<T> {
public:
    BSTCommonMessageQueue() : uiLock(0) {}

    uint32_t uiLock;
};

template <class T>
class BSTCommonScrapHeapMessageQueue : public BSTCommonMessageQueue<T> {
public:
    struct Node;

    BSTCommonScrapHeapMessageQueue(ScrapHeap* apHeap) : pHeap(apHeap), pHead(0), ppTail(&pHead) {}
    virtual ~BSTCommonScrapHeapMessageQueue();
    virtual bool Push(const T& arMessage);
    virtual bool TryPush(const T& arMessage);
    virtual bool Pop(T& arMessage);
    virtual bool TryPop(T& arMessage);

    ScrapHeap* pHeap;
    Node* pHead;
    Node** ppTail;
};

class BSPackedTaskQueue {
public:
    typedef void (*UnpackFunc)(const BSPackedTask&);

    BSPackedTaskQueue(ScrapHeap* apHeap, UnpackFunc apUnpackFunc) : kQueue(apHeap), pUnpackFunc(apUnpackFunc) {}

    BSTCommonScrapHeapMessageQueue<BSPackedTask> kQueue;
    UnpackFunc pUnpackFunc;
};

class TaskQueueInterface {
public:
    static void TaskUnpackFunc(const BSPackedTask& arTask);
    static void Instantiate(BSPackedTaskQueue& arQueue, BSPackedTaskQueue& arSecondaryQueue);
};

namespace DrawWorld {
    void Init();
}

namespace BSMusicManager {
    void InitSDM();
}

namespace BGSAudioMonitors {
    void InitSDM();
}

namespace RadioManager {
    void InitSDM();
}

void SetThreadName(unsigned long auiThreadID, const char* const apName);

class TESPageCache;

class BGSImpactManager : public BSTEventSink<BGSFootstepEvent> {
public:
    BGSImpactManager();
    virtual int ProcessEvent(const BGSFootstepEvent& arEvent, void* apSource);
};

class BGSFootstepManager {
public:
    BGSFootstepManager();
    virtual ~BGSFootstepManager();

    BSTEventSource<BGSFootstepEvent> FootstepEventSource;
};

extern BGSFootstepManager* BSTSingletonSDMBase_pinstanceS_288;
extern BGSImpactManager* BSTSingletonSDMBase_pinstanceS_79;
extern char BSTSingletonSDMOpStaticBuffer_BGSFootstepManager_QBuffer_cBuffer[];
extern char BSTSingletonSDMOpStaticBuffer_BGSImpactManager_QBuffer_cBuffer[];

struct BSSaveDataSystemUtilityImage {
    BSSaveDataSystemUtilityImage() : pData(0), uiSize(0), pTexture(0) {}

    void* pData;
    uint32_t uiSize;
    void* pTexture;
};

class Main : public BSTEventSink<PositionPlayerEvent> {
public:
    Main(HWND__* ahWnd, HINSTANCE__* ahInstance);
    virtual ~Main();
    virtual int ProcessEvent(const PositionPlayerEvent& arEvent, void* apSource);

    void Main_AudioInit();

    BSTArray<BSTTuple<float, BSPointerHandle<Actor> > > sortedVisibleHighActorsA;
    uint32_t uiLocalMapRenderDelay;
    bool bQuitGame;
    bool bResetGame;
    bool bFullReset;
    bool bGameActive;
    bool bOnIdle;
    bool bReloadContent;
    bool bFreezeTime;
    bool bFreezeNextFrame;
    HWND__* hWnd;
    HINSTANCE__* hInstance;
    uint32_t iThreadID;
    ScrapHeap PackedTaskHeap;
    BSPackedTaskQueue TaskQueue;
    ScrapHeap SecondaryPackedTaskHeap;
    BSPackedTaskQueue SecondaryTaskQueue;
    TESPageCache* pPageCache;
    bool bInMenuMode;
    bool bInDialog;
    bool bRenderingMenuBG;
    bool bSignOutPending;
    BSSaveDataSystemUtilityImage pSaveDataBackgroundImages[3];
    BSSaveDataSystemUtilityImage pSaveDataIconImages[3];
};

Main::Main(HWND__* ahWnd, HINSTANCE__* ahInstance)
    : PackedTaskHeap(ScrapHeap::QMaxMemory(), 0x10000),
      TaskQueue(&PackedTaskHeap, TaskQueueInterface::TaskUnpackFunc),
      SecondaryPackedTaskHeap(ScrapHeap::QMaxMemory(), 0x10000),
      SecondaryTaskQueue(&SecondaryPackedTaskHeap, TaskQueueInterface::TaskUnpackFunc),
      pPageCache(0),
      bInMenuMode(false),
      bInDialog(false),
      bRenderingMenuBG(false),
      bSignOutPending(false)
{
    uiLocalMapRenderDelay = 0;
    bQuitGame = false;
    bResetGame = false;
    bFullReset = false;
    bGameActive = false;
    bOnIdle = false;
    bReloadContent = false;
    bFreezeTime = false;
    bFreezeNextFrame = false;
    DrawWorld::Init();
    TaskQueueInterface::Instantiate(TaskQueue, SecondaryTaskQueue);
    iThreadID = GetCurrentThreadId();
    hWnd = ahWnd;
    hInstance = ahInstance;
    SetThreadName(iThreadID, "Main");
    {
        MemoryContextScope context(0x2f);
        if (!BSTSingletonSDMBase_pinstanceS_288)
            BSTSingletonSDMBase_pinstanceS_288 = new (BSTSingletonSDMOpStaticBuffer_BGSFootstepManager_QBuffer_cBuffer) BGSFootstepManager;
        if (!BSTSingletonSDMBase_pinstanceS_79)
            BSTSingletonSDMBase_pinstanceS_79 = new (BSTSingletonSDMOpStaticBuffer_BGSImpactManager_QBuffer_cBuffer) BGSImpactManager;
        BSTSingletonSDMBase_pinstanceS_288->FootstepEventSource.RegisterSink(BSTSingletonSDMBase_pinstanceS_79);
    }
    {
        MemoryContextScope context(0x2e);
        Main_AudioInit();
        BSMusicManager::InitSDM();
        BGSAudioMonitors::InitSDM();
        RadioManager::InitSDM();
    }
}
}   // namespace ns_Main_ctor

// @f4 0x140d35e60
namespace ns_Main_dtor {
// src: PC_PDB_2019 0x140d35e60

void BSTArrayBase_dtor(BSTArrayBase* apBase);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* apAllocator);

class MemoryManager {
public:
    void Deallocate(void* apMemory, bool abAligned);
    static MemoryManager& GetSingleton();
protected:
    static void UpdateInitState(char* apBuffer, uint32_t* apFence);
};

extern char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
}

struct BSTArrayHeapAllocatorPart : BSTArrayHeapAllocator {
    ~BSTArrayHeapAllocatorPart() { BSTArrayHeapAllocator_dtor(this); }
};

struct BSTArrayBasePart : BSTArrayBase {
    ~BSTArrayBasePart() { BSTArrayBase_dtor(this); }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public BSTArrayHeapAllocatorPart, public BSTArrayBasePart {
public:
    ~BSTArray()
    {
        if (this->data) {
            Deallocate();
            size = 0;
        }
    }
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    uint32_t DecRefCount() {
        uint32_t uiCount = _InterlockedDecrement(&uiRefCount);
        if (uiCount == 0)
            DeleteThis();
        return uiCount;
    }

    long uiRefCount;
};

template <class T>
class NiPointer {
public:
    NiPointer& operator=(T* apObject) {
        if (pObject != apObject) {
            T* pOld = pObject;
            pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* pObject;
};

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual int ProcessEvent(const Event& arEvent, void* apSource) = 0;
};

template <class Event>
class BSTEventSource {
public:
    void UnregisterSink(BSTEventSink<Event>* apSink);
};

struct PositionPlayerEvent;
struct BGSFootstepEvent;
struct Actor;

template <class A, class B>
struct BSTTuple {
    A first;
    B second;
};

template <uint32_t INDEX_BITS, uint32_t AGE_BITS>
class BSUntypedPointerHandle {
public:
    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
};

class ScrapHeap {
public:
    virtual ~ScrapHeap();

    char pad08[0x88];
};

struct BSPackedTask {
    BSPackedTask() { memset(this, 0, sizeof(*this)); }

    char data[0x80];
};

template <class T>
class BSTCommonScrapHeapMessageQueue {
public:
    virtual ~BSTCommonScrapHeapMessageQueue();
    virtual bool Push(const T& arMessage);
    virtual bool TryPush(const T& arMessage);
    virtual bool Pop(T& arMessage);
    virtual bool TryPop(T& arMessage);

    char pad08[0x28];
};

class BSPackedTaskQueue {
public:
    ~BSPackedTaskQueue() {
        BSPackedTask task;
        while (kQueue.TryPop(task)) {
        }
    }

    BSTCommonScrapHeapMessageQueue<BSPackedTask> kQueue;
};

class TESPageCache {
public:
    ~TESPageCache();
    void operator delete(void* apMemory) { MemoryManager::GetSingleton().Deallocate(apMemory, false); }
};

class BGSImpactManager : public BSTEventSink<BGSFootstepEvent> {
public:
    virtual ~BGSImpactManager();
};

class BGSFootstepManager {
public:
    virtual ~BGSFootstepManager();

    BSTEventSource<BGSFootstepEvent> FootstepEventSource;
};

extern BGSFootstepManager* BSTSingletonSDMBase_pinstanceS_288;
extern BGSImpactManager* BSTSingletonSDMBase_pinstanceS_79;
extern void* Main_pLandLOD;
extern void* Main_pObjectLOD;
extern void* Main_pWaterLOD;
extern NiPointer<NiRefObject> Main_spWorldRoot;
extern NiPointer<NiRefObject> Main_spSkyRoot;
extern NiPointer<NiRefObject> Main_spWeatherRoot;
extern NiPointer<NiRefObject> Main_spFog;

class ArchiveManager {
public:
    static void CloseAll();
};

namespace BGSAnimSoundStateManager {
    void KillSDM();
}

class TaskQueueInterface {
public:
    static void Shutdown();
};

namespace DrawWorld {
    void Shutdown();
}

struct BSSaveDataSystemUtilityImage {
    char pad00[0x18];
};

struct HWND__;
struct HINSTANCE__;

class Main : public BSTEventSink<PositionPlayerEvent> {
public:
    virtual ~Main();
    virtual int ProcessEvent(const PositionPlayerEvent& arEvent, void* apSource);

    BSTArray<BSTTuple<float, BSPointerHandle<Actor> > > sortedVisibleHighActorsA;
    uint32_t uiLocalMapRenderDelay;
    bool bQuitGame;
    bool bResetGame;
    bool bFullReset;
    bool bGameActive;
    bool bOnIdle;
    bool bReloadContent;
    bool bFreezeTime;
    bool bFreezeNextFrame;
    HWND__* hWnd;
    HINSTANCE__* hInstance;
    uint32_t iThreadID;
    ScrapHeap PackedTaskHeap;
    BSPackedTaskQueue TaskQueue;
    ScrapHeap SecondaryPackedTaskHeap;
    BSPackedTaskQueue SecondaryTaskQueue;
    TESPageCache* pPageCache;
    bool bInMenuMode;
    bool bInDialog;
    bool bRenderingMenuBG;
    bool bSignOutPending;
    BSSaveDataSystemUtilityImage pSaveDataBackgroundImages[3];
    BSSaveDataSystemUtilityImage pSaveDataIconImages[3];
};

Main::~Main()
{
    ArchiveManager::CloseAll();
    Main_pLandLOD = 0;
    Main_pObjectLOD = 0;
    Main_pWaterLOD = 0;
    BSTSingletonSDMBase_pinstanceS_288->FootstepEventSource.UnregisterSink(BSTSingletonSDMBase_pinstanceS_79);
    if (BSTSingletonSDMBase_pinstanceS_288) {
        BSTSingletonSDMBase_pinstanceS_288->~BGSFootstepManager();
        BSTSingletonSDMBase_pinstanceS_288 = 0;
    }
    if (BSTSingletonSDMBase_pinstanceS_79) {
        BSTSingletonSDMBase_pinstanceS_79->~BGSImpactManager();
        BSTSingletonSDMBase_pinstanceS_79 = 0;
    }
    BGSAnimSoundStateManager::KillSDM();
    Main_spWorldRoot = 0;
    Main_spSkyRoot = 0;
    Main_spWeatherRoot = 0;
    Main_spFog = 0;
    TaskQueueInterface::Shutdown();
    DrawWorld::Shutdown();
    delete pPageCache;
}
}   // namespace ns_Main_dtor

// @f4 0x140d3f290
namespace ns_Main_RegisterResourceArchives {

class BSFixedString
{
public:
	const char* QString() const;

	void* pData;   // 00
};

class FixedLengthMemoryManagementPol;

// A string in a fixed buffer of N characters.
template <class T, unsigned int N, class Policy>
class BSStringT
{
public:
	BSStringT() : pString(0), sLen(0), sMaxLen(0) {}

	bool Set(const T* apString, unsigned __int64 auiLength);
	void MakeLowerCase()
	{
		if (pString)
			_strlwr_s(pString, sLen + 1);
	}
	const T* c_str() const { return pString ? pString : ""; }

	T cBuffer[N];             // 000
	T* pString;               // 108
	unsigned short sLen;      // 110
	unsigned short sMaxLen;   // 112
};

namespace BSResource
{
	class Location;
	class ArchiveFoundStreamCB;

	void RegisterArchive(const char* apName, Location* apLocation, ArchiveFoundStreamCB* apCallback);
	void RegisterArchive2(const char* apName, Location* apLocation, ArchiveFoundStreamCB* apCallback);
	bool Exists(const char* apName, Location* apLocation);
	void RegisterPrefix(const char* apPrefix, const char* apPath, Location* apLocation);
	void RegisterPrefixList(const char* apPrefixList, const char* apPath, Location* apLocation);
}

namespace BSStaticTriShapeDB
{
	void RegisterList(const char* apList);
}

namespace BGSCombinedCellGeometryDB
{
	void RegisterResourceIndexList(const char* apList, unsigned __int64 auiUnknown);
}

namespace NVFlex
{
	bool IsEnabled();
}

void RegisterBSAsFromPluginFile();

class BSSystemUtility
{
public:
	static BSSystemUtility& QInstance();
};

class BSGameDataSystemUtility
{
public:
	static BSGameDataSystemUtility& QInstance();
	static unsigned int GetCCFileCount();
	static const char* GetCCFile(unsigned int auiIndex);

	unsigned char unk000[0x6b0];                                    // 000
	BSTArray<BSFixedString, BSTArrayHeapAllocator> ArchiveNamesA;   // 6B0
};

class TESDataHandler
{
public:
	static void RegisterBaseArchivesForFile(const char* apFileName);

	// Listens for archives being registered while the game registers its archives.
	struct ArchiveRegistrationListener
	{
		virtual int ProcessEvent(const void* apEvent, void* apSource);
	};
};

class BSThread
{
public:
	enum StackSize : int
	{
	};

	BSThread();
	virtual ~BSThread();
	virtual unsigned int ThreadProc();

	bool Initialize(StackSize aeStackSize, const char* apName);

	void* unk08;   // 08
	void* unk10;   // 10
	void* unk18;   // 18
	void* unk20;   // 20
	void* unk28;   // 28
	void* unk30;   // 30
	void* unk38;   // 38
	void* unk40;   // 40
	void* unk48;   // 48
};

namespace
{
	// The thread that starts the script virtual machine while the game loads.
	class VMInitThread : public BSThread
	{
	public:
		void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
		void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

		VMInitThread() { hDoneEvent = CreateEventA(0, FALSE, FALSE, 0); }
		virtual ~VMInitThread();
		virtual unsigned int ThreadProc();

		HANDLE hDoneEvent;   // 50
	};
}

extern SettingT<INISettingCollection> bInvalidateOlderFiles;
extern SettingT<INISettingCollection> sResourcePrefixList;

// archive and file list settings whose names are not in the symbol map (their string values)
extern const char* sResourceIndexFileList_uValue_str;
extern const char* sResourceArchiveList_uValue_str;
extern const char* sResourceArchive2List_uValue_str;
extern const char* sResourceArchiveList2_uValue_str;
extern const char* sResourceDataDirsFinal_uValue_str;
extern const char* sGeometryPackageList_uValue_str;
extern const char* sCellResourceIndexFileList_uValue_str;

extern bool bfirstinit;              // the VM init thread still has to be started
extern VMInitThread* VMInitThread_pInstance;     // the VM init thread


inline BSFixedString* begin(BSTArray<BSFixedString, BSTArrayHeapAllocator>& arArray)
{
	BSFixedString* pItem = 0;
	if (arArray.size)
		pItem = static_cast<BSFixedString*>(arArray.data);
	return pItem;
}
inline BSFixedString* end(BSTArray<BSFixedString, BSTArrayHeapAllocator>& arArray)
{
	if (!arArray.size)
		return 0;
	return static_cast<BSFixedString*>(arArray.data) + arArray.size;
}

void BSResource_RegisterArchiveList(const char* apList, void* apUnknown1, void* apUnknown2);
void BSResource_RegisterArchive2List(const char* apList, void* apUnknown1, void* apUnknown2);
void BSResource_RegisterArchive2RegisteredEvent(TESDataHandler::ArchiveRegistrationListener* apListener);
void BSResource_UnregisterArchive2RegisteredEvent(TESDataHandler::ArchiveRegistrationListener* apListener);
void MemoryManager_CleanCompactingStore(MemoryManager* apManager, bool abUnknown);   // MemoryManager::CleanCompactingStore

namespace
{
	// src: PC_PDB_2019 0x140d3f290
	void Main_RegisterResourceArchives()
	{
		BSResource_RegisterArchiveList(sResourceArchiveList_uValue_str, 0, 0);
		BSResource_RegisterArchiveList(sResourceArchiveList2_uValue_str, 0, 0);
		BSResource_RegisterArchive2List(sResourceIndexFileList_uValue_str, 0, 0);
		BSResource_RegisterArchive2List(sResourceArchive2List_uValue_str, 0, 0);

		{
			TESDataHandler::ArchiveRegistrationListener registrationListener;
			BSResource_RegisterArchive2RegisteredEvent(&registrationListener);

			BSSystemUtility::QInstance();
			BSGameDataSystemUtility& rUtility = BSGameDataSystemUtility::QInstance();
			for (BSFixedString& rName : rUtility.ArchiveNamesA)
				BSResource::RegisterArchive2(rName.QString(), 0, 0);

			for (unsigned int i = 0; i < BSGameDataSystemUtility::GetCCFileCount(); ++i)
			{
				const char* pFile = BSGameDataSystemUtility::GetCCFile(i);
				BSStringT<char, 260, FixedLengthMemoryManagementPol> dataName;
				dataName.Set(pFile, 0);
				dataName.MakeLowerCase();
				if (BSResource::Exists(dataName.c_str(), 0))
					TESDataHandler::RegisterBaseArchivesForFile(pFile);
			}

			BSResource_UnregisterArchive2RegisteredEvent(&registrationListener);
		}

		RegisterBSAsFromPluginFile();
		BSStaticTriShapeDB::RegisterList(sGeometryPackageList_uValue_str);
		BGSCombinedCellGeometryDB::RegisterResourceIndexList(sCellResourceIndexFileList_uValue_str, 0);
		if (NVFlex::IsEnabled())
			BSResource::RegisterArchive("Fallout4 - Nvflex.ba2", 0, 0);

		if (bInvalidateOlderFiles.uValue.b)
		{
			const char* pPrefixList = sResourcePrefixList.uValue.str;
			if (pPrefixList && *pPrefixList)
				BSResource::RegisterPrefixList(pPrefixList, "data\\", 0);
			else
				BSResource::RegisterPrefix("data\\", "data\\", 0);
		}
		else
		{
			const char* pPrefixList = sResourceDataDirsFinal_uValue_str;
			if (pPrefixList && *pPrefixList)
				BSResource::RegisterPrefixList(pPrefixList, "data\\", 0);
		}

		if (bfirstinit)
		{
			VMInitThread_pInstance = new VMInitThread;
			VMInitThread_pInstance->Initialize(static_cast<BSThread::StackSize>(0x10000), "VMInitThread");
			bfirstinit = false;
		}

		MemoryManager_CleanCompactingStore(&MemoryManager::Instance(), false);

	}
}
}   // namespace ns_Main_RegisterResourceArchives
