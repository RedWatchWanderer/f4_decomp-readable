// Functions of game/script/eventhandlers/BGSGameScriptQuestCallbackMgr in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdio.h>
#include <stdarg.h>
#include <string.h>
#include <stdint.h>
#include <intrin.h>
#include "BSTArray.h"
#include "BSIntrusiveRefCounted.h"
#include <memory>
#include "BSSpinLock.h"
#include <new>
#include "MemoryManager.h"
#include "shared/HandleOwner.h"
#include "shared/HashMap.h"
#include "shared/ManagedObject.h"
#include "shared/RefCountedObject.h"
#include "shared/ScatterEntry.h"
#include "shared/AlwaysMatchFunctor.h"
#include "shared/NoOpPreviousValueFunctor.h"
#include "BSTArray_inst.h"
#include "enums/BSContainer.h"
#include "BSScript_IVirtualMachine.h"
#include "enums/BSStorageDefs.h"
#include "layout/BSResource_RHandleType_Entry_BSAnimationDBData.h"

// @f4 0x1413496c0  shared/tesforms/character/BGSBaseAlias.h:166
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void UpdateFromExternalAlias();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int BGSGameScriptQuestCallbackMgr_lambda_41aabd0f_operator_call(void* self, Closable21e* apAlias)
{
    if (apAlias != NULL) {
        apAlias->UpdateFromExternalAlias();
    }
    return 1;
}

// @f4 0x1413496f0  shared/tesforms/character/BGSBaseAlias.h:166
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void UpdateFromExternalAlias();          // 0x30
};

// Closes the object when it exists; always reports success.
int BGSGameScriptQuestCallbackMgr_lambda_41aabd0f_helper_func_cdecl(Closable221* apAlias)
{
    if (apAlias != NULL) {
        apAlias->UpdateFromExternalAlias();
    }
    return 1;
}

// @f4 0x141349820  game/script/eventhandlers/BGSGameScriptQuestCallbackMgr.cpp:630
namespace ns_GameScript_QuestCallbackMgr_dtor {
uint64_t TESObjectREFR_Events_UnregisterForQuestStageItemDone();
uint64_t TESObjectREFR_Events_UnregisterForQuestStartStop(uint64_t);
uint64_t TESObjectREFR_Events_UnregisterForEventProcessed(uint64_t);
uint64_t BSTScatterTableBase_KillTable_WaitingOnProcessEventScripts(uint64_t, uint64_t, uint8_t);
uint64_t BSTScatterTableBase_KillTable_WaitingOnQuestStageScripts(uint64_t, uint64_t, uint8_t);
uint64_t BSTScatterTableBase_KillTable_WaitingOnQuestStartScripts(uint64_t, uint64_t, uint8_t);

extern unsigned char GameScript_QuestCallbackMgr_vftable_TESQuestStageItemDoneEvent[];
extern unsigned char GameScript_QuestCallbackMgr_vftable_TESQuestStartStopEvent[];
extern unsigned char GameScript_QuestCallbackMgr_vftable_BGSEventProcessedEvent[];
extern unsigned char BSTScatterTableKernel_NoOpFunctor_WaitingOnProcessEventScripts[];
extern unsigned char BSTScatterTableKernel_NoOpFunctor_WaitingOnQuestStageScripts[];
extern unsigned char BSTScatterTableKernel_NoOpFunctor_WaitingOnQuestStartScripts[];
extern unsigned char BSTEventSink_BGSEventProcessedEvent_vftable[];
extern unsigned char BSTEventSink_TESQuestStartStopEvent_vftable[];
extern unsigned char BSTEventSink_TESQuestStageItemDoneEvent_vftable[];
extern uint64_t BSTSingletonSDMBase_pinstanceS_QuestCallbackMgr;

uint64_t GameScript_QuestCallbackMgr_dtor(uint64_t self)
{
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(GameScript_QuestCallbackMgr_vftable_TESQuestStageItemDoneEvent);
    *reinterpret_cast<uint64_t*>(self + 0x8) = reinterpret_cast<uintptr_t>(GameScript_QuestCallbackMgr_vftable_TESQuestStartStopEvent);
    *reinterpret_cast<uint64_t*>(self + 0x10) = reinterpret_cast<uintptr_t>(GameScript_QuestCallbackMgr_vftable_BGSEventProcessedEvent);
    TESObjectREFR_Events_UnregisterForQuestStageItemDone();
    TESObjectREFR_Events_UnregisterForQuestStartStop(self + 0x8);
    TESObjectREFR_Events_UnregisterForEventProcessed(self + 0x10);
    BSTScatterTableBase_KillTable_WaitingOnProcessEventScripts(self + 0xa0, reinterpret_cast<uintptr_t>(BSTScatterTableKernel_NoOpFunctor_WaitingOnProcessEventScripts), 1);
    BSTScatterTableBase_KillTable_WaitingOnQuestStageScripts(self + 0x68, reinterpret_cast<uintptr_t>(BSTScatterTableKernel_NoOpFunctor_WaitingOnQuestStageScripts), 1);
    BSTScatterTableBase_KillTable_WaitingOnQuestStartScripts(self + 0x30, reinterpret_cast<uintptr_t>(BSTScatterTableKernel_NoOpFunctor_WaitingOnQuestStartScripts), 1);
    *reinterpret_cast<uint64_t*>(self + 0x10) = reinterpret_cast<uintptr_t>(BSTEventSink_BGSEventProcessedEvent_vftable);
    *reinterpret_cast<uint64_t*>(self + 0x8) = reinterpret_cast<uintptr_t>(BSTEventSink_TESQuestStartStopEvent_vftable);
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(BSTEventSink_TESQuestStageItemDoneEvent_vftable);
    BSTSingletonSDMBase_pinstanceS_QuestCallbackMgr = 0;
    return reinterpret_cast<uintptr_t>(BSTEventSink_TESQuestStageItemDoneEvent_vftable);
}
}   // namespace ns_GameScript_QuestCallbackMgr_dtor

// @f4 0x14134b750  game/script/eventhandlers/BGSGameScriptQuestCallbackMgr.cpp:74
namespace ns_GameScript_ScriptWithStage_Load {
// src: PC_PDB_2019 0x14134b750

class BSIntrusiveRefCounted
{
public:
    volatile long iRefCount;
};

namespace BSScript {
class IVirtualMachine : public BSIntrusiveRefCounted
{
public:
    virtual ~IVirtualMachine();
};
}

struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer& operator=(const BSTSmartPointer& rhs)
    {
        T* pNew = rhs.pPtr;
        T* pOld = pPtr;
        if (pNew != pOld)
        {
            if (pNew)
                _InterlockedIncrement(&pNew->iRefCount);
            pPtr = pNew;
            if (pOld && _InterlockedDecrement(&pOld->iRefCount) == 0)
                delete pOld;
        }
        return *this;
    }
    T* pPtr;
};

class GameVM
{
public:
    char pad[0xb0];
    BSTSmartPointer<BSScript::IVirtualMachine> spVM;
};
extern GameVM* BSTSingletonSDMBase_pinstanceS_GameVM; // GameVM::pinstanceS

namespace BSStorageDefs { enum ErrorCode { kSuccess = 0 }; }

class BSStorage : public BSIntrusiveRefCounted
{
public:
    virtual ~BSStorage();
    virtual void GetSize();
    virtual void GetPosition();
    virtual void Seek();
    virtual BSStorageDefs::ErrorCode Read(unsigned __int64 auiNumBytes, char* apBytes) const; // slot 4
    template <class T> BSStorageDefs::ErrorCode Load(T& arValue) const
    {
        T kTmp;
        BSStorageDefs::ErrorCode eResult = Read(sizeof(T), (char*)&kTmp);
        if (eResult == BSStorageDefs::kSuccess)
            arValue = kTmp;
        return eResult;
    }
    BSStorageDefs::ErrorCode Load(bool& arValue) const
    {
        unsigned char cValue = 0;
        unsigned char cTmp;
        BSStorageDefs::ErrorCode eResult = Read(1, (char*)&cTmp);
        if (eResult == BSStorageDefs::kSuccess)
            cValue = cTmp;
        arValue = cValue != 0;
        return eResult;
    }
};

namespace GameScript {
namespace {

class ScriptWithStage
{
public:
    bool Load(const BSStorage& akStorage);
    bool bFlag;                                       // +0x00
    unsigned int uiA;                                 // +0x04
    unsigned int uiB;                                 // +0x08
    BSTSmartPointer<BSScript::IVirtualMachine> spVM;  // +0x10
};

bool ScriptWithStage::Load(const BSStorage& akStorage)
{
    spVM = BSTSingletonSDMBase_pinstanceS_GameVM->spVM;
    if (akStorage.Load(bFlag) != BSStorageDefs::kSuccess)
        return false;
    if (akStorage.Load(uiA) != BSStorageDefs::kSuccess)
        return false;
    if (akStorage.Load(uiB) != BSStorageDefs::kSuccess)
        return false;
    return true;
}

}
}
}   // namespace ns_GameScript_ScriptWithStage_Load

// @f4 0x14134bc40  game/script/eventhandlers/BGSGameScriptQuestCallbackMgr.cpp:204
namespace ns_GameScript_WaitingOnQuestStageItemScripts_Save {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

namespace BSStorageDefs
{
    enum ErrorCode
    {
        kSuccess = 0,
    };

    // The buffer a streaming storage writes into (its write position at 0x10; name assumed).
    struct StreamBuffer
    {
        char cData00[0x10];
        char* pHead;   // 0x10
    };
}

// src: PC_PDB_2019 (BSStorage, 32 bytes: its BSIntrusiveRefCounted base at 0x08, the stream buffer at 0x10)

// src: PC_PDB_2019 (BSStorage, 32 bytes: its BSIntrusiveRefCounted base at 0x08, the stream buffer at 0x10)
class BSStorage
{
public:
    virtual ~BSStorage();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual BSStorageDefs::ErrorCode WriteBytes(unsigned __int64 auiNumBytes, const void* apBuffer);   // slot 5 (name assumed)

    // Writes one value: straight into the stream buffer when streaming, else through the storage.
    template <class T>
    BSStorageDefs::ErrorCode WriteValue(const T& arValue)
    {
        BSStorageDefs::ErrorCode eError;
        if (UseStreamBuffer && upStreamBuffer)
        {
            eError = PrepareStreamBuffer(sizeof(T));
            if (eError == BSStorageDefs::kSuccess)
            {
                BSStorageDefs::StreamBuffer* pBuffer = upStreamBuffer;
                *reinterpret_cast<T*>(pBuffer->pHead) = arValue;
                pBuffer->pHead += sizeof(T);
            }
        }
        else
        {
            eError = WriteBytes(sizeof(T), &arValue);
        }
        return eError;
    }

    template <class T>
    BSStorageDefs::ErrorCode Write(T aValue);

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(unsigned __int64 auiSize);

public:
    unsigned int uiRefCount;                       // 0x08 (BSIntrusiveRefCounted)
    BSStorageDefs::StreamBuffer* upStreamBuffer;   // 0x10
    bool UseStreamBuffer;                          // 0x18
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

// A hash map from a key to a value: entries are 16 bytes, a free entry has no next pointer.
// src: PC_PDB_2019 (BSTHashMap<unsigned int,bool>, 48 bytes; layout from its use)
template <class Key, class Value>
class BSTHashMap
{
public:
    struct Entry
    {
        Key key;          // 0x00
        Value value;      // 0x04
        Entry* pNext;     // 0x08
    };

    class const_iterator
    {
    public:
        const_iterator() : pEntry(0), pEnd(0) {}
        void SkipEmpty()
        {
            while (!IsValid())
                ++pEntry;
        }
        bool IsValid() const { return pEntry >= pEnd || pEntry->pNext; }
        bool operator!=(const const_iterator& arRhs) const { return pEntry != arRhs.pEntry; }
        const_iterator& operator++()
        {
            ++pEntry;
            while (!IsValid())
                ++pEntry;
            return *this;
        }
        const Entry* operator->() const { return pEntry; }

        const Entry* pEntry;
        const Entry* pEnd;
    };

    unsigned int size() const { return uiCapacity - uiFree; }

    const_iterator begin() const
    {
        const_iterator it;
        if (pEntries)
        {
            it.pEnd = pEntries + uiCapacity;
            it.pEntry = pEntries;
            it.SkipEmpty();
        }
        return it;
    }

    const_iterator end() const
    {
        const_iterator it;
        it.pEntry = pEntries ? pEntries + uiCapacity : 0;
        return it;
    }

    // Visits the entries until the functor stops.
    template <class F>
    __forceinline BSContainer::ForEachResult ForEach(F& arFunctor) const
    {
        const_iterator it = begin();
        const const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (; it != itEnd && eResult == BSContainer::Continue; ++it)
            eResult = arFunctor(it->key, it->value);
        return eResult;
    }

    unsigned __int64 uiPad00;   // 0x00
    unsigned int uiPad08;       // 0x08
    unsigned int uiCapacity;    // 0x0c
    unsigned int uiFree;        // 0x10
    unsigned int uiGood;        // 0x14
    const Entry* pSentinel;     // 0x18
    unsigned __int64 uiPad20;   // 0x20
    Entry* pEntries;            // 0x28
};

namespace GameScript
{
    struct SuspendedScript;

    bool SaveSuspendedScriptArray(BSStorage& arStorage, const BSTArray<SuspendedScript>& arArray);

    namespace
    {
        // Writes each finished item and whether it is done; remembers whether every write worked.
        struct SaveItemsDoneFunctor
        {
            SaveItemsDoneFunctor(BSStorage& arStorage) : bSuccess(true), rkStorage(&arStorage) {}

            BSContainer::ForEachResult operator()(unsigned int auiItem, bool abDone);

            bool bSuccess;          // 0x00
            BSStorage* rkStorage;    // 0x08
        };

        // src: PC_PDB_2019 (WaitingOnQuestStageItemScripts; layout from its use)
        class WaitingOnQuestStageItemScripts
        {
        public:
            bool Save(BSStorage& arkStorage) const;

            char cData00[8];
            BSTArray<SuspendedScript> SuspendedScripts;   // 0x08
            BSTHashMap<unsigned int, bool> ItemsDone;     // 0x20
            unsigned int uiStage;                         // 0x50 (name assumed)
        };

        // Saves the waiting scripts, which items are done, and the stage.
        // src: PC_PDB_2019 0x14134bc40
        bool WaitingOnQuestStageItemScripts::Save(BSStorage& arkStorage) const
        {
            if (SaveSuspendedScriptArray(arkStorage, SuspendedScripts))
            {
                const unsigned int uiCount = ItemsDone.size();
                if (arkStorage.WriteValue(uiCount) == BSStorageDefs::kSuccess)
                {
                    SaveItemsDoneFunctor kfunctor(arkStorage);
                    ItemsDone.ForEach(kfunctor);
                    if (!kfunctor.bSuccess || arkStorage.Write(uiStage) != ::BSStorageDefs::NONE)
                        return false;
                    return true;
                }
            }
            return false;
        }
    }
}
}   // namespace ns_GameScript_WaitingOnQuestStageItemScripts_Save

// @f4 0x14134bd90  game/script/eventhandlers/BGSGameScriptQuestCallbackMgr.cpp:221
namespace ns_GameScript_WaitingOnQuestStageItemScripts_Load {
namespace BSStorageDefs
{
    enum ErrorCode { kSuccess };
    enum SeekMode : int;
}

class BSStorage : public BSIntrusiveRefCounted {
public:
    virtual ~BSStorage();
    virtual uint64_t GetSize() const;
    virtual uint64_t GetPosition() const;
    virtual BSStorageDefs::ErrorCode Seek(int64_t, BSStorageDefs::SeekMode) const;
    virtual BSStorageDefs::ErrorCode Read(uint64_t, uint8_t*) const;
    virtual BSStorageDefs::ErrorCode Write(uint64_t, const uint8_t*);

    // Reads into raw storage first, so a failed read leaves the destination alone.
    template <class T> BSStorageDefs::ErrorCode Read(T& arValue) const
    {
        __declspec(align(8)) uint8_t aucBuffer[sizeof(T)];
        const BSStorageDefs::ErrorCode eResult = Read(sizeof(T), aucBuffer);
        if (eResult == BSStorageDefs::kSuccess)
            arValue = *reinterpret_cast<T*>(aucBuffer);
        return eResult;
    }
    BSStorageDefs::ErrorCode Read(bool& arValue) const
    {
        uint8_t ucValue;
        const BSStorageDefs::ErrorCode eResult = Read(sizeof(ucValue), &ucValue);
        if (eResult == BSStorageDefs::kSuccess)
            arValue = ucValue != 0;
        return eResult;
    }

    void* upStreamBuffer;
    bool UseStreamBuffer;
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& auiCRC, unsigned int auiData, unsigned int auiSeed);
}


// The insert and the rehash of BSTScatterTable<unsigned int, bool>.
bool BSTScatterTableKernel_SetAt_bool_NoOpPreviousValueFunctor(void* apTable, void* apEntries, unsigned int auiHash, const unsigned int* apKey, const bool* apValue,
                   const NoOpPreviousValueFunctor* apFunctor);
void BSTScatterTableBase_Rehash_uint_bool(void* apTable);

// Which items of which quest stage are done: BSTScatterTable<unsigned int, bool>.
struct BSTScatterTableBase
{
    uint8_t unknown000[0x20];
    void* pTable;

    // Adds or replaces an entry, growing the table until the entry fits.
    void SetAt(unsigned int auiHashKey, const unsigned int& arKey, const bool& arValue)
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, auiHashKey, 0);
        const unsigned int uiHash = uiCRC;
        NoOpPreviousValueFunctor kFunctor;
        while (!BSTScatterTableKernel_SetAt_bool_NoOpPreviousValueFunctor(this, pTable, uiHash, &arKey, &arValue, &kFunctor))
            BSTScatterTableBase_Rehash_uint_bool(this);
    }
};

bool GameScript_LoadSuspendedScriptArray(const BSStorage& akStorage, void* apScripts);

namespace GameScript
{
    namespace
    {
        struct WaitingOnQuestStageItemScripts
        {
            uint8_t unknown000[8];
            uint8_t kScripts[0x20];
            BSTScatterTableBase kItemsDone;
            unsigned int uiItemsLeft;

            bool Load(BSStorage const& akStorage);
        };

        // Reads back the waiting scripts, the state of each stage item and the number of items left.
        // src: PC_PDB_2019 0x14134bd90
        bool WaitingOnQuestStageItemScripts::Load(BSStorage const& akStorage)
        {
            unsigned int uicount = 0;
            unsigned int uistageNum;
            bool bSuccess;
            if (GameScript_LoadSuspendedScriptArray(akStorage, kScripts) && akStorage.Read(uicount) == ::BSStorageDefs::NONE)
                bSuccess = true;
            else
                bSuccess = false;

            for (unsigned int uicurItem = 0; uicurItem < uicount && bSuccess; ++uicurItem)
            {
                unsigned int uiKey;
                bool bItemDone;
                bSuccess = akStorage.Read(uistageNum) == BSStorageDefs::kSuccess &&
                           (uiKey = uistageNum, akStorage.Read(bItemDone) == BSStorageDefs::kSuccess);
                if (bSuccess)
                    kItemsDone.SetAt(uistageNum, uiKey, bItemDone);
            }

            if (bSuccess && akStorage.Read(uiItemsLeft) == ::BSStorageDefs::NONE)
                return true;
            return false;
        }
    }
}
}   // namespace ns_GameScript_WaitingOnQuestStageItemScripts_Load

// @f4 0x14134bf40  game/script/eventhandlers/BGSGameScriptQuestCallbackMgr.cpp:152
namespace ns_BGSGameScriptQuestCallbackMgr_lambda_9e2af23d_operator_call {
namespace BSCRC32 {
void GenerateCRC(unsigned int& aruiCRC, unsigned int auiData, unsigned int auiSeed);
}

// A hash table from a number to a flag, with its entries kept in one block.
class BSTDefaultScatterTable_unsigned_int_bool {
public:
    struct Entry;
    struct NoOpPreviousValueFunctor {
    };

    bool BSTScatterTableKernel_SetAt_bool_NoOpPreviousValueFunctor(Entry* apEntries, unsigned int auiHash, const unsigned int& akKey, const bool& akValue, NoOpPreviousValueFunctor& arFunctor);
    void BSTScatterTableBase_Rehash_uint_bool();

    static unsigned int GetHash(const unsigned int& akKey)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, akKey, 0);
        return uiHash;
    }

    void SetAt(const unsigned int& akKey, const bool& akValue)
    {
        const unsigned int uiHash = GetHash(akKey);
        NoOpPreviousValueFunctor kFunctor;
        while (!BSTScatterTableKernel_SetAt_bool_NoOpPreviousValueFunctor(pTable, uiHash, akKey, akValue, kFunctor)) {
            BSTScatterTableBase_Rehash_uint_bool();
        }
    }

    uint64_t unk00;
    uint64_t unk08;
    uint64_t pTerminator;
    uint64_t unk18;
    Entry* pTable;
};

// The object the callback belongs to.
struct CallbackOwner {
    char unk00[0x28];
    BSTDefaultScatterTable_unsigned_int_bool m_Flags;
    unsigned int uiItemsLeft;
};

// What is visited; only the byte used as the key is named.
struct TESQuestStageItem {
    char unk00[0x15];
    unsigned char ucIndex;
};

// Stands for the unnamed function object of the game: counts the item and records its index with the flag off.
struct RecordItemFunctor {
    int operator()(const TESQuestStageItem* apItem) const;

    CallbackOwner* __this;
};

// src: PC_PDB_2019 0x14134bf40
int RecordItemFunctor::operator()(const TESQuestStageItem* apItem) const
{
    ++__this->uiItemsLeft;
    __this->m_Flags.SetAt(apItem->ucIndex, false);
    return 1;
}
}   // namespace ns_BGSGameScriptQuestCallbackMgr_lambda_9e2af23d_operator_call

// @f4 0x14134c1a0  game/script/eventhandlers/BGSGameScriptQuestCallbackMgr.cpp:403
namespace ns_GameScript_QuestMgrInternal_WaitingOnQuestStartScripts_Save {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

namespace BSStorageDefs
{
	enum ErrorCode
	{
		kSuccess = 0
	};

	struct StreamBuffer
	{
		char* pBegin;
		char* pEnd;
		char* pCurrent;
	};
}

class BSStorage
{
public:
	virtual ~BSStorage();
	virtual void GetSize();
	virtual void GetPosition();
	virtual void Seek();
	virtual void Read();
	virtual BSStorageDefs::ErrorCode Write(size_t aNumBytes, const void* apData);

	template <class T> __forceinline BSStorageDefs::ErrorCode WriteData(T aData)
	{
		BSStorageDefs::ErrorCode eResult;
		if (UseStreamBuffer && upStreamBuffer)
		{
			eResult = BSStorage_PrepareStreamBuffer(sizeof(T));
			if (eResult == BSStorageDefs::kSuccess)
			{
				BSStorageDefs::StreamBuffer* pBuffer = upStreamBuffer.get();
				*(T*)pBuffer->pCurrent = aData;
				pBuffer->pCurrent += sizeof(T);
			}
		}
		else
			eResult = Write(sizeof(T), &aData);
		return eResult;
	}

protected:
	BSStorageDefs::ErrorCode BSStorage_PrepareStreamBuffer(size_t aNumBytes);

	unsigned int uiRefCount;
	std::unique_ptr<BSStorageDefs::StreamBuffer> upStreamBuffer;
	bool UseStreamBuffer;
};

namespace GameScript
{
	namespace QuestMgrInternal
	{
		struct ScriptWithStage
		{
			bool GameScript_ScriptWithStage_Save(BSStorage& arStorage) const;

			char pad[0x18];
		};

		struct ScriptIterator
		{
			ScriptIterator(ScriptWithStage* ap) : p(ap) {}
			bool operator!=(const ScriptIterator& o) const { return p != o.p; }
			void operator++() { ++p; }
			ScriptWithStage& operator*() const { return *p; }
			ScriptWithStage* p;
		};

		struct ScriptArray : BSTArrayHeapAllocator, BSTArrayBase
		{
			ScriptIterator begin() const { return ScriptIterator(!size ? 0 : (ScriptWithStage*)data); }
			ScriptIterator end() const { return ScriptIterator(!size ? 0 : (ScriptWithStage*)data + size); }
		};

		__forceinline bool SaveScripts(const ScriptArray& arArray, BSStorage& arStorage)
		{
			bool bSaved = true;
			ScriptIterator it = arArray.begin();
			ScriptIterator itEnd = arArray.end();
			if (it != itEnd)
			{
				bSaved = true;
				do
				{
					if (!(*it).GameScript_ScriptWithStage_Save(arStorage))
					{
						bSaved = false;
						break;
					}
					++it;
				} while (it != itEnd);
			}
			return bSaved;
		}
		class WaitingOnProcessEventScripts
		{
		public:
			bool Save(BSStorage& arkStorage) const;

			unsigned int uiRefCount;
			ScriptArray kScripts;
		};

		// src: PC_PDB_2019 0x14134c1a0 (Game/Script/EventHandlers/BGSGameScriptQuestCallbackMgr.cpp)
		bool WaitingOnProcessEventScripts::Save(BSStorage& arkStorage) const
		{
			bool bResult = arkStorage.WriteData(kScripts.size) == BSStorageDefs::kSuccess;
			if (bResult)
				bResult = SaveScripts(kScripts, arkStorage);
			return bResult;
		}
	}
}
}   // namespace ns_GameScript_QuestMgrInternal_WaitingOnQuestStartScripts_Save

// @f4 0x14134c840  game/script/eventhandlers/BGSGameScriptQuestCallbackMgr.cpp:513
namespace ns_GameScript_QuestMgrInternal_WaitingOnQuestStageScripts_Save {
// The growable byte buffer owned by a stream.  src: the vtable layout in the executable
struct StreamBuffer {
    uint8_t* Capacity;   // +0x00
    uint8_t* Buffer;     // +0x08
    uint8_t* pHead;     // +0x10
};

struct BSStorage;

struct StreamVtbl {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    uint32_t (*write)(BSStorage* self, uint32_t size, void* data);  // +0x28
};

struct BSStorage {
    StreamVtbl* vtbl;     // +0x00
    uint32_t uiRefCount;
    uint32_t unk0C;
    StreamBuffer* upStreamBuffer; // +0x10
    bool UseStreamBuffer;          // +0x18
};

// The per-context record that tracks pending writes.  src: modding community
struct WriteRecord {
    uint32_t field00;   // +0x00
    uint32_t uiSize;   // +0x04
    uint32_t uiFree;   // +0x08
    uint32_t uiLastFree;   // +0x0C
    uint32_t field10;   // +0x10
    uint32_t field14;   // +0x14
    uint32_t field18;   // +0x18
    uint32_t field1C;   // +0x1C
    void* pTable;      // +0x20
};

struct WaitingOnQuestStageScripts {
    uint64_t unk00;
    uint64_t unk08;
    WriteRecord record; // +0x10
    bool Save(BSStorage* stream);
};

struct NotifyArgs {
    bool bSuccess;     // +0x00
    bool bKeyIsFormID;     // +0x01
    uint16_t unk02;
    uint32_t unk04;
    BSStorage* rkStorage; // +0x08
};

uint32_t BSStorage_PrepareStreamBuffer(BSStorage* stream, uint32_t size);
uint32_t BSTScatterTableBase_ForEachImpl_WaitingOnQuestStageItemScripts(WriteRecord* record, NotifyArgs* args);

bool WaitingOnQuestStageScripts::Save(BSStorage* arkStorage) {
    WriteRecord* rec = &record;
    uint32_t value = rec->uiSize - rec->uiFree;
    uint32_t r;

    if (arkStorage->UseStreamBuffer && arkStorage->upStreamBuffer) {
        r = BSStorage_PrepareStreamBuffer(arkStorage, 4);
        if (r == 0) {
            StreamBuffer* buf = arkStorage->upStreamBuffer;
            *(uint32_t*)buf->pHead = value;
            buf->pHead += 4;
        }
    } else {
        r = arkStorage->vtbl->write(arkStorage, 4, &value);
    }

    bool bretVal = (r == 0);
    if (bretVal) {
        NotifyArgs kfunctor;
        kfunctor.bSuccess = true;
        kfunctor.bKeyIsFormID = false;
        kfunctor.rkStorage = arkStorage;
        BSTScatterTableBase_ForEachImpl_WaitingOnQuestStageItemScripts(rec, &kfunctor);
        bretVal = kfunctor.bSuccess;
    }
    return bretVal;
}
}   // namespace ns_GameScript_QuestMgrInternal_WaitingOnQuestStageScripts_Save

// @f4 0x14134cc90  game/script/eventhandlers/BGSGameScriptQuestCallbackMgr.cpp:592
namespace ns_GameScript_QuestMgrInternal_WaitingOnProcessEventScripts_Save {
namespace BSStorageDefs
{
	enum ErrorCode
	{
		kSuccess = 0
	};

	struct StreamBuffer
	{
		char* pBegin;
		char* pEnd;
		char* pCurrent;
	};
}

class BSStorage
{
public:
	virtual ~BSStorage();
	virtual void GetSize();
	virtual void GetPosition();
	virtual void Seek();
	virtual void Read();
	virtual BSStorageDefs::ErrorCode Write(size_t aNumBytes, const void* apData);

	template <class T> __forceinline BSStorageDefs::ErrorCode WriteData(T aData)
	{
		BSStorageDefs::ErrorCode eResult;
		if (UseStreamBuffer && upStreamBuffer)
		{
			eResult = BSStorage_PrepareStreamBuffer(sizeof(T));
			if (eResult == BSStorageDefs::kSuccess)
			{
				BSStorageDefs::StreamBuffer* pBuffer = upStreamBuffer.get();
				*(T*)pBuffer->pCurrent = aData;
				pBuffer->pCurrent += sizeof(T);
			}
		}
		else
			eResult = Write(sizeof(T), &aData);
		return eResult;
	}

protected:
	BSStorageDefs::ErrorCode BSStorage_PrepareStreamBuffer(size_t aNumBytes);

	unsigned int uiRefCount;
	std::unique_ptr<BSStorageDefs::StreamBuffer> upStreamBuffer;
	bool UseStreamBuffer;
};

namespace GameScript
{
	namespace QuestMgrInternal
	{
		struct ScriptWithStage
		{
			bool GameScript_ScriptWithStage_Save(BSStorage& arStorage) const;

			char pad[0x18];
		};

		struct ScriptIterator
		{
			ScriptIterator(ScriptWithStage* ap) : p(ap) {}
			bool operator!=(const ScriptIterator& o) const { return p != o.p; }
			void operator++() { ++p; }
			ScriptWithStage& operator*() const { return *p; }
			ScriptWithStage* p;
		};

		struct ScriptArray : BSTArrayHeapAllocator, BSTArrayBase
		{
			ScriptIterator begin() const { return ScriptIterator(!size ? 0 : (ScriptWithStage*)data); }
			ScriptIterator end() const { return ScriptIterator(!size ? 0 : (ScriptWithStage*)data + size); }
		};

		__forceinline bool SaveScripts(const ScriptArray& arArray, BSStorage& arStorage)
		{
			bool bSaved = true;
			ScriptIterator it = arArray.begin();
			ScriptIterator itEnd = arArray.end();
			if (it != itEnd)
			{
				bSaved = true;
				do
				{
					if (!(*it).GameScript_ScriptWithStage_Save(arStorage))
					{
						bSaved = false;
						break;
					}
					++it;
				} while (it != itEnd);
			}
			return bSaved;
		}
		class WaitingOnProcessEventScripts
		{
		public:
			bool Save(BSStorage& arkStorage) const;

			unsigned int uiRefCount;
			ScriptArray kScripts;
		};

		// src: PC_PDB_2019 0x14134cc90 (Game/Script/EventHandlers/BGSGameScriptQuestCallbackMgr.cpp)
		bool WaitingOnProcessEventScripts::Save(BSStorage& arkStorage) const
		{
			bool bResult = arkStorage.WriteData(kScripts.size) == BSStorageDefs::kSuccess;
			if (bResult)
				bResult = SaveScripts(kScripts, arkStorage);
			return bResult;
		}
	}
}
}   // namespace ns_GameScript_QuestMgrInternal_WaitingOnProcessEventScripts_Save

// @f4 0x14134d000  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSGameScriptQuestCallbackMgr_lambda_bf689864_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool BGSGameScriptQuestCallbackMgr_lambda_bf689864_operator_call(HandleOwner* owner, layout::BSResource_RHandleType_Entry_BSAnimationDBData* aHandle)
{
    void* entry = aHandle->pEntry;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData((char*)BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_BGSGameScriptQuestCallbackMgr_lambda_bf689864_operator_call

// @f4 0x14134d080  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSGameScriptQuestCallbackMgr_lambda_405f8d89_operator_call {
struct Object;

// Receives the forwarded events.
struct EventSource
{
    void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(Object* object, uint32_t value);
};

struct Manager
{
    uint8_t               unk000[0x200];
    EventSource source; // 0x200
};

extern Manager* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

struct Event
{
    uint32_t value; // 0x00
};

// Forwards the event to the manager when the object is set; always returns false.
bool BGSGameScriptQuestCallbackMgr_lambda_405f8d89_operator_call(const Event* event, Object* const* aHandle)
{
    if (*aHandle)
    {
        BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->source.BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(*aHandle, event->value);
    }
    return false;
}
}   // namespace ns_BGSGameScriptQuestCallbackMgr_lambda_405f8d89_operator_call

// @f4 0x14134d110  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSGameScriptQuestCallbackMgr_lambda_a426612e_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSGameScriptQuestCallbackMgr_lambda_a426612e_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSGameScriptQuestCallbackMgr_lambda_a426612e_operator_call

// @f4 0x14134d160  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSGameScriptQuestCallbackMgr_lambda_a426612e_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSGameScriptQuestCallbackMgr_lambda_a426612e_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSGameScriptQuestCallbackMgr_lambda_a426612e_helper_func_cdecl

// @f4 0x14134d1e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSGameScriptQuestCallbackMgr_lambda_e8a07b93_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSGameScriptQuestCallbackMgr_lambda_e8a07b93_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSGameScriptQuestCallbackMgr_lambda_e8a07b93_operator_call

// @f4 0x14134d200  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSGameScriptQuestCallbackMgr_lambda_e8a07b93_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool BGSGameScriptQuestCallbackMgr_lambda_e8a07b93_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSGameScriptQuestCallbackMgr_lambda_e8a07b93_helper_func_cdecl

// @f4 0x14134d230  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_WaitingOnProcessEventScripts {
struct BSTScatterTableEntry
{
    uint32_t Key;
    uint32_t pad04;
    void* Value;
    BSTScatterTableEntry* pNext;
};

struct HandleMap
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    BSTScatterTableEntry* sentinel;
};

void BSTScatterTableEntry_scalar_deleting_dtor_WaitingOnProcessEventScripts(BSTScatterTableEntry* entry, int flags);

// src: reasoned name (removes the entry with the given key from a chained hash map)
bool RemoveHandleMapEntryByKey(HandleMap* map, BSTScatterTableEntry* apTable, uint32_t auiHashValue, const uint32_t* arKey)
{
    bool removed = false;
    if (apTable) {
        BSTScatterTableEntry* pentry = &apTable[auiHashValue & (map->capacity - 1)];
        if (pentry->pNext) {
            BSTScatterTableEntry* previous = 0;
            do {
                if (pentry->Key == *arKey) {
                    removed = true;
                    BSTScatterTableEntry* pfree = pentry->pNext;
                    if (pfree == map->sentinel) {
                        if (previous)
                            previous->pNext = map->sentinel;
                        BSTScatterTableEntry_scalar_deleting_dtor_WaitingOnProcessEventScripts(pentry, 0);
                    } else {
                        BSTScatterTableEntry_scalar_deleting_dtor_WaitingOnProcessEventScripts(pentry, 0);
                        memcpy_s(pentry, sizeof(BSTScatterTableEntry), pfree, sizeof(BSTScatterTableEntry));
                        pfree->pNext = 0;
                    }
                    ++map->freeCount;
                } else {
                    previous = pentry;
                    pentry = pentry->pNext;
                }
            } while (!removed && pentry != map->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_WaitingOnProcessEventScripts

// @f4 0x14134d320  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_WaitingOnQuestStageItemScripts {
struct Bucket
{
    uint32_t Key;
    void* Value;
    Bucket* pNext;
};

void BSTScatterTableEntry_dtor_WaitingOnQuestStageItemScripts(Bucket*);

struct HandleTable
{
    uint32_t allocatorState;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    Bucket* chainEnd;

    bool BSTScatterTableKernel_ConditionalRemoveAt_WaitingOnQuestStageItemScripts(Bucket* buckets, uint32_t hash, const uint32_t& key);
};

bool HandleTable::BSTScatterTableKernel_ConditionalRemoveAt_WaitingOnQuestStageItemScripts(Bucket* apTable, uint32_t auiHashValue, const uint32_t& arKey)
{
    bool removed = false;
    if (apTable)
    {
        Bucket* pentry = apTable + (size_t(capacity - 1) & auiHashValue);
        if (pentry->pNext)
        {
            uint32_t lookupKey = arKey;
            Bucket* previous = 0;
            do
            {
                if (pentry->Key == lookupKey)
                {
                    Bucket* pfree = pentry->pNext;
                    removed = true;
                    Bucket* end = chainEnd;
                    if (pfree == end)
                    {
                        if (previous)
                            previous->pNext = end;
                        BSTScatterTableEntry_dtor_WaitingOnQuestStageItemScripts(pentry);
                    }
                    else
                    {
                        BSTScatterTableEntry_dtor_WaitingOnQuestStageItemScripts(pentry);
                        memcpy_s(pentry, sizeof(Bucket), pfree, sizeof(Bucket));
                        pfree->pNext = 0;
                    }
                    ++freeCount;
                }
                else
                {
                    previous = pentry;
                    pentry = pentry->pNext;
                }
            } while (!removed && pentry != chainEnd);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_WaitingOnQuestStageItemScripts

// @f4 0x14134d410  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_WaitingOnQuestStageScripts {
struct BSTScatterTableEntry
{
    uint32_t Key;
    uint32_t pad04;
    void* Value;
    BSTScatterTableEntry* pNext;
};

struct HandleMap
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    BSTScatterTableEntry* sentinel;
};

void BSTScatterTableEntry_dtor_WaitingOnQuestStageScripts(BSTScatterTableEntry* entry);

// src: reasoned name (removes the entry with the given key from a chained hash map)
bool RemoveHandleMapEntry(HandleMap* map, BSTScatterTableEntry* apTable, uint32_t auiHashValue, const uint32_t* arKey)
{
    bool removed = false;
    if (apTable) {
        BSTScatterTableEntry* pentry = &apTable[auiHashValue & (map->capacity - 1)];
        if (pentry->pNext) {
            BSTScatterTableEntry* previous = 0;
            do {
                if (pentry->Key == *arKey) {
                    removed = true;
                    BSTScatterTableEntry* pfree = pentry->pNext;
                    if (pfree == map->sentinel) {
                        if (previous)
                            previous->pNext = map->sentinel;
                        BSTScatterTableEntry_dtor_WaitingOnQuestStageScripts(pentry);
                    } else {
                        BSTScatterTableEntry_dtor_WaitingOnQuestStageScripts(pentry);
                        memcpy_s(pentry, sizeof(BSTScatterTableEntry), pfree, sizeof(BSTScatterTableEntry));
                        pfree->pNext = 0;
                    }
                    ++map->freeCount;
                } else {
                    previous = pentry;
                    pentry = pentry->pNext;
                }
            } while (!removed && pentry != map->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_WaitingOnQuestStageScripts

// @f4 0x14134d500  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_WaitingOnQuestStartScripts {
struct BSTScatterTableEntry
{
    uint32_t Key;
    uint32_t pad04;
    void* Value;
    BSTScatterTableEntry* pNext;
};

struct HandleMap
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    BSTScatterTableEntry* sentinel;
};

void BSTScatterTableEntry_scalar_deleting_dtor_WaitingOnQuestStartScripts(BSTScatterTableEntry* entry, int flags);

// src: reasoned name (removes the entry with the given key from a chained hash map)
bool RemoveHandleMapEntryByKey(HandleMap* map, BSTScatterTableEntry* apTable, uint32_t auiHashValue, const uint32_t* arKey)
{
    bool removed = false;
    if (apTable) {
        BSTScatterTableEntry* pentry = &apTable[auiHashValue & (map->capacity - 1)];
        if (pentry->pNext) {
            BSTScatterTableEntry* previous = 0;
            do {
                if (pentry->Key == *arKey) {
                    removed = true;
                    BSTScatterTableEntry* pfree = pentry->pNext;
                    if (pfree == map->sentinel) {
                        if (previous)
                            previous->pNext = map->sentinel;
                        BSTScatterTableEntry_scalar_deleting_dtor_WaitingOnQuestStartScripts(pentry, 0);
                    } else {
                        BSTScatterTableEntry_scalar_deleting_dtor_WaitingOnQuestStartScripts(pentry, 0);
                        memcpy_s(pentry, sizeof(BSTScatterTableEntry), pfree, sizeof(BSTScatterTableEntry));
                        pfree->pNext = 0;
                    }
                    ++map->freeCount;
                } else {
                    previous = pentry;
                    pentry = pentry->pNext;
                }
            } while (!removed && pentry != map->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_WaitingOnQuestStartScripts

// @f4 0x14134d640  bscore/BSTArray.h:700
namespace ns_BSTArray_BGSBaseAlias_BSTArrayHeapAllocator_ForEach_lambda_718d91b1 {
struct Item;
struct Context;

uint32_t BGSGameScriptQuestCallbackMgr_lambda_718d91b1_operator_call(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t BSTArray_BGSBaseAlias_BSTArrayHeapAllocator_ForEach_lambda_718d91b1(ItemArray* items, Context* functor)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = BGSGameScriptQuestCallbackMgr_lambda_718d91b1_operator_call(functor, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSBaseAlias_BSTArrayHeapAllocator_ForEach_lambda_718d91b1

// @f4 0x14134d6b0  bscore/BSTArray.h:712
namespace ns_BSTArray_TESQuestStageItem_BSTArrayHeapAllocator_ForEach_lambda_9e2af23d {
struct Item;
struct Context;

uint32_t BGSGameScriptQuestCallbackMgr_lambda_9e2af23d_operator_call(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t BSTArray_TESQuestStageItem_BSTArrayHeapAllocator_ForEach_lambda_9e2af23d(ItemArray* items, Context* functor)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = BGSGameScriptQuestCallbackMgr_lambda_9e2af23d_operator_call(functor, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace ns_BSTArray_TESQuestStageItem_BSTArrayHeapAllocator_ForEach_lambda_9e2af23d

// @f4 0x14134d770  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_UnregisterAliasForEventsFunctor {
struct Entry;
struct Result;
struct Manager;

extern Manager* BSTSingletonSDMBase_pinstanceS_GameVM;

struct IObjectHandlePolicy {
    virtual void Unk00();
    virtual void HandleIsType();
    virtual void GetHandleType();
    virtual void IsHandleLoaded();
    virtual void IsHandleObjectAvailable();
    virtual void ShouldAttemptToCleanHandle();
    virtual void EmptyHandle();
    virtual Result* GetHandleForObject(uint32_t type, Entry* entry);
};

struct BSTArray_BGSBaseAlias_ptr {
    Entry** pBuffer;
    uint32_t iAllocSize;
    uint32_t unk0C;
    uint32_t iSize;

    Entry** At(uint32_t index) const
    {
        Entry** entry = 0;
        if (iSize)
            entry = pBuffer + index;
        return entry;
    }
};

void GameVM_UnregisterForAllEvents_uint64(Manager* manager, Result* result);

// Creates a type-0xA0 object from every entry and hands it to the manager.
uint32_t BSTArray_ForEach_UnregisterAliasForEventsFunctor(BSTArray_BGSBaseAlias_ptr* array, IObjectHandlePolicy** functor)
{
    Entry** it = array->At(0);
    Entry** end = array->At(array->iSize);
    for (; it != end; ++it) {
        if (*it)
            GameVM_UnregisterForAllEvents_uint64(BSTSingletonSDMBase_pinstanceS_GameVM, (*functor)->GetHandleForObject(0xa0, *it));
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_UnregisterAliasForEventsFunctor

// @f4 0x14134d7f0  bscore/BSTArray.h:688
namespace ns_BSTArray_ForEach_ScriptWithStage {
struct ConditionEntry { void* object; void* data; void* pVM; };
struct ConditionArray { BSTArrayHeapAllocator allocator; BSTArrayBase base; };
struct ConditionEvaluation { bool bSuccess; void* rkStorage; };
extern bool GameScript_ScriptWithStage_Save(ConditionEntry*, void*);
// src: reasoned name; visits conditions until the accumulated result fails.
int EvaluateConditionArray(ConditionArray* conditions, ConditionEvaluation* functor)
{
    ConditionEntry* entry = !conditions->base.size ? 0 : static_cast<ConditionEntry*>(conditions->allocator.data);
    ConditionEntry* end = !conditions->base.size ? 0 : static_cast<ConditionEntry*>(conditions->allocator.data) + conditions->base.size;
    if (entry != end) {
    BSContainer::ForEachResult result;
    do {
        functor->bSuccess = functor->bSuccess && GameScript_ScriptWithStage_Save(entry, functor->rkStorage);
        result = functor->bSuccess ? BSContainer::Continue : BSContainer::Stop;
        if (result != BSContainer::Continue)
            break;
        ++entry;
    } while (entry != end);
    return result;
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_ScriptWithStage

// @f4 0x14134d8b0  bscore/BSTScatterTable.h:1520
namespace ns_BSTScatterTableBase_ForEachImpl_WaitingOnProcessEventScripts {
extern "C" {
    bool __fastcall GameScript_WriteFormIDToSave(void* stream, uint32_t key);
    int __fastcall BSStorage_PrepareStreamBuffer(void* stream, uint32_t size);
    bool __fastcall GameScript_QuestMgrInternal_WaitingOnProcessEventScripts_Save(void* val, void* stream);
}

struct StreamBuffer {
    uint64_t Capacity;
    uint64_t Buffer;
    uint8_t* pHead;
};

struct BSStorage {
    virtual void v0();
    virtual void GetSize();
    virtual void GetPosition();
    virtual void Seek();
    virtual void Read();
    virtual int WriteRaw(uint32_t size, const void* data);
    uint64_t f08;
    StreamBuffer* upStreamBuffer;
    bool UseStreamBuffer;

    bool WriteU32(uint32_t v) {
        if (UseStreamBuffer && upStreamBuffer) {
            if (BSStorage_PrepareStreamBuffer(this, 4) != BSStorageDefs::NONE) {
                return false;
            }
            StreamBuffer* b = upStreamBuffer;
            *reinterpret_cast<uint32_t*>(b->pHead) = v;
            b->pHead += 4;
            return true;
        }
        return WriteRaw(4, &v) == 0;
    }
};

struct Ctx {
    bool bSuccess;
    bool bKeyIsFormID;
    uint8_t pad[6];
    BSStorage* rkStorage;
};

struct BSTScatterTableEntry {
    uint32_t Key;
    uint32_t pad;
    void* Value;
    BSTScatterTableEntry* pNext;
};

struct BSTScatterTableBase {
    uint32_t f0;
    uint32_t uiSize;
    uint8_t pad[0x18];
    BSTScatterTableEntry* pTable;

    void ForEachSave(Ctx* ctx);
};

// Iterates occupied hash-table entries and serializes each key and entry value.
// src: reasoned name
void BSTScatterTableBase::ForEachSave(Ctx* aFunctor)
{
    BSTScatterTableEntry* cur = 0;
    BSTScatterTableEntry* end = 0;
    if (pTable) {
        cur = pTable;
        end = pTable + uiSize;
        bool go = true;
        while (go) {
            if (cur >= end || cur->pNext != 0) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
    BSTScatterTableEntry* stop = pTable ? (pTable + uiSize) : 0;
    int cont = 1;
    while (cur != stop && cont == 1) {
        uint32_t k = cur->Key;
        if (aFunctor->bKeyIsFormID) {
            aFunctor->bSuccess = aFunctor->bSuccess && GameScript_WriteFormIDToSave(aFunctor->rkStorage, k);
        } else {
            aFunctor->bSuccess = aFunctor->bSuccess && aFunctor->rkStorage->WriteU32(k);
        }
        aFunctor->bSuccess = aFunctor->bSuccess && cur->Value != 0 && GameScript_QuestMgrInternal_WaitingOnProcessEventScripts_Save(cur->Value, aFunctor->rkStorage);
        cont = aFunctor->bSuccess ? 1 : 0;
        do {
            ++cur;
        } while (cur < end && !cur->pNext);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_WaitingOnProcessEventScripts

// @f4 0x14134da10  bscore/BSTScatterTable.h:1520
namespace ns_BSTScatterTableBase_ForEachImpl_WaitingOnQuestStageItemScripts {
extern "C" {
    bool __fastcall GameScript_WriteFormIDToSave(void* stream, uint32_t key);
    int __fastcall BSStorage_PrepareStreamBuffer(void* stream, uint32_t size);
    bool __fastcall GameScript_WaitingOnQuestStageItemScripts_Save(void* val, void* stream);
}

struct StreamBuffer {
    uint64_t Capacity;
    uint64_t Buffer;
    uint8_t* pHead;
};

struct BSStorage {
    virtual void v0();
    virtual void GetSize();
    virtual void GetPosition();
    virtual void Seek();
    virtual void Read();
    virtual int WriteRaw(uint32_t size, const void* data);
    uint64_t f08;
    StreamBuffer* upStreamBuffer;
    bool UseStreamBuffer;

    bool WriteU32(uint32_t v) {
        if (UseStreamBuffer && upStreamBuffer) {
            if (BSStorage_PrepareStreamBuffer(this, 4) != BSStorageDefs::NONE) {
                return false;
            }
            StreamBuffer* b = upStreamBuffer;
            *reinterpret_cast<uint32_t*>(b->pHead) = v;
            b->pHead += 4;
            return true;
        }
        return WriteRaw(4, &v) == 0;
    }
};

struct Ctx {
    bool bSuccess;
    bool bKeyIsFormID;
    uint8_t pad[6];
    BSStorage* rkStorage;
};

struct Entry {
    uint32_t Key;
    uint32_t pad;
    void* Value;
    Entry* pNext;
};

struct Table {
    uint32_t f0;
    uint32_t uiSize;
    uint8_t pad[0x18];
    Entry* pTable;

    void ForEachSave(Ctx* ctx);
};

// Iterates occupied hash-table entries and serializes each key and entry value.
// src: PC_PDB_2019 0x14134da10
void Table::ForEachSave(Ctx* aFunctor)
{
    Entry* cur = 0;
    Entry* end = 0;
    if (pTable) {
        cur = pTable;
        end = pTable + uiSize;
        bool go = true;
        while (go) {
            if (cur >= end || cur->pNext != 0) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
    Entry* stop = pTable ? (pTable + uiSize) : 0;
    int cont = 1;
    while (cur != stop && cont == 1) {
        uint32_t k = cur->Key;
        if (aFunctor->bKeyIsFormID) {
            aFunctor->bSuccess = aFunctor->bSuccess && GameScript_WriteFormIDToSave(aFunctor->rkStorage, k);
        } else {
            aFunctor->bSuccess = aFunctor->bSuccess && aFunctor->rkStorage->WriteU32(k);
        }
        aFunctor->bSuccess = aFunctor->bSuccess && cur->Value != 0 && GameScript_WaitingOnQuestStageItemScripts_Save(cur->Value, aFunctor->rkStorage);
        cont = aFunctor->bSuccess ? 1 : 0;
        do {
            ++cur;
        } while (cur < end && !cur->pNext);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_WaitingOnQuestStageItemScripts

// @f4 0x14134db70  bscore/BSTScatterTable.h:1520
namespace ns_BSTScatterTableBase_ForEachImpl_WaitingOnQuestStageScripts {
extern "C" {
    bool __fastcall GameScript_WriteFormIDToSave(void* stream, uint32_t key);
    int __fastcall BSStorage_PrepareStreamBuffer(void* stream, uint32_t size);
    bool __fastcall GameScript_QuestMgrInternal_WaitingOnQuestStageScripts_Save(void* val, void* stream);
}

struct StreamBuffer {
    uint64_t Capacity;
    uint64_t Buffer;
    uint8_t* pHead;
};

struct BSStorage {
    virtual void v0();
    virtual void GetSize();
    virtual void GetPosition();
    virtual void Seek();
    virtual void Read();
    virtual int WriteRaw(uint32_t size, const void* data);
    uint64_t f08;
    StreamBuffer* upStreamBuffer;
    bool UseStreamBuffer;

    bool WriteU32(uint32_t v) {
        if (UseStreamBuffer && upStreamBuffer) {
            if (BSStorage_PrepareStreamBuffer(this, 4) != BSStorageDefs::NONE) {
                return false;
            }
            StreamBuffer* b = upStreamBuffer;
            *reinterpret_cast<uint32_t*>(b->pHead) = v;
            b->pHead += 4;
            return true;
        }
        return WriteRaw(4, &v) == 0;
    }
};

struct Ctx {
    bool bSuccess;
    bool bKeyIsFormID;
    uint8_t pad[6];
    BSStorage* rkStorage;
};

struct BSTScatterTableEntry {
    uint32_t Key;
    uint32_t pad;
    void* Value;
    BSTScatterTableEntry* pNext;
};

struct BSTScatterTableBase {
    uint32_t f0;
    uint32_t uiSize;
    uint8_t pad[0x18];
    BSTScatterTableEntry* pTable;

    void ForEachSave(Ctx* ctx);
};

// Iterates occupied hash-table entries and serializes each key and entry value.
// src: PC_PDB_2019 0x14134db70
void BSTScatterTableBase::ForEachSave(Ctx* aFunctor)
{
    BSTScatterTableEntry* cur = 0;
    BSTScatterTableEntry* end = 0;
    if (pTable) {
        cur = pTable;
        end = pTable + uiSize;
        bool go = true;
        while (go) {
            if (cur >= end || cur->pNext != 0) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
    BSTScatterTableEntry* stop = pTable ? (pTable + uiSize) : 0;
    int cont = 1;
    while (cur != stop && cont == 1) {
        uint32_t k = cur->Key;
        if (aFunctor->bKeyIsFormID) {
            aFunctor->bSuccess = aFunctor->bSuccess && GameScript_WriteFormIDToSave(aFunctor->rkStorage, k);
        } else {
            aFunctor->bSuccess = aFunctor->bSuccess && aFunctor->rkStorage->WriteU32(k);
        }
        aFunctor->bSuccess = aFunctor->bSuccess && cur->Value != 0 && GameScript_QuestMgrInternal_WaitingOnQuestStageScripts_Save(cur->Value, aFunctor->rkStorage);
        cont = aFunctor->bSuccess ? 1 : 0;
        do {
            ++cur;
        } while (cur < end && !cur->pNext);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_WaitingOnQuestStageScripts

// @f4 0x14134dcd0  bscore/BSTScatterTable.h:1520
namespace ns_BSTScatterTableBase_ForEachImpl_WaitingOnQuestStartScripts {
extern "C" {
    bool __fastcall GameScript_WriteFormIDToSave(void* stream, uint32_t key);
    int __fastcall BSStorage_PrepareStreamBuffer(void* stream, uint32_t size);
    bool __fastcall GameScript_QuestMgrInternal_WaitingOnQuestStartScripts_Save(void* val, void* stream);
}

struct StreamBuffer {
    uint64_t Capacity;
    uint64_t Buffer;
    uint8_t* pHead;
};

struct BSStorage {
    virtual void v0();
    virtual void GetSize();
    virtual void GetPosition();
    virtual void Seek();
    virtual void Read();
    virtual int WriteRaw(uint32_t size, const void* data);
    uint64_t f08;
    StreamBuffer* upStreamBuffer;
    bool UseStreamBuffer;

    bool WriteU32(uint32_t v) {
        if (UseStreamBuffer && upStreamBuffer) {
            if (BSStorage_PrepareStreamBuffer(this, 4) != BSStorageDefs::NONE) {
                return false;
            }
            StreamBuffer* b = upStreamBuffer;
            *reinterpret_cast<uint32_t*>(b->pHead) = v;
            b->pHead += 4;
            return true;
        }
        return WriteRaw(4, &v) == 0;
    }
};

struct Ctx {
    bool bSuccess;
    bool bKeyIsFormID;
    uint8_t pad[6];
    BSStorage* rkStorage;
};

struct BSTScatterTableEntry {
    uint32_t Key;
    uint32_t pad;
    void* Value;
    BSTScatterTableEntry* pNext;
};

struct BSTScatterTableBase {
    uint32_t f0;
    uint32_t uiSize;
    uint8_t pad[0x18];
    BSTScatterTableEntry* pTable;

    void ForEachSave(Ctx* ctx);
};

// Iterates occupied hash-table entries and serializes each key and entry value.
// src: PC_PDB_2019 0x14134dcd0
void BSTScatterTableBase::ForEachSave(Ctx* aFunctor)
{
    BSTScatterTableEntry* cur = 0;
    BSTScatterTableEntry* end = 0;
    if (pTable) {
        cur = pTable;
        end = pTable + uiSize;
        bool go = true;
        while (go) {
            if (cur >= end || cur->pNext != 0) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
    BSTScatterTableEntry* stop = pTable ? (pTable + uiSize) : 0;
    int cont = 1;
    while (cur != stop && cont == 1) {
        uint32_t k = cur->Key;
        if (aFunctor->bKeyIsFormID) {
            aFunctor->bSuccess = aFunctor->bSuccess && GameScript_WriteFormIDToSave(aFunctor->rkStorage, k);
        } else {
            aFunctor->bSuccess = aFunctor->bSuccess && aFunctor->rkStorage->WriteU32(k);
        }
        aFunctor->bSuccess = aFunctor->bSuccess && cur->Value != 0 && GameScript_QuestMgrInternal_WaitingOnQuestStartScripts_Save(cur->Value, aFunctor->rkStorage);
        cont = aFunctor->bSuccess ? 1 : 0;
        do {
            ++cur;
        } while (cur < end && !cur->pNext);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_WaitingOnQuestStartScripts

// @f4 0x14134de30  bscore/BSTScatterTable.h:1520
namespace ns_BSTScatterTableBase_ForEachImpl_SaveItemsDoneFunctor {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    Stop,
    Continue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return Continue;
    }
};
}


// A hash table: ids to done flags.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class DoneTable {
public:
    struct Entry {
        uint32_t Key;
        bool Value;
        Entry* pNext;
    };

    // BSTScatterTableBase<...>::ForEachImpl<GameScript::`anonymous_namespace'::SaveItemsDoneFunctor>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_SaveItemsDoneFunctor(F& functor);

    uint32_t pad00;
    uint32_t uiSize;
    uint8_t pad08[0x18];
    Entry* pTable;
};

namespace GameScript {
namespace {
// Saves each done flag.  src: modding community (Buffout 4 PDB, name)
struct SaveItemsDoneFunctor {
    // SaveItemsDoneFunctor::operator()  // src: modding community (Buffout 4 PDB)
    BSContainer::ForEachResult GameScript_SaveItemsDoneFunctor_operator_call(uint32_t key, bool value);

    BSContainer::ForEachResult operator()(uint32_t& key, bool& value) { return GameScript_SaveItemsDoneFunctor_operator_call(key, value); }
};
}
}

// Calls the functor on each used entry until it says to stop.
template <>
void DoneTable::BSTScatterTableBase_ForEachImpl_SaveItemsDoneFunctor<GameScript::SaveItemsDoneFunctor>(GameScript::SaveItemsDoneFunctor& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (pTable) {
        last = pTable + uiSize;
        entry = pTable;
        bool found = false;
        while (!found && entry < last) {
            if (entry->pNext) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = pTable ? pTable + uiSize : 0;
    BSContainer::ForEachResult result = BSContainer::Continue;
    while (entry != stop && result == BSContainer::Continue) {
        result = functor(entry->Key, entry->Value);
        do {
            ++entry;
        } while (entry < last && !entry->pNext);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_SaveItemsDoneFunctor

// @f4 0x14134dee0  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr {
extern "C" void BSTSmartPointer_operator_assign_BGSGameScriptQuestCallbackMgr(void* dst, void* src);
struct BSTScatterTableEntry {
    uint32_t Key;
    uint32_t pad4;
    uint64_t Value;
    BSTScatterTableEntry* pNext;
};
struct BSTScatterTableKernel {
    uint32_t pad0;
    uint32_t uiSize;
    void* pad8;
    BSTScatterTableEntry* pTerminator;
};
bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr(BSTScatterTableKernel* t, BSTScatterTableEntry* apTable, uint32_t auiHashValue, uint32_t* aKey, void* aValue) {
    BSTScatterTableEntry* found = 0;
    if (apTable) {
        BSTScatterTableEntry* e = &apTable[auiHashValue & (t->uiSize - 1)];
        if (e && e->pNext) {
            uint32_t k = *aKey;
            do {
                if (e->Key == k) {
                    found = e;
                    break;
                }
                e = e->pNext;
            } while (e && e != t->pTerminator);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        BSTSmartPointer_operator_assign_BGSGameScriptQuestCallbackMgr(aValue, &found->Value);
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr

// @f4 0x14134df50  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_2 {
extern "C" void BSTSmartPointer_operator_assign_BGSGameScriptQuestCallbackMgr_3(void* dst, void* src);
struct Entry {
    uint32_t Key;
    uint32_t pad4;
    uint64_t Value;
    Entry* pNext;
};
struct Table {
    uint32_t pad0;
    uint32_t uiSize;
    void* pad8;
    Entry* pTerminator;
};
bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_2(Table* t, Entry* apTable, uint32_t auiHashValue, uint32_t* aKey, void* aValue) {
    Entry* found = 0;
    if (apTable) {
        Entry* e = &apTable[auiHashValue & (t->uiSize - 1)];
        if (e && e->pNext) {
            uint32_t k = *aKey;
            do {
                if (e->Key == k) {
                    found = e;
                    break;
                }
                e = e->pNext;
            } while (e && e != t->pTerminator);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        BSTSmartPointer_operator_assign_BGSGameScriptQuestCallbackMgr_3(aValue, &found->Value);
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_2

// @f4 0x14134dfc0  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_3 {
extern "C" void BSTSmartPointer_operator_assign_BGSGameScriptQuestCallbackMgr_5(void* dst, void* src);
struct BSTScatterTableEntry {
    uint32_t Key;
    uint32_t pad4;
    uint64_t Value;
    BSTScatterTableEntry* pNext;
};
struct BSTScatterTableKernel {
    uint32_t pad0;
    uint32_t uiSize;
    void* pad8;
    BSTScatterTableEntry* pTerminator;
};
bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_3(BSTScatterTableKernel* t, BSTScatterTableEntry* apTable, uint32_t auiHashValue, uint32_t* aKey, void* aValue) {
    BSTScatterTableEntry* found = 0;
    if (apTable) {
        BSTScatterTableEntry* e = &apTable[auiHashValue & (t->uiSize - 1)];
        if (e && e->pNext) {
            uint32_t k = *aKey;
            do {
                if (e->Key == k) {
                    found = e;
                    break;
                }
                e = e->pNext;
            } while (e && e != t->pTerminator);
        }
    }
    bool result = (found != 0);
    if (result) {
        BSTSmartPointer_operator_assign_BGSGameScriptQuestCallbackMgr_5(aValue, &found->Value);
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_3

// @f4 0x14134e030  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_4 {
extern "C" void BSTSmartPointer_operator_assign_BGSGameScriptQuestCallbackMgr_7(void* dst, void* src);
struct BSTScatterTableEntry {
    uint32_t Key;
    uint32_t pad4;
    uint64_t Value;
    BSTScatterTableEntry* pNext;
};
struct BSTScatterTableKernel {
    uint32_t pad0;
    uint32_t uiSize;
    void* pad8;
    BSTScatterTableEntry* pTerminator;
};
bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_4(BSTScatterTableKernel* t, BSTScatterTableEntry* apTable, uint32_t auiHashValue, uint32_t* aKey, void* aValue) {
    BSTScatterTableEntry* found = 0;
    if (apTable) {
        BSTScatterTableEntry* e = &apTable[auiHashValue & (t->uiSize - 1)];
        if (e && e->pNext) {
            uint32_t k = *aKey;
            do {
                if (e->Key == k) {
                    found = e;
                    break;
                }
                e = e->pNext;
            } while (e && e != t->pTerminator);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        BSTSmartPointer_operator_assign_BGSGameScriptQuestCallbackMgr_7(aValue, &found->Value);
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_4

// @f4 0x14134e0a0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_WaitingOnProcessEventScripts {
extern "C" void BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct BSTScatterTableBase {
    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    uint8_t unk10[0x10];
    void* pTable;
};

struct Entry {
    uint8_t unk00[8];
    void* unk08;
    void* unk10;
};

struct Ref {
    volatile long refCount;
};

extern "C" uint32_t BSTScatterTableBase_KillTable_WaitingOnProcessEventScripts(BSTScatterTableBase* self, void (*aFunctor)(void*, void**), uint8_t abFreeMemory)
{
    void* pentry = self->pTable;
    uint32_t r14 = 0;
    uint8_t r12 = abFreeMemory;
    if (pentry != nullptr) {
        uint32_t uisize = self->uiSize;
        if (uisize != 0) {
            do {
                --uisize;
                Entry* entry = reinterpret_cast<Entry*>(pentry);
                if (entry->unk10 != nullptr) {
                    aFunctor(entry, &entry->unk08);
                    void* rbx = entry->unk08;
                    entry->unk10 = nullptr;
                    if (rbx != nullptr) {
                        if (_InterlockedDecrement(&reinterpret_cast<Ref*>(rbx)->refCount) == 0) {
                            BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_dtor(reinterpret_cast<uint8_t*>(rbx) + 8);
                            if (MemoryManager_Instance_uiinitFence != 2) {
                                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                            }
                            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, rbx, false);
                        }
                    }
                }
                pentry = reinterpret_cast<uint8_t*>(pentry) + 0x18;
            } while (uisize != 0);
        }
        if (r12 != 0) {
            void* rbx = self->pTable;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, rbx, false);
            self->uiSize = r14;
            self->pTable = nullptr;
        }
    } else {
        self->uiSize = r14;
    }
    uint32_t eax = self->uiSize;
    self->uiFree = eax;
    self->uiLastFree = eax;
    return eax;
}
}   // namespace ns_BSTScatterTableBase_KillTable_WaitingOnProcessEventScripts

// @f4 0x14134e2d0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_WaitingOnQuestStageScripts {
extern char BSTScatterTableKernel_NoOpFunctor_WaitingOnQuestStageItemScripts;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void BSTScatterTableBase_KillTable_WaitingOnQuestStageItemScripts(void* object, void* table, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);

struct GameScript_QuestMgrInternal_WaitingOnQuestStageScripts {
    long uiRefCount;
    long uiQuestFormID;
    void* field_08;
    char payload;
};

struct BSTScatterTableEntry {
    void* field_00;
    GameScript_QuestMgrInternal_WaitingOnQuestStageScripts* Value;
    void* pNext;
};

typedef void (*EntryCallback)(BSTScatterTableEntry* entry, GameScript_QuestMgrInternal_WaitingOnQuestStageScripts** shared);

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* EntryPages_Root_pVoidPrev;
    void* EntryPages_Root_pVoidNext;
    BSTScatterTableEntry* entries;
};

static inline void HeapFree(void* memory) {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

// Runs a callback over every live entry, releases its shared block, and optionally frees the storage.
void BSTScatterTableBase_KillTable_WaitingOnQuestStageScripts(EntryTable* table, EntryCallback aFunctor, bool abFreeMemory) {
    BSTScatterTableEntry* pentry = table->entries;
    if (pentry) {
        uint32_t uisize = table->count;
        if (uisize != 0) {
            do {
                --uisize;
                if (pentry->pNext) {
                    aFunctor(pentry, &pentry->Value);
                    GameScript_QuestMgrInternal_WaitingOnQuestStageScripts* shared = pentry->Value;
                    pentry->pNext = 0;
                    if (shared) {
                        if (_InterlockedDecrement(&shared->uiRefCount) == 0) {
                            BSTScatterTableBase_KillTable_WaitingOnQuestStageItemScripts(&shared->payload, &BSTScatterTableKernel_NoOpFunctor_WaitingOnQuestStageItemScripts, true);
                            HeapFree(shared);
                        }
                    }
                }
                ++pentry;
            } while (uisize != 0);
        }
        if (abFreeMemory) {
            HeapFree(table->entries);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_WaitingOnQuestStageScripts

// @f4 0x14134e3f0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_WaitingOnQuestStartScripts {
extern "C" void BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct BSTScatterTableBase {
    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    uint8_t unk10[0x10];
    void* pTable;
};

struct Entry {
    uint8_t unk00[8];
    void* unk08;
    void* unk10;
};

struct Ref {
    volatile long refCount;
};

extern "C" uint32_t BSTScatterTableBase_KillTable_WaitingOnQuestStartScripts(BSTScatterTableBase* self, void (*aFunctor)(void*, void**), uint8_t abFreeMemory)
{
    void* pentry = self->pTable;
    uint32_t r14 = 0;
    uint8_t r12 = abFreeMemory;
    if (pentry != nullptr) {
        uint32_t uisize = self->uiSize;
        if (uisize != 0) {
            do {
                --uisize;
                Entry* entry = reinterpret_cast<Entry*>(pentry);
                if (entry->unk10 != nullptr) {
                    aFunctor(entry, &entry->unk08);
                    void* rbx = entry->unk08;
                    entry->unk10 = nullptr;
                    if (rbx != nullptr) {
                        if (_InterlockedDecrement(&reinterpret_cast<Ref*>(rbx)->refCount) == 0) {
                            BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_dtor(reinterpret_cast<uint8_t*>(rbx) + 8);
                            if (MemoryManager_Instance_uiinitFence != 2) {
                                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                            }
                            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, rbx, false);
                        }
                    }
                }
                pentry = reinterpret_cast<uint8_t*>(pentry) + 0x18;
            } while (uisize != 0);
        }
        if (r12 != 0) {
            void* rbx = self->pTable;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, rbx, false);
            self->uiSize = r14;
            self->pTable = nullptr;
        }
    } else {
        self->uiSize = r14;
    }
    uint32_t eax = self->uiSize;
    self->uiFree = eax;
    self->uiLastFree = eax;
    return eax;
}
}   // namespace ns_BSTScatterTableBase_KillTable_WaitingOnQuestStartScripts

// @f4 0x14134e500  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr {
struct WaitingOnProcessEventScripts {
    volatile long uiRefCount;
    uint32_t unk04;
    uint64_t member08;
};

extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(MemoryManager* mm, uint32_t* state);
void BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_dtor(uint64_t* m);
}

struct BSTSmartPointer {
    WaitingOnProcessEventScripts* pPtr;

    __forceinline BSTSmartPointer& operator=(const BSTSmartPointer& other) {
        WaitingOnProcessEventScripts* old = pPtr;
        WaitingOnProcessEventScripts* p = other.pPtr;
        if (p != old) {
            if (p) {
                _InterlockedIncrement(&p->uiRefCount);
            }
            pPtr = p;
            if (old && _InterlockedDecrement(&old->uiRefCount) == 0) {
                BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_dtor(&old->member08);
                if (MemoryManager_Instance_uiinitFence != 2) {
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                }
                MemoryManager_Instance_cbuffer.Deallocate(old, false);
            }
        }
        return *this;
    }

    BSTSmartPointer(const BSTSmartPointer& other) : pPtr(other.pPtr) {
        if (other.pPtr) {
            _InterlockedIncrement(&other.pPtr->uiRefCount);
        }
    }
};

struct BSTScatterTableEntry {
    uint32_t Key;
    BSTSmartPointer Value;
    BSTScatterTableEntry* pNext;

    BSTScatterTableEntry(const uint32_t& newKey, const BSTSmartPointer& newValue, BSTScatterTableEntry* nextEntry)
        : Key(newKey), Value(newValue), pNext(nextEntry) {}
};

struct ScatterTable;
extern BSTScatterTableEntry* BSTScatterTableKernel_GetNewEntry_WaitingOnProcessEventScripts(ScatterTable* table, BSTScatterTableEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    BSTScatterTableEntry* sentinel;

    bool SetAt(BSTScatterTableEntry* entries, uint32_t hash, const uint32_t* key, const BSTSmartPointer* value);
};

// src: PC_PDB_2019 0x14134e500
bool ScatterTable::SetAt(BSTScatterTableEntry* entries, uint32_t auiHashValue, const uint32_t* aKey, const BSTSmartPointer* aValue) {
    bool result = false;
    if (entries) {
        BSTScatterTableEntry* phead = &entries[auiHashValue & (capacity - 1)];
        if (!phead->pNext) {
            new (phead) BSTScatterTableEntry(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            BSTScatterTableEntry* cur = phead;
            do {
                if (cur->Key == *aKey) {
                    cur->Value = *aValue;
                    result = true;
                    break;
                }
                cur = cur->pNext;
            } while (cur != sentinel);

            if (!result) {
                BSTScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_WaitingOnProcessEventScripts(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, phead->Key, 0);
                    BSTScatterTableEntry* pcoll = &entries[existingHash & (capacity - 1)];
                    if (phead == pcoll) {
                        new (freeEntry) BSTScatterTableEntry(*aKey, *aValue, phead->pNext);
                        phead->pNext = freeEntry;
                    } else {
                        while (pcoll->pNext != phead) {
                            pcoll = pcoll->pNext;
                        }
                        memcpy_s(freeEntry, sizeof(BSTScatterTableEntry), phead, sizeof(BSTScatterTableEntry));
                        pcoll->pNext = freeEntry;
                        new (phead) BSTScatterTableEntry(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr

// @f4 0x14134e6e0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_2 {
struct RefCounted {
    volatile long uiRefCount;
};

struct SmartPtr {
    RefCounted* pPtr;

    SmartPtr(const SmartPtr& other) : pPtr(other.pPtr) {
        if (other.pPtr) {
            _InterlockedIncrement(&other.pPtr->uiRefCount);
        }
    }
};

struct UintBSTSmartPointerGameScript_Anonymous_namespace_WaitingOnQuestStageItemScriptsBSTSmartPointerIntrusiveRefCountEntry {
    uint32_t Key;
    SmartPtr Value;
    UintBSTSmartPointerGameScript_Anonymous_namespace_WaitingOnQuestStageItemScriptsBSTSmartPointerIntrusiveRefCountEntry* pNext;

    UintBSTSmartPointerGameScript_Anonymous_namespace_WaitingOnQuestStageItemScriptsBSTSmartPointerIntrusiveRefCountEntry(const uint32_t& newKey, const SmartPtr& newValue, UintBSTSmartPointerGameScript_Anonymous_namespace_WaitingOnQuestStageItemScriptsBSTSmartPointerIntrusiveRefCountEntry* nextEntry)
        : Key(newKey), Value(newValue), pNext(nextEntry) {}
};

struct UintBSTSmartPointerGameScript_Anonymous_namespace_WaitingOnQuestStageItemScriptsBSTSmartPointerIntrusiveRefCountEntryKernel;
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);
extern void BSTSmartPointer_operator_assign_BGSGameScriptQuestCallbackMgr_3(SmartPtr* dst, const SmartPtr* src);

struct UintBSTSmartPointerGameScript_Anonymous_namespace_WaitingOnQuestStageItemScriptsBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    UintBSTSmartPointerGameScript_Anonymous_namespace_WaitingOnQuestStageItemScriptsBSTSmartPointerIntrusiveRefCountEntry* sentinel;

    UintBSTSmartPointerGameScript_Anonymous_namespace_WaitingOnQuestStageItemScriptsBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(UintBSTSmartPointerGameScript_Anonymous_namespace_WaitingOnQuestStageItemScriptsBSTSmartPointerIntrusiveRefCountEntry* entries);

    // src: reasoned name (insert key / smart-pointer entry into scatter table without growing)
    bool InsertEntry(UintBSTSmartPointerGameScript_Anonymous_namespace_WaitingOnQuestStageItemScriptsBSTSmartPointerIntrusiveRefCountEntry* entries, uint32_t hash, const uint32_t* key, const SmartPtr* value);
};

bool UintBSTSmartPointerGameScript_Anonymous_namespace_WaitingOnQuestStageItemScriptsBSTSmartPointerIntrusiveRefCountEntryKernel::InsertEntry(UintBSTSmartPointerGameScript_Anonymous_namespace_WaitingOnQuestStageItemScriptsBSTSmartPointerIntrusiveRefCountEntry* entries, uint32_t auiHashValue, const uint32_t* aKey, const SmartPtr* aValue) {
    bool result = false;
    if (entries) {
        UintBSTSmartPointerGameScript_Anonymous_namespace_WaitingOnQuestStageItemScriptsBSTSmartPointerIntrusiveRefCountEntry* phead = &entries[auiHashValue & (capacity - 1)];
        if (!phead->pNext) {
            new (phead) UintBSTSmartPointerGameScript_Anonymous_namespace_WaitingOnQuestStageItemScriptsBSTSmartPointerIntrusiveRefCountEntry(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            UintBSTSmartPointerGameScript_Anonymous_namespace_WaitingOnQuestStageItemScriptsBSTSmartPointerIntrusiveRefCountEntry* cur = phead;
            do {
                if (cur->Key == *aKey) {
                    BSTSmartPointer_operator_assign_BGSGameScriptQuestCallbackMgr_3(&cur->Value, aValue);
                    result = true;
                    break;
                }
                cur = cur->pNext;
            } while (cur != sentinel);

            if (!result) {
                UintBSTSmartPointerGameScript_Anonymous_namespace_WaitingOnQuestStageItemScriptsBSTSmartPointerIntrusiveRefCountEntry* freeEntry = GetNewEntry(entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, phead->Key, 0);
                    UintBSTSmartPointerGameScript_Anonymous_namespace_WaitingOnQuestStageItemScriptsBSTSmartPointerIntrusiveRefCountEntry* pcoll = &entries[existingHash & (capacity - 1)];
                    if (phead == pcoll) {
                        new (freeEntry) UintBSTSmartPointerGameScript_Anonymous_namespace_WaitingOnQuestStageItemScriptsBSTSmartPointerIntrusiveRefCountEntry(*aKey, *aValue, phead->pNext);
                        phead->pNext = freeEntry;
                    } else {
                        while (pcoll->pNext != phead) {
                            pcoll = pcoll->pNext;
                        }
                        memcpy_s(freeEntry, sizeof(UintBSTSmartPointerGameScript_Anonymous_namespace_WaitingOnQuestStageItemScriptsBSTSmartPointerIntrusiveRefCountEntry), phead, sizeof(UintBSTSmartPointerGameScript_Anonymous_namespace_WaitingOnQuestStageItemScriptsBSTSmartPointerIntrusiveRefCountEntry));
                        pcoll->pNext = freeEntry;
                        new (phead) UintBSTSmartPointerGameScript_Anonymous_namespace_WaitingOnQuestStageItemScriptsBSTSmartPointerIntrusiveRefCountEntry(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_2

// @f4 0x14134e870  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_3 {
struct GameScript_QuestMgrInternal_WaitingOnQuestStageScripts {
    volatile long uiRefCount;
};

struct BSTSmartPointer {
    GameScript_QuestMgrInternal_WaitingOnQuestStageScripts* pPtr;

    BSTSmartPointer(const BSTSmartPointer& other) : pPtr(other.pPtr) {
        if (other.pPtr) {
            _InterlockedIncrement(&other.pPtr->uiRefCount);
        }
    }
};

struct BSTScatterTableEntry {
    uint32_t Key;
    BSTSmartPointer Value;
    BSTScatterTableEntry* pNext;

    BSTScatterTableEntry(const uint32_t& newKey, const BSTSmartPointer& newValue, BSTScatterTableEntry* nextEntry)
        : Key(newKey), Value(newValue), pNext(nextEntry) {}
};

struct UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnQuestStageScriptsBSTSmartPointerIntrusiveRefCountEntryKernel;
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);
extern void BSTSmartPointer_operator_assign_BGSGameScriptQuestCallbackMgr_5(BSTSmartPointer* dst, const BSTSmartPointer* src);

struct UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnQuestStageScriptsBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    BSTScatterTableEntry* sentinel;

    BSTScatterTableEntry* GetNewEntry(BSTScatterTableEntry* entries);

    // src: reasoned name (insert key / smart-pointer entry into scatter table without growing)
    bool InsertEntry(BSTScatterTableEntry* entries, uint32_t hash, const uint32_t* key, const BSTSmartPointer* value);
};

bool UintBSTSmartPointerGameScript_QuestMgrInternal_WaitingOnQuestStageScriptsBSTSmartPointerIntrusiveRefCountEntryKernel::InsertEntry(BSTScatterTableEntry* entries, uint32_t auiHashValue, const uint32_t* aKey, const BSTSmartPointer* aValue) {
    bool result = false;
    if (entries) {
        BSTScatterTableEntry* phead = &entries[auiHashValue & (capacity - 1)];
        if (!phead->pNext) {
            new (phead) BSTScatterTableEntry(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            BSTScatterTableEntry* cur = phead;
            do {
                if (cur->Key == *aKey) {
                    BSTSmartPointer_operator_assign_BGSGameScriptQuestCallbackMgr_5(&cur->Value, aValue);
                    result = true;
                    break;
                }
                cur = cur->pNext;
            } while (cur != sentinel);

            if (!result) {
                BSTScatterTableEntry* freeEntry = GetNewEntry(entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, phead->Key, 0);
                    BSTScatterTableEntry* pcoll = &entries[existingHash & (capacity - 1)];
                    if (phead == pcoll) {
                        new (freeEntry) BSTScatterTableEntry(*aKey, *aValue, phead->pNext);
                        phead->pNext = freeEntry;
                    } else {
                        while (pcoll->pNext != phead) {
                            pcoll = pcoll->pNext;
                        }
                        memcpy_s(freeEntry, sizeof(BSTScatterTableEntry), phead, sizeof(BSTScatterTableEntry));
                        pcoll->pNext = freeEntry;
                        new (phead) BSTScatterTableEntry(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_3

// @f4 0x14134ea00  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_4 {
struct WaitingOnQuestStartScripts {
    volatile long uiRefCount;
    uint32_t unk04;
    uint64_t member08;
};

extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(MemoryManager* mm, uint32_t* state);
void BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_dtor(uint64_t* m);
}

struct BSTSmartPointer {
    WaitingOnQuestStartScripts* pPtr;

    __forceinline BSTSmartPointer& operator=(const BSTSmartPointer& other) {
        WaitingOnQuestStartScripts* old = pPtr;
        WaitingOnQuestStartScripts* p = other.pPtr;
        if (p != old) {
            if (p) {
                _InterlockedIncrement(&p->uiRefCount);
            }
            pPtr = p;
            if (old && _InterlockedDecrement(&old->uiRefCount) == 0) {
                BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_dtor(&old->member08);
                if (MemoryManager_Instance_uiinitFence != 2) {
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                }
                MemoryManager_Instance_cbuffer.Deallocate(old, false);
            }
        }
        return *this;
    }

    BSTSmartPointer(const BSTSmartPointer& other) : pPtr(other.pPtr) {
        if (other.pPtr) {
            _InterlockedIncrement(&other.pPtr->uiRefCount);
        }
    }
};

struct BSTScatterTableEntry {
    uint32_t Key;
    BSTSmartPointer Value;
    BSTScatterTableEntry* pNext;

    BSTScatterTableEntry(const uint32_t& newKey, const BSTSmartPointer& newValue, BSTScatterTableEntry* nextEntry)
        : Key(newKey), Value(newValue), pNext(nextEntry) {}
};

struct ScatterTable;
extern BSTScatterTableEntry* BSTScatterTableKernel_GetNewEntry_WaitingOnQuestStartScripts(ScatterTable* table, BSTScatterTableEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    BSTScatterTableEntry* sentinel;

    bool SetAt(BSTScatterTableEntry* entries, uint32_t hash, const uint32_t* key, const BSTSmartPointer* value);
};

// src: PC_PDB_2019 0x14134ea00
bool ScatterTable::SetAt(BSTScatterTableEntry* entries, uint32_t auiHashValue, const uint32_t* aKey, const BSTSmartPointer* aValue) {
    bool result = false;
    if (entries) {
        BSTScatterTableEntry* phead = &entries[auiHashValue & (capacity - 1)];
        if (!phead->pNext) {
            new (phead) BSTScatterTableEntry(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            BSTScatterTableEntry* cur = phead;
            do {
                if (cur->Key == *aKey) {
                    cur->Value = *aValue;
                    result = true;
                    break;
                }
                cur = cur->pNext;
            } while (cur != sentinel);

            if (!result) {
                BSTScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_WaitingOnQuestStartScripts(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, phead->Key, 0);
                    BSTScatterTableEntry* pcoll = &entries[existingHash & (capacity - 1)];
                    if (phead == pcoll) {
                        new (freeEntry) BSTScatterTableEntry(*aKey, *aValue, phead->pNext);
                        phead->pNext = freeEntry;
                    } else {
                        while (pcoll->pNext != phead) {
                            pcoll = pcoll->pNext;
                        }
                        memcpy_s(freeEntry, sizeof(BSTScatterTableEntry), phead, sizeof(BSTScatterTableEntry));
                        pcoll->pNext = freeEntry;
                        new (phead) BSTScatterTableEntry(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_4

// @f4 0x14134ebe0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BGSGameScriptQuestCallbackMgr {
struct Key {
    uint32_t value;
};

struct BSTScatterTableBase {
    char field_00[0x20];
    void* pTable;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr(BSTScatterTableBase* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_WaitingOnProcessEventScripts(BSTScatterTableBase* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BGSGameScriptQuestCallbackMgr(BSTScatterTableBase* object, uint32_t* aKey, void* aValue, void* arPreviousValue)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *aKey, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr(object, object->pTable, value, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_WaitingOnProcessEventScripts(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BGSGameScriptQuestCallbackMgr

// @f4 0x14134ec70  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BGSGameScriptQuestCallbackMgr_2 {
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed); // CRC-32 of a 4-byte key

struct Entry;

// A hash table keyed by 4-byte values.
struct Table
{
    bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_2(Entry* entries, uint32_t hash, const uint32_t* key, uint64_t value, uint64_t extra); // tries to insert
    void BSTScatterTableBase_Rehash_WaitingOnQuestStageItemScripts();                                                                                          // grows the table
    void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BGSGameScriptQuestCallbackMgr_2(const uint32_t* key, uint64_t value, uint64_t extra);

    uint8_t          unk00[0x20];
    Entry* pTable; // 0x20
};

// Inserts the key, growing the table until it fits.
void Table::BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BGSGameScriptQuestCallbackMgr_2(const uint32_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t crc;
    BSCRC32_GenerateCRC_2(&crc, *aKey, 0);
    uint32_t hash = crc;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_2(pTable, hash, aKey, aValue, arPreviousValue))
    {
        BSTScatterTableBase_Rehash_WaitingOnQuestStageItemScripts();
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BGSGameScriptQuestCallbackMgr_2

// @f4 0x14134ed00  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BGSGameScriptQuestCallbackMgr_3 {
struct TableValue;
struct InsertPolicy;


void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

struct ScatterTable
{
    uint32_t used;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    ScatterEntry* end;
    void* allocator;
    ScatterEntry* buckets;

    bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_3(ScatterEntry* storage, uint32_t hash, const uint32_t& key,
                       const InsertPolicy& policy, TableValue* const& value);
    void BSTScatterTableBase_Rehash_WaitingOnQuestStageScripts();
    bool BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BGSGameScriptQuestCallbackMgr_3(const uint32_t& key, const InsertPolicy& policy, TableValue* const& value);
};

bool ScatterTable::BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BGSGameScriptQuestCallbackMgr_3(const uint32_t& aKey, const InsertPolicy& aValue, TableValue* const& arPreviousValue)
{
    uint32_t hashResult;
    BSCRC32_GenerateCRC_2(&hashResult, aKey, 0);
    const uint32_t hash = hashResult;

    bool bresult = BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_3(buckets, hash, aKey, aValue, arPreviousValue);
    while (!bresult)
    {
        BSTScatterTableBase_Rehash_WaitingOnQuestStageScripts();
        bresult = BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_3(buckets, hash, aKey, aValue, arPreviousValue);
    }
    return bresult;
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BGSGameScriptQuestCallbackMgr_3

// @f4 0x14134ed90  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BGSGameScriptQuestCallbackMgr_4 {
struct Key {
    uint32_t value;
};

struct BSTScatterTableBase {
    char field_00[0x20];
    void* pTable;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_4(BSTScatterTableBase* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_WaitingOnQuestStartScripts(BSTScatterTableBase* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BGSGameScriptQuestCallbackMgr_4(BSTScatterTableBase* object, uint32_t* aKey, void* aValue, void* arPreviousValue)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *aKey, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_4(object, object->pTable, value, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_WaitingOnQuestStartScripts(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BGSGameScriptQuestCallbackMgr_4

// @f4 0x14134ee40  bscore/BSTArray.inl:43
namespace ns_BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_ctor {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_ctor(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace ns_BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_ctor

// @f4 0x14134ee60  bscore/BSTArray.inl:43
namespace ns_BSTArray_GameScript_SuspendedScript_BSTArrayHeapAllocator_ctor {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_GameScript_SuspendedScript_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_GameScript_SuspendedScript_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_GameScript_SuspendedScript_BSTArrayHeapAllocator_ctor

// @f4 0x14134f5b0  game/script/eventhandlers/BGSGameScriptQuestCallbackMgr.cpp:550
namespace ns_GameScript_QuestMgrInternal_WaitingOnProcessEventScripts_ctor {
struct ArrayHeap;
struct ArrayCount;
void BSTArrayHeapAllocator_ctor(ArrayHeap* heap) throw();
void BSTArrayBase_ctor(ArrayCount* count) throw();

// The heap block of an array; its constructor is the shared one.  src: BSTArray.h note
struct ArrayHeap {
    void* pBuffer;
    uint32_t iAllocSize;
    ArrayHeap() { BSTArrayHeapAllocator_ctor(this); }
};

// The count of an array; its constructor is the shared one.  src: BSTArray.h note
struct ArrayCount {
    uint32_t iSize;
    ArrayCount() { BSTArrayBase_ctor(this); }
};

// src: reasoned name
struct Array {
    ArrayHeap heap;
    ArrayCount count;
};

// A value (starts at zero) and an array.  src: reasoned name
struct GameScript_QuestMgrInternal_WaitingOnProcessEventScripts {
    uint32_t uiRefCount;
    Array kScripts;

    GameScript_QuestMgrInternal_WaitingOnProcessEventScripts();
};

GameScript_QuestMgrInternal_WaitingOnProcessEventScripts::GameScript_QuestMgrInternal_WaitingOnProcessEventScripts()
    : uiRefCount(0)
{
}
}   // namespace ns_GameScript_QuestMgrInternal_WaitingOnProcessEventScripts_ctor

// @f4 0x14134f5f0  game/script/eventhandlers/BGSGameScriptQuestCallbackMgr.cpp:116
namespace ns_GameScript_WaitingOnQuestStageItemScripts_ctor_BGSGameScriptQuestCallbackMgr {
// The end marks of the hash maps.  src: reasoned (.data)
extern uint32_t BSTScatterTableKernel_deadbeef_uint_bool;

// A hash map with open chains in one block. Each map type has its own end mark.  src: modding community (Buffout 4
// PDB, name); layout src: reasoned
template <uint32_t* Sentinel>
struct BSTHashMap {
    BSTHashMap() : capacity(0), free(0), lastFree(0), sentinel(Sentinel), entries(0) {}

    uint64_t unknown00;
    uint32_t unknown08;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    uint32_t* sentinel;
    uint64_t unknown20;
    void* entries;
};

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

namespace GameScript {
namespace {
// The scripts waiting for a quest stage to start, and their items.  src: modding community (Buffout 4 PDB, name);
// layout src: reasoned
class WaitingOnQuestStageItemScripts {
public:
    WaitingOnQuestStageItemScripts();

    uint32_t count;
    BSTArray scripts;
    BSTHashMap<&BSTScatterTableKernel_deadbeef_uint_bool> items;
    uint32_t pending;
};
}

// src: modding community (Buffout 4 PDB)
WaitingOnQuestStageItemScripts::WaitingOnQuestStageItemScripts() : count(0), pending(0)
{
}
}
}   // namespace ns_GameScript_WaitingOnQuestStageItemScripts_ctor_BGSGameScriptQuestCallbackMgr

// @f4 0x14134f680  game/script/eventhandlers/BGSGameScriptQuestCallbackMgr.cpp:331
namespace ns_GameScript_QuestMgrInternal_WaitingOnQuestStartScripts_ctor {
struct ArrayHeap;
struct ArrayCount;
void BSTArrayHeapAllocator_ctor(ArrayHeap* heap) throw();
void BSTArrayBase_ctor(ArrayCount* count) throw();

// The heap block of an array; its constructor is the shared one.  src: BSTArray.h note
struct ArrayHeap {
    void* pBuffer;
    uint32_t iAllocSize;
    ArrayHeap() { BSTArrayHeapAllocator_ctor(this); }
};

// The count of an array; its constructor is the shared one.  src: BSTArray.h note
struct ArrayCount {
    uint32_t iSize;
    ArrayCount() { BSTArrayBase_ctor(this); }
};

// src: reasoned name
struct Array {
    ArrayHeap heap;
    ArrayCount count;
};

// A value (starts at zero) and an array.  src: reasoned name
struct GameScript_QuestMgrInternal_WaitingOnQuestStartScripts {
    uint32_t uiRefCount;
    Array kScripts;

    GameScript_QuestMgrInternal_WaitingOnQuestStartScripts();
};

GameScript_QuestMgrInternal_WaitingOnQuestStartScripts::GameScript_QuestMgrInternal_WaitingOnQuestStartScripts()
    : uiRefCount(0)
{
}
}   // namespace ns_GameScript_QuestMgrInternal_WaitingOnQuestStartScripts_ctor

// @f4 0x14134f6d0  bscore/BSTArray.inl:155
namespace ns_BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_dtor {
class IVirtualMachine {
public:
    virtual void Destroy(uint32_t flags);
    int32_t uiRefCount;
};

struct Slot {
    uint64_t unk00;
    uint64_t unk08;
    IVirtualMachine* object;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

class SlotArray_BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_dtor : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_dtor();
};

void SlotArray_BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_dtor::BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        uint32_t count = size;
        if (count) {
            size_t n = count;
            Slot* slot = (Slot*)data;
            do {
                IVirtualMachine* object = slot->object;
                if (object) {
                    if (_InterlockedDecrement((long*)&object->uiRefCount) == 0)
                        object->Destroy(1);
                }
                ++slot;
                --n;
            } while (n);
        }
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_dtor

// @f4 0x14134f750  bscore/BSTArray.inl:155
namespace ns_BSTArray_GameScript_SuspendedScript_BSTArrayHeapAllocator_dtor {
struct IVirtualMachine {
    virtual void DeleteThis(uint32_t flags);
    uint32_t uiRefCount;
};

struct RefCountedEntry {
    void* key;
    IVirtualMachine* value;
};

struct RefCountedArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

void BSTArray_GameScript_SuspendedScript_BSTArrayHeapAllocator_dtor(RefCountedArray* array)
{
    if (array->allocator.data) {
        uint32_t count = array->base.size;
        if (count != 0) {
            size_t remaining = count;
            RefCountedEntry* entry = static_cast<RefCountedEntry*>(array->allocator.data);
            do {
                IVirtualMachine* object = entry->value;
                if (object && _InterlockedDecrement(reinterpret_cast<long*>(&object->uiRefCount)) == 0) {
                    object->DeleteThis(1);
                }
                ++entry;
            } while (--remaining != 0);
        }
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}
}   // namespace ns_BSTArray_GameScript_SuspendedScript_BSTArrayHeapAllocator_dtor

// @f4 0x14134f9b0
namespace ns_BSTScatterTableDefaultKVStorage_dtor_WaitingOnProcessEventScripts {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

void BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_dtor(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTScatterTableDefaultKVStorage_dtor_WaitingOnProcessEventScripts(char* self)
{
    char* value1 = *reinterpret_cast<char**>((self + 0x8));
    if (value1 != 0) {
        long interlockedDecrement = _InterlockedDecrement(reinterpret_cast<long*>(value1));
        if (interlockedDecrement == 0) {
            BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_dtor((value1 + 0x8));
            int value4 = MemoryManager_Instance_uiinitFence;
            if (value4 != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(value1, false);
        }
        return;
    }
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_dtor_WaitingOnProcessEventScripts

// @f4 0x14134fa10
namespace ns_BSTScatterTableDefaultKVStorage_dtor_WaitingOnQuestStageItemScripts {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

void BSTScatterTableBase_dtor_uint_bool(char*);
void BSTArray_GameScript_SuspendedScript_BSTArrayHeapAllocator_dtor(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTScatterTableDefaultKVStorage_dtor_WaitingOnQuestStageItemScripts(char* self)
{
    char* value1 = *reinterpret_cast<char**>((self + 0x8));
    if (value1 != 0) {
        long interlockedDecrement = _InterlockedDecrement(reinterpret_cast<long*>(value1));
        if (interlockedDecrement == 0) {
            BSTScatterTableBase_dtor_uint_bool((value1 + 0x28));
            BSTArray_GameScript_SuspendedScript_BSTArrayHeapAllocator_dtor((value1 + 0x8));
            int value5 = MemoryManager_Instance_uiinitFence;
            if (value5 != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(value1, false);
        }
        return;
    }
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_dtor_WaitingOnQuestStageItemScripts

// @f4 0x14134fa70
namespace ns_BSTScatterTableDefaultKVStorage_dtor_WaitingOnQuestStageScripts {
extern int MemoryManager_Instance_uiinitFence; extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* state);
void BSTScatterTableBase_KillTable_WaitingOnQuestStageItemScripts(void* p, void (*fn)(), bool flag); void BSTScatterTableKernel_NoOpFunctor_WaitingOnQuestStageItemScripts();
struct GameScript_QuestMgrInternal_WaitingOnQuestStageScripts { volatile long uiRefCount; uint32_t pad; uint64_t pad2; char data[1]; };
struct BSTScatterTableDefaultKVStorage { void* owner; GameScript_QuestMgrInternal_WaitingOnQuestStageScripts* Value; void Release(); };
void BSTScatterTableDefaultKVStorage::Release() { GameScript_QuestMgrInternal_WaitingOnQuestStageScripts* b = Value; if (b && _InterlockedDecrement(&b->uiRefCount) == 0) { BSTScatterTableBase_KillTable_WaitingOnQuestStageItemScripts(b->data, &BSTScatterTableKernel_NoOpFunctor_WaitingOnQuestStageItemScripts, true); if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence); ((MemoryManager*)MemoryManager_Instance_cbuffer)->Deallocate(b, false); } }
}   // namespace ns_BSTScatterTableDefaultKVStorage_dtor_WaitingOnQuestStageScripts

// @f4 0x14134fad0
namespace ns_BSTScatterTableDefaultKVStorage_dtor_WaitingOnQuestStartScripts {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

void BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_dtor(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTScatterTableDefaultKVStorage_dtor_WaitingOnQuestStartScripts(char* self)
{
    char* value1 = *reinterpret_cast<char**>((self + 0x8));
    if (value1 != 0) {
        long interlockedDecrement = _InterlockedDecrement(reinterpret_cast<long*>(value1));
        if (interlockedDecrement == 0) {
            BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_dtor((value1 + 0x8));
            int value4 = MemoryManager_Instance_uiinitFence;
            if (value4 != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(value1, false);
        }
        return;
    }
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_dtor_WaitingOnQuestStartScripts

// @f4 0x14134fb30  bscore/BSTScatterTable.h:73
namespace ns_BSTScatterTableEntry_dtor_WaitingOnProcessEventScripts {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

void BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_dtor(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTScatterTableEntry_dtor_WaitingOnProcessEventScripts(char* self)
{
    char* value1 = *reinterpret_cast<char**>((self + 0x8));
    *reinterpret_cast<char**>((self + 0x10)) = 0;
    if (value1 != 0) {
        long interlockedDecrement = _InterlockedDecrement(reinterpret_cast<long*>(value1));
        if (interlockedDecrement == 0) {
            BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_dtor((value1 + 0x8));
            int value4 = MemoryManager_Instance_uiinitFence;
            if (value4 != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(value1, false);
        }
        return;
    }
}
}   // namespace ns_BSTScatterTableEntry_dtor_WaitingOnProcessEventScripts

// @f4 0x14134fb90  bscore/BSTScatterTable.h:73
namespace ns_BSTScatterTableEntry_dtor_WaitingOnQuestStageItemScripts {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

void BSTScatterTableBase_dtor_uint_bool(char*);
void BSTArray_GameScript_SuspendedScript_BSTArrayHeapAllocator_dtor(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTScatterTableEntry_dtor_WaitingOnQuestStageItemScripts(char* self)
{
    char* value1 = *reinterpret_cast<char**>((self + 0x8));
    *reinterpret_cast<char**>((self + 0x10)) = 0;
    if (value1 != 0) {
        long interlockedDecrement = _InterlockedDecrement(reinterpret_cast<long*>(value1));
        if (interlockedDecrement == 0) {
            BSTScatterTableBase_dtor_uint_bool((value1 + 0x28));
            BSTArray_GameScript_SuspendedScript_BSTArrayHeapAllocator_dtor((value1 + 0x8));
            int value5 = MemoryManager_Instance_uiinitFence;
            if (value5 != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(value1, false);
        }
        return;
    }
}
}   // namespace ns_BSTScatterTableEntry_dtor_WaitingOnQuestStageItemScripts

// @f4 0x14134fc00  bscore/BSTScatterTable.h:73
namespace ns_BSTScatterTableEntry_dtor_WaitingOnQuestStageScripts {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct ValueList { void* entries; };
struct WaitingOnQuestStageScripts
{
    long uiRefCount;
    uint32_t uiQuestFormID;
    void* type;
    ValueList values;
};
struct BSTScatterTableEntry
{
    void* type;
    WaitingOnQuestStageScripts* Value;
    void* pNext;
};

void BSTScatterTableKernel_NoOpFunctor_WaitingOnQuestStageItemScripts(void* value);
void BSTScatterTableBase_KillTable_WaitingOnQuestStageItemScripts(ValueList* values, void (*releaseValue)(void*), bool releaseStorage);

void BSTScatterTableEntry_dtor_WaitingOnQuestStageScripts(BSTScatterTableEntry* handle)
{
    WaitingOnQuestStageScripts* shared = handle->Value;
    handle->pNext = 0;
    if (shared && !_InterlockedDecrement(&shared->uiRefCount))
    {
        BSTScatterTableBase_KillTable_WaitingOnQuestStageItemScripts(&shared->values, BSTScatterTableKernel_NoOpFunctor_WaitingOnQuestStageItemScripts, true);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, shared, false);
    }
}
}   // namespace ns_BSTScatterTableEntry_dtor_WaitingOnQuestStageScripts

// @f4 0x14134fc70  bscore/BSTScatterTable.h:73
namespace ns_BSTScatterTableEntry_dtor_WaitingOnQuestStartScripts {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

void BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_dtor(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTScatterTableEntry_dtor_WaitingOnQuestStartScripts(char* self)
{
    char* value1 = *reinterpret_cast<char**>((self + 0x8));
    *reinterpret_cast<char**>((self + 0x10)) = 0;
    if (value1 != 0) {
        long interlockedDecrement = _InterlockedDecrement(reinterpret_cast<long*>(value1));
        if (interlockedDecrement == 0) {
            BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_dtor((value1 + 0x8));
            int value4 = MemoryManager_Instance_uiinitFence;
            if (value4 != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(value1, false);
        }
        return;
    }
}
}   // namespace ns_BSTScatterTableEntry_dtor_WaitingOnQuestStartScripts

// @f4 0x14134fd80  bssystem/BSTSmartPointer.h:165
namespace ns_BSTSmartPointer_dtor_WaitingOnProcessEventScripts {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

void BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_dtor(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTSmartPointer_dtor_WaitingOnProcessEventScripts(char* self)
{
    char* value1 = *reinterpret_cast<char**>(self);
    if (value1 != 0) {
        long interlockedDecrement = _InterlockedDecrement(reinterpret_cast<long*>(value1));
        if (interlockedDecrement == 0) {
            BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_dtor((value1 + 0x8));
            int value4 = MemoryManager_Instance_uiinitFence;
            if (value4 != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(value1, false);
        }
        return;
    }
}
}   // namespace ns_BSTSmartPointer_dtor_WaitingOnProcessEventScripts

// @f4 0x14134fde0  bssystem/BSTSmartPointer.h:165
namespace ns_BSTSmartPointer_dtor_WaitingOnQuestStageItemScripts {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

void BSTScatterTableBase_dtor_uint_bool(char*);
void BSTArray_GameScript_SuspendedScript_BSTArrayHeapAllocator_dtor(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTSmartPointer_dtor_WaitingOnQuestStageItemScripts(char* self)
{
    char* value1 = *reinterpret_cast<char**>(self);
    if (value1 != 0) {
        long interlockedDecrement = _InterlockedDecrement(reinterpret_cast<long*>(value1));
        if (interlockedDecrement == 0) {
            BSTScatterTableBase_dtor_uint_bool((value1 + 0x28));
            BSTArray_GameScript_SuspendedScript_BSTArrayHeapAllocator_dtor((value1 + 0x8));
            int value5 = MemoryManager_Instance_uiinitFence;
            if (value5 != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(value1, false);
        }
        return;
    }
}
}   // namespace ns_BSTSmartPointer_dtor_WaitingOnQuestStageItemScripts

// @f4 0x14134fe40  bssystem/BSTSmartPointer.h:165
namespace ns_BSTSmartPointer_dtor_WaitingOnQuestStageScripts {

struct WaitingOnQuestStageScripts
{
    long uiRefCount;
    uint8_t unknown004[0xC];
    uint8_t unknown010;
};

struct BSTSmartPointer
{
    WaitingOnQuestStageScripts* pPtr;
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char BSTScatterTableKernel_NoOpFunctor_WaitingOnQuestStageItemScripts_address[];
extern MemoryManager MemoryManager_Instance_cbuffer;

extern "C" long _InterlockedDecrement(long* addend);

void BSTScatterTableBase_KillTable_WaitingOnQuestStageItemScripts(uint8_t* object, unsigned char* info, bool flag);
void MemoryManager_UpdateInitState(MemoryManager* pool, int* state);
void MemoryManager_Deallocate(MemoryManager* pool, void* object, int flags);

void BSTSmartPointer_dtor_WaitingOnQuestStageScripts(BSTSmartPointer* reference)
{
    WaitingOnQuestStageScripts* object = reference->pPtr;
    if (object == NULL)
        return;
    if (_InterlockedDecrement(&object->uiRefCount) != 0)
        return;
    BSTScatterTableBase_KillTable_WaitingOnQuestStageItemScripts(&object->unknown010, BSTScatterTableKernel_NoOpFunctor_WaitingOnQuestStageItemScripts_address, true);
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
}
}   // namespace ns_BSTSmartPointer_dtor_WaitingOnQuestStageScripts

// @f4 0x14134fea0  bssystem/BSTSmartPointer.h:165
namespace ns_BSTSmartPointer_dtor_WaitingOnQuestStartScripts {
// A reference-counted record: the count is followed by the array payload.
struct WaitingOnQuestStartScripts {
    volatile long uiRefCount;
    uint32_t reserved;
    char kScripts_pBuffer[8]; // payload managed by the array destructor
};

// Smart-pointer-like wrapper that owns one of these records.
struct BSTSmartPointer {
    WaitingOnQuestStartScripts* pPtr;
};

// Global memory manager and its one-time initialization state.
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

void BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_dtor(void* array);
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, uint32_t aligned);

// Releases the record held by the handle, destroying and freeing it when the
// last reference goes away.
void BSTSmartPointer_dtor_WaitingOnQuestStartScripts(BSTSmartPointer* handle)
{
    WaitingOnQuestStartScripts* record = handle->pPtr;
    if (record == nullptr)
        return;

    if (_InterlockedDecrement(&record->uiRefCount) != 0)
        return;

    BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_dtor(&record->kScripts_pBuffer);

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, record, 0);
}
}   // namespace ns_BSTSmartPointer_dtor_WaitingOnQuestStartScripts

// @f4 0x14134ffa0
namespace ns_GameScript_WaitingOnQuestStageItemScripts_dtor {
// src: reasoned name
struct First {
    char unknown000[1];
};

struct Second {
    char unknown000[1];
};

// An object with members at +0x8 and +0x28.  src: reasoned name
struct WaitingOnQuestStageItemScripts {
    char unknown000[0x8];
    First kScripts;
    char unknown009[0x1f];
    Second second;

    void GameScript_WaitingOnQuestStageItemScripts_dtor();
};

void BSTScatterTableBase_dtor_uint_bool(Second* second);
void BSTArray_GameScript_SuspendedScript_BSTArrayHeapAllocator_dtor(First* first);

// Tears the members down, last first.
void WaitingOnQuestStageItemScripts::GameScript_WaitingOnQuestStageItemScripts_dtor()
{
    BSTScatterTableBase_dtor_uint_bool(&second);
    BSTArray_GameScript_SuspendedScript_BSTArrayHeapAllocator_dtor(&kScripts);
}
}   // namespace ns_GameScript_WaitingOnQuestStageItemScripts_dtor

// @f4 0x141350010  bssystem/BSTSmartPointer.h:194
namespace ns_BSTSmartPointer_operator_assign_BGSGameScriptQuestCallbackMgr {
// BSTSmartPointer_operator_assign_BGSGameScriptQuestCallbackMgr: assigns one counted pointer to another: the new object gains a reference first; when the old one loses
// its last reference it is deleted (its destructor destroys its member at +8 with BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_dtor; the memory goes back
// to the heap). The pointer and the object are private stand-ins (the count at +0); MemoryManager::Deallocate is bound
// by name.

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

static inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

struct ObjectMember
{
    uint8_t unknown000[0x8];
};

void BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_dtor(ObjectMember* member);   // the member's destructor

struct GameScript_QuestMgrInternal_WaitingOnProcessEventScripts
{
    ~GameScript_QuestMgrInternal_WaitingOnProcessEventScripts() { BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_dtor(&member); }

    static void operator delete(void* pointer) { GetMemoryManager().Deallocate(pointer, false); }

    long uiRefCount;
    uint8_t unknown004[0x4];
    ObjectMember member;
};

class BSTSmartPointer
{
public:
    BSTSmartPointer& BSTSmartPointer_operator_assign_BGSGameScriptQuestCallbackMgr(const BSTSmartPointer& other);

    GameScript_QuestMgrInternal_WaitingOnProcessEventScripts* pPtr;
};

BSTSmartPointer& BSTSmartPointer::BSTSmartPointer_operator_assign_BGSGameScriptQuestCallbackMgr(const BSTSmartPointer& aRhs)
{
    GameScript_QuestMgrInternal_WaitingOnProcessEventScripts* ptr = aRhs.pPtr;
    GameScript_QuestMgrInternal_WaitingOnProcessEventScripts* old = pPtr;
    if (ptr != old)
    {
        if (ptr)
            _InterlockedIncrement(&ptr->uiRefCount);
        pPtr = ptr;
        if (old && _InterlockedDecrement(&old->uiRefCount) == 0)
            delete old;
    }
    return *this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BGSGameScriptQuestCallbackMgr

// @f4 0x141350090  bssystem/BSTSmartPointer.h:175
namespace ns_BSTSmartPointer_operator_assign_BGSGameScriptQuestCallbackMgr_2 {
extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

// The value held by a shared block, torn down by BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_dtor.
struct SharedValue350090
{
	void* unk00;  // 00
};

void BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_dtor(SharedValue350090* a_value);

// A shared block from the memory manager: its reference count first, the value at +8.
struct GameScript_QuestMgrInternal_WaitingOnProcessEventScripts
{
	volatile long       uiRefCount;  // 00
	uint32_t            unk04;       // 04
	SharedValue350090   m_value;     // 08
};

// A counted pointer to a shared block.
struct BSTSmartPointer
{
	GameScript_QuestMgrInternal_WaitingOnProcessEventScripts* pPtr;  // 00

	BSTSmartPointer* BSTSmartPointer_operator_assign_BGSGameScriptQuestCallbackMgr_2(GameScript_QuestMgrInternal_WaitingOnProcessEventScripts* a_block);
};

// Assignment: takes a reference to the new block, then drops the old one; the last reference tears the value down
// and gives the block back to the memory manager (set up first if needed). Returns this.
BSTSmartPointer* BSTSmartPointer::BSTSmartPointer_operator_assign_BGSGameScriptQuestCallbackMgr_2(GameScript_QuestMgrInternal_WaitingOnProcessEventScripts* apRhs)
{
	GameScript_QuestMgrInternal_WaitingOnProcessEventScripts* old = pPtr;
	if (apRhs != old) {
		if (apRhs) {
			_InterlockedIncrement(&apRhs->uiRefCount);
		}
		pPtr = apRhs;
		if (old && _InterlockedDecrement(&old->uiRefCount) == 0) {
			BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_dtor(&old->m_value);
			if (MemoryManager_Instance_uiinitFence != 2)
				MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
			MemoryManager_Instance_cbuffer.Deallocate(old, false);
		}
	}
	return this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BGSGameScriptQuestCallbackMgr_2

// @f4 0x141350120  bssystem/BSTSmartPointer.h:194
namespace ns_BSTSmartPointer_operator_assign_BGSGameScriptQuestCallbackMgr_3 {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);

struct SharedList {
    uint64_t unk00;
};

struct SharedName {
    uint64_t unk00;
};

void BSTArray_GameScript_SuspendedScript_BSTArrayHeapAllocator_dtor(SharedList* list);
void BSTScatterTableBase_dtor_uint_bool(SharedName* name);

// A counted block with its count at the start.
struct SharedBlock {
    volatile long uiRefCount;
    uint32_t unk04;
    SharedList list;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    SharedName name;
};

// A counted pointer to a SharedBlock that frees the block on the last release.
struct SharedBlockPointer {
    SharedBlockPointer& BSTSmartPointer_operator_assign_BGSGameScriptQuestCallbackMgr_3(const SharedBlockPointer& other);

    SharedBlock* pPtr;
};

SharedBlockPointer& SharedBlockPointer::BSTSmartPointer_operator_assign_BGSGameScriptQuestCallbackMgr_3(const SharedBlockPointer& aRhs) {
    SharedBlock* incoming = aRhs.pPtr;
    SharedBlock* old = pPtr;
    if (incoming != old) {
        if (incoming) {
            _InterlockedIncrement(&incoming->uiRefCount);
        }
        pPtr = incoming;
        if (old && _InterlockedDecrement(&old->uiRefCount) == 0) {
            BSTScatterTableBase_dtor_uint_bool(&old->name);
            BSTArray_GameScript_SuspendedScript_BSTArrayHeapAllocator_dtor(&old->list);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(old, false);
        }
    }
    return *this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BGSGameScriptQuestCallbackMgr_3

// @f4 0x1413501a0  bssystem/BSTSmartPointer.h:175
namespace ns_BSTSmartPointer_operator_assign_BGSGameScriptQuestCallbackMgr_4 {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// Stand-ins for the shared object's members; their destructors are BSTArray_GameScript_SuspendedScript_BSTArrayHeapAllocator_dtor and BSTScatterTableBase_dtor_uint_bool.
class Members_BSTArray_GameScript_SuspendedScript_BSTArrayHeapAllocator_dtor
{
public:
    ~Members_BSTArray_GameScript_SuspendedScript_BSTArrayHeapAllocator_dtor() throw();

    void* data[4];
};

class Name_BSTScatterTableBase_dtor_uint_bool
{
public:
    ~Name_BSTScatterTableBase_dtor_uint_bool() throw();

    void* data;
};

class Shared
{
public:
    static void operator delete(void* memory)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
    }

    volatile long uiRefCount;           // 0x00
    uint32_t pad04;
    Members_BSTArray_GameScript_SuspendedScript_BSTArrayHeapAllocator_dtor members;    // 0x08
    Name_BSTScatterTableBase_dtor_uint_bool name;          // 0x28
};

struct SharedPtr
{
    SharedPtr& BSTSmartPointer_operator_assign_BGSGameScriptQuestCallbackMgr_4(Shared* object);

    Shared* pointer;
};

// Smart-pointer assignment: takes a reference to the new object and releases the old one.
SharedPtr& SharedPtr::BSTSmartPointer_operator_assign_BGSGameScriptQuestCallbackMgr_4(Shared* apRhs)
{
    Shared* old = pointer;
    if (apRhs != old)
    {
        if (apRhs)
            _InterlockedIncrement(&apRhs->uiRefCount);
        pointer = apRhs;
        if (old && _InterlockedDecrement(&old->uiRefCount) == 0)
            delete old;
    }
    return *this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BGSGameScriptQuestCallbackMgr_4

// @f4 0x141350240  bssystem/BSTSmartPointer.h:194
namespace ns_BSTSmartPointer_operator_assign_BGSGameScriptQuestCallbackMgr_5 {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint8_t BSTScatterTableKernel_NoOpFunctor_WaitingOnQuestStageItemScripts;

struct SharedBlock {
    int32_t uiRefCount;
    int32_t uiQuestFormID;
    int32_t field_08;
    int32_t field_0c;
    uint8_t payload[1];
};

void BSTScatterTableBase_KillTable_WaitingOnQuestStageItemScripts(void* payload, void* info, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Assigns a counted reference, releasing the previous target and freeing it when its count reaches zero.
SharedBlock** BSTSmartPointer_operator_assign_BGSGameScriptQuestCallbackMgr_5(SharedBlock** self, SharedBlock** aRhs)
{
    SharedBlock* block = *aRhs;
    SharedBlock* ptmp = *self;
    if (block != ptmp) {
        if (block)
            _InterlockedIncrement(reinterpret_cast<long*>(&block->uiRefCount));
        *self = block;
        if (ptmp && _InterlockedDecrement(reinterpret_cast<long*>(&ptmp->uiRefCount)) == 0) {
            BSTScatterTableBase_KillTable_WaitingOnQuestStageItemScripts(ptmp->payload, &BSTScatterTableKernel_NoOpFunctor_WaitingOnQuestStageItemScripts, true);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, ptmp, 0);
        }
    }
    return self;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BGSGameScriptQuestCallbackMgr_5

// @f4 0x1413502c0  bssystem/BSTSmartPointer.h:175
namespace ns_BSTSmartPointer_operator_assign_BGSGameScriptQuestCallbackMgr_6 {
// BSTSmartPointer_operator_assign_BGSGameScriptQuestCallbackMgr_6: assigns a raw pointer to a counted pointer: the new object gains a reference first; when the old one
// loses its last reference it is deleted (its destructor empties its table, handing each entry to BSTScatterTableKernel_NoOpFunctor_WaitingOnQuestStageItemScripts and
// releasing the entry block; the memory goes back to the heap). The pointer, the object and its table are private
// stand-ins (the count at +0); MemoryManager::Deallocate is bound by name.

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

static inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

typedef void (*EntryCallback)(void* key, void* value);

void BSTScatterTableKernel_NoOpFunctor_WaitingOnQuestStageItemScripts(void* key, void* value);   // destroys one entry

struct EntryTable
{
    void BSTScatterTableBase_KillTable_WaitingOnQuestStageItemScripts(EntryCallback callback, bool release);   // empties the table

    uint8_t unknown000[0x8];
};

struct GameScript_QuestMgrInternal_WaitingOnQuestStageScripts
{
    ~GameScript_QuestMgrInternal_WaitingOnQuestStageScripts() { table.BSTScatterTableBase_KillTable_WaitingOnQuestStageItemScripts(BSTScatterTableKernel_NoOpFunctor_WaitingOnQuestStageItemScripts, true); }

    static void operator delete(void* pointer) { GetMemoryManager().Deallocate(pointer, false); }

    long uiRefCount;
    uint8_t unknown004[0xc];
    EntryTable table;
};

class CountedPointer
{
public:
    CountedPointer& BSTSmartPointer_operator_assign_BGSGameScriptQuestCallbackMgr_6(GameScript_QuestMgrInternal_WaitingOnQuestStageScripts* ptr);

    GameScript_QuestMgrInternal_WaitingOnQuestStageScripts* _ptr;
};

CountedPointer& CountedPointer::BSTSmartPointer_operator_assign_BGSGameScriptQuestCallbackMgr_6(GameScript_QuestMgrInternal_WaitingOnQuestStageScripts* apRhs)
{
    GameScript_QuestMgrInternal_WaitingOnQuestStageScripts* ptmp = _ptr;
    if (apRhs != ptmp)
    {
        if (apRhs)
            _InterlockedIncrement(&apRhs->uiRefCount);
        _ptr = apRhs;
        if (ptmp && _InterlockedDecrement(&ptmp->uiRefCount) == 0)
            delete ptmp;
    }
    return *this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BGSGameScriptQuestCallbackMgr_6

// @f4 0x141350360  bssystem/BSTSmartPointer.h:194
namespace ns_BSTSmartPointer_operator_assign_BGSGameScriptQuestCallbackMgr_7 {
// BSTSmartPointer_operator_assign_BGSGameScriptQuestCallbackMgr_7: assigns one counted pointer to another: the new object gains a reference first; when the old one loses
// its last reference it is deleted (its destructor destroys its member at +8 with BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_dtor; the memory goes back
// to the heap). The pointer and the object are private stand-ins (the count at +0); MemoryManager::Deallocate is bound
// by name.

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

static inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

struct ObjectMember
{
    uint8_t unknown000[0x8];
};

void BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_dtor(ObjectMember* member);   // the member's destructor

struct GameScript_QuestMgrInternal_WaitingOnQuestStartScripts
{
    ~GameScript_QuestMgrInternal_WaitingOnQuestStartScripts() { BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_dtor(&member); }

    static void operator delete(void* pointer) { GetMemoryManager().Deallocate(pointer, false); }

    long uiRefCount;
    uint8_t unknown004[0x4];
    ObjectMember member;
};

class BSTSmartPointer
{
public:
    BSTSmartPointer& BSTSmartPointer_operator_assign_BGSGameScriptQuestCallbackMgr_7(const BSTSmartPointer& other);

    GameScript_QuestMgrInternal_WaitingOnQuestStartScripts* pPtr;
};

BSTSmartPointer& BSTSmartPointer::BSTSmartPointer_operator_assign_BGSGameScriptQuestCallbackMgr_7(const BSTSmartPointer& aRhs)
{
    GameScript_QuestMgrInternal_WaitingOnQuestStartScripts* ptr = aRhs.pPtr;
    GameScript_QuestMgrInternal_WaitingOnQuestStartScripts* old = pPtr;
    if (ptr != old)
    {
        if (ptr)
            _InterlockedIncrement(&ptr->uiRefCount);
        pPtr = ptr;
        if (old && _InterlockedDecrement(&old->uiRefCount) == 0)
            delete old;
    }
    return *this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BGSGameScriptQuestCallbackMgr_7

// @f4 0x1413503e0  bssystem/BSTSmartPointer.h:175
namespace ns_BSTSmartPointer_operator_assign_BGSGameScriptQuestCallbackMgr_8 {
extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

// The value held by a shared block, torn down by BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_dtor.
struct SharedValue3503e0
{
	void* unk00;  // 00
};

void BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_dtor(SharedValue3503e0* a_value);

// A shared block from the memory manager: its reference count first, the value at +8.
struct GameScript_QuestMgrInternal_WaitingOnQuestStartScripts
{
	volatile long       uiRefCount;  // 00
	uint32_t            unk04;       // 04
	SharedValue3503e0   m_value;     // 08
};

// A counted pointer to a shared block.
struct BSTSmartPointer
{
	GameScript_QuestMgrInternal_WaitingOnQuestStartScripts* pPtr;  // 00

	BSTSmartPointer* BSTSmartPointer_operator_assign_BGSGameScriptQuestCallbackMgr_8(GameScript_QuestMgrInternal_WaitingOnQuestStartScripts* a_block);
};

// Assignment: takes a reference to the new block, then drops the old one; the last reference tears the value down
// and gives the block back to the memory manager (set up first if needed). Returns this.
BSTSmartPointer* BSTSmartPointer::BSTSmartPointer_operator_assign_BGSGameScriptQuestCallbackMgr_8(GameScript_QuestMgrInternal_WaitingOnQuestStartScripts* apRhs)
{
	GameScript_QuestMgrInternal_WaitingOnQuestStartScripts* old = pPtr;
	if (apRhs != old) {
		if (apRhs) {
			_InterlockedIncrement(&apRhs->uiRefCount);
		}
		pPtr = apRhs;
		if (old && _InterlockedDecrement(&old->uiRefCount) == 0) {
			BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_dtor(&old->m_value);
			if (MemoryManager_Instance_uiinitFence != 2)
				MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
			MemoryManager_Instance_cbuffer.Deallocate(old, false);
		}
	}
	return this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BGSGameScriptQuestCallbackMgr_8

// @f4 0x141350a10  game/script/eventhandlers/BGSGameScriptQuestCallbackMgr.cpp:98
namespace ns_GameScript_SaveItemsDoneFunctor_operator_call {
namespace BSStorageDefs
{
enum ErrorCode
{
    kSuccess = 0
};

// src: PC_PDB_2019 (BSStorageDefs::StreamBuffer)
struct StreamBuffer
{
    char* Capacity;
    char* Buffer;
    char* pHead;
};
} // namespace BSStorageDefs

// src: PC_PDB_2019 (BSStorage)
class BSStorage
{
public:
    virtual ~BSStorage();
    virtual void GetSize();
    virtual void GetPosition();
    virtual void Seek();
    virtual void Read();
    virtual BSStorageDefs::ErrorCode Write(unsigned __int64 auiNumBytes, const void* apData);

    template <class T> BSStorageDefs::ErrorCode Write(T aValue)
    {
        if (UseStreamBuffer && upStreamBuffer)
        {
            BSStorageDefs::ErrorCode eResult = PrepareStreamBuffer(sizeof(T));
            if (eResult != BSStorageDefs::kSuccess)
                return eResult;
            BSStorageDefs::StreamBuffer* pBuffer = upStreamBuffer;
            const T kValue = aValue;
            *reinterpret_cast<T*>(pBuffer->pHead) = kValue;
            pBuffer->pHead += sizeof(T);
            return BSStorageDefs::kSuccess;
        }
        return Write(sizeof(T), &aValue);
    }

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(unsigned __int64 auiNumBytes);

public:
    void* pUnknown08;
    BSStorageDefs::StreamBuffer* upStreamBuffer;
    bool UseStreamBuffer;
};

namespace BSContainer
{
enum ForEachResult
{
    Stop = 0,
    Continue = 1
};
} // namespace BSContainer

namespace GameScript
{
// Saves each completed quest stage.  src: PC_PDB_2019 (`anonymous namespace'::SaveItemsDoneFunctor)
struct SaveItemsDoneFunctor
{
    BSContainer::ForEachResult operator()(unsigned int auiStageID, bool abDoneFlag);

    bool bSuccess;
    BSStorage* rkStorage;
};

// src: PC_PDB_2019 0x141350a10
BSContainer::ForEachResult SaveItemsDoneFunctor::operator()(unsigned int auiStageID, bool abDoneFlag)
{
    bSuccess = bSuccess && rkStorage->Write(auiStageID) == BSStorageDefs::kSuccess;
    bSuccess = bSuccess && rkStorage->Write(abDoneFlag != false) == BSStorageDefs::kSuccess;
    return bSuccess ? BSContainer::Continue : BSContainer::Stop;
}
} // namespace GameScript
}   // namespace ns_GameScript_SaveItemsDoneFunctor_operator_call

// @f4 0x141350b10  game/script/eventhandlers/BGSGameScriptQuestCallbackMgr.cpp:309
namespace ns_GameScript_UnregisterAliasForEventsFunctor_operator_call {
void GameVM_UnregisterForAllEvents_uint64(char*, char*);
extern char* BSTSingletonSDMBase_pinstanceS_GameVM;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t GameScript_UnregisterAliasForEventsFunctor_operator_call(char* arg0, char* apAlias)
{
    if (apAlias != 0) {
        char* value1 = *reinterpret_cast<char**>(arg0);
        char* value2 = *reinterpret_cast<char**>(value1);
        char* result3 = (*reinterpret_cast<char* (***)(char*, uint32_t, char*)>(value1))[7](value1, 0xA0, apAlias);
        char* value4 = BSTSingletonSDMBase_pinstanceS_GameVM;
        GameVM_UnregisterForAllEvents_uint64(value4, result3);
    }
    return BSContainer::Continue;
}
}   // namespace ns_GameScript_UnregisterAliasForEventsFunctor_operator_call

// @f4 0x141350b50  game/script/eventhandlers/BGSGameScriptQuestCallbackMgr.cpp:251
namespace ns_GameScript_WriteScriptsWithStageFunctor_operator_call {
bool GameScript_ScriptWithStage_Save(void* argument, void* item);

struct Condition {
    uint32_t GameScript_WriteScriptsWithStageFunctor_operator_call(void* argument);

    bool bSuccess;
    void* rkStorage;
};

// Re-evaluates the condition: it stays enabled only while it already was and the probe of its item still holds.
// Returns the new state as an integer.
uint32_t Condition::GameScript_WriteScriptsWithStageFunctor_operator_call(void* akValue)
{
    bSuccess = bSuccess && GameScript_ScriptWithStage_Save(akValue, rkStorage);
    return bSuccess != false;
}
}   // namespace ns_GameScript_WriteScriptsWithStageFunctor_operator_call

// @f4 0x141350bb0
namespace ns_BSTEventSink_TESQuestStartStopEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESQuestStartStopEvent;

// src: RTTI (BSTEventSink<TESQuestStartStopEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_TESQuestStartStopEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<TESQuestStartStopEvent>::BSTEventSink_TESQuestStartStopEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_TESQuestStartStopEvent_scalar_deleting_dtor

// @f4 0x141350c00
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_WaitingOnProcessEventScripts {
class MemoryManager;

struct SharedValueArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase elements;
};

struct GameScript_QuestMgrInternal_WaitingOnProcessEventScripts {
    volatile long uiRefCount;
    SharedValueArray array;
};

struct BSTScatterTableEntry {
    void* unknown00;
    GameScript_QuestMgrInternal_WaitingOnProcessEventScripts* Value;
    void* pNext;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

void BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_dtor(SharedValueArray* array);
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

// src: reasoned name from releasing the shared array before optionally freeing its owner.
BSTScatterTableEntry* DestroySharedValueArrayOwner(BSTScatterTableEntry* owner, uint32_t flags)
{
    GameScript_QuestMgrInternal_WaitingOnProcessEventScripts* control = owner->Value;
    owner->pNext = nullptr;
    if (control && _InterlockedDecrement(&control->uiRefCount) == 0) {
        BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_dtor(&control->array);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, control, false);
    }
    if ((flags & 1) != 0) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, owner, false);
    }
    return owner;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_WaitingOnProcessEventScripts

// @f4 0x141350cb0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_WaitingOnQuestStageItemScripts {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSTScatterTableEntry_dtor_WaitingOnQuestStageItemScripts(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableEntry_scalar_deleting_dtor_WaitingOnQuestStageItemScripts(void* apArg1, int apArg2)
{
    BSTScatterTableEntry_dtor_WaitingOnQuestStageItemScripts(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_WaitingOnQuestStageItemScripts

// @f4 0x141350d10
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_WaitingOnQuestStageScripts {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct ValueHandle
{
    void BSTScatterTableEntry_dtor_WaitingOnQuestStageScripts();
    ValueHandle* BSTScatterTableEntry_scalar_deleting_dtor_WaitingOnQuestStageScripts(uint32_t flags);
};

ValueHandle* ValueHandle::BSTScatterTableEntry_scalar_deleting_dtor_WaitingOnQuestStageScripts(uint32_t flags)
{
    BSTScatterTableEntry_dtor_WaitingOnQuestStageScripts();
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_WaitingOnQuestStageScripts

// @f4 0x141350d70
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_WaitingOnQuestStartScripts {
class MemoryManager;

struct SharedValueArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase elements;
};

struct GameScript_QuestMgrInternal_WaitingOnQuestStartScripts {
    volatile long uiRefCount;
    SharedValueArray array;
};

struct BSTScatterTableEntry {
    void* unknown00;
    GameScript_QuestMgrInternal_WaitingOnQuestStartScripts* Value;
    void* pNext;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

void BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_dtor(SharedValueArray* array);
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

// src: reasoned name from releasing the shared array before optionally freeing its owner.
BSTScatterTableEntry* DestroySharedValueArrayOwner(BSTScatterTableEntry* owner, uint32_t flags)
{
    GameScript_QuestMgrInternal_WaitingOnQuestStartScripts* control = owner->Value;
    owner->pNext = nullptr;
    if (control && _InterlockedDecrement(&control->uiRefCount) == 0) {
        BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_dtor(&control->array);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, control, false);
    }
    if ((flags & 1) != 0) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, owner, false);
    }
    return owner;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_WaitingOnQuestStartScripts

// @f4 0x141350e20
namespace ns_GameScript_QuestCallbackMgr_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void GameScript_QuestCallbackMgr_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* GameScript_QuestCallbackMgr_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    GameScript_QuestCallbackMgr_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_GameScript_QuestCallbackMgr_scalar_deleting_dtor

// @f4 0x141350e80
namespace ns_GameScript_ScriptWithStage_scalar_deleting_dtor {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct IVirtualMachine {
    void** vtable;
    volatile long uiRefCount;
};

struct ScriptWithStage {
    uint8_t unk00[0x10];
    IVirtualMachine* pVM;
};

extern "C" ScriptWithStage* GameScript_ScriptWithStage_scalar_deleting_dtor(ScriptWithStage* self, uint32_t flags)
{
    IVirtualMachine* ref = self->pVM;
    if (ref != nullptr) {
        if (_InterlockedDecrement(&ref->uiRefCount) == 0) {
            ref->vtable[0];
            reinterpret_cast<void(*)(IVirtualMachine*, int)>(ref->vtable[0])(ref, 1);
        }
    }
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2U) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_GameScript_ScriptWithStage_scalar_deleting_dtor

// @f4 0x141350ef0
namespace ns_GameScript_SuspendedScript_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

extern "C" void MemoryManager_UpdateInitState(void* buffer, unsigned* fence);   // MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern "C" void MemoryManager_Deallocate(void* buffer, void* object, bool release); // MemoryManager::Deallocate  // src: PDB 1.10.155

// Reference-counted script VM a suspended script keeps alive.  src: PDB 1.10.155
struct IVirtualMachine
{
    virtual ~IVirtualMachine();  // vtable slot 0
    volatile long uiRefCount;                     // offset 8
};

// GameScript::SuspendedScript: stack id and the smart pointer to its VM.  src: PDB 1.10.155
struct SuspendedScript
{
    uint32_t uiStackID;      // offset 0
    IVirtualMachine* pVM;     // offset 8
};

// GameScript::SuspendedScript::`scalar deleting destructor'  // src: PDB 1.10.155
SuspendedScript* GameScript_SuspendedScript_scalar_deleting_dtor(SuspendedScript* self, int flags)
{
    IVirtualMachine* vm = self->pVM;
    if (vm && _InterlockedDecrement(&vm->uiRefCount) == 0)
        delete vm;
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_GameScript_SuspendedScript_scalar_deleting_dtor

// @f4 0x141350f60
namespace ns_GameScript_QuestMgrInternal_WaitingOnProcessEventScripts_scalar_deleting_dtor {
struct HeapManager;
extern HeapManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(HeapManager* heap, int* state);
void MemoryManager_Deallocate(HeapManager* heap, void* block, bool aligned);

struct Member08
{
    void BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_dtor();
};

struct WaitingOnProcessEventScripts
{
    uint64_t unk00;
    Member08 member;

    WaitingOnProcessEventScripts* GameScript_QuestMgrInternal_WaitingOnProcessEventScripts_scalar_deleting_dtor(uint32_t flags);
};

// Scalar deleting destructor: destroys the member at +0x08, then frees the object when bit 0 is set.
WaitingOnProcessEventScripts* WaitingOnProcessEventScripts::GameScript_QuestMgrInternal_WaitingOnProcessEventScripts_scalar_deleting_dtor(uint32_t flags)
{
    member.BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_dtor();
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_GameScript_QuestMgrInternal_WaitingOnProcessEventScripts_scalar_deleting_dtor

// @f4 0x141350fc0
namespace ns_GameScript_WaitingOnQuestStageItemScripts_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct Member8
{
	char data[0x20];
};

struct Member28
{
	char data[0x8];
};

struct WaitingOnQuestStageItemScripts
{
	char pad00[0x8];
	Member8 kScripts;
	Member28 k28;
};
void BSTScatterTableBase_dtor_uint_bool(void* apThis);
void BSTArray_GameScript_SuspendedScript_BSTArrayHeapAllocator_dtor(void* apThis);

WaitingOnQuestStageItemScripts* GameScript_WaitingOnQuestStageItemScripts_scalar_deleting_dtor(WaitingOnQuestStageItemScripts* apThis, unsigned int auiFlags)
{
	BSTScatterTableBase_dtor_uint_bool(&apThis->k28);
	BSTArray_GameScript_SuspendedScript_BSTArrayHeapAllocator_dtor(&apThis->kScripts);
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_GameScript_WaitingOnQuestStageItemScripts_scalar_deleting_dtor

// @f4 0x141351030
namespace ns_GameScript_QuestMgrInternal_WaitingOnQuestStageScripts_scalar_deleting_dtor {
struct WaitingOnQuestStageScripts {
    uint8_t header[0x10];
    uint8_t members[0x10];
};

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BSTScatterTableKernel_NoOpFunctor_WaitingOnQuestStageItemScripts(void* member);
void BSTScatterTableBase_KillTable_WaitingOnQuestStageItemScripts(void* members, void (*destroy)(void*), bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

void* GameScript_QuestMgrInternal_WaitingOnQuestStageScripts_scalar_deleting_dtor(WaitingOnQuestStageScripts* object, uint32_t flags)
{
    BSTScatterTableBase_KillTable_WaitingOnQuestStageItemScripts(object->members, BSTScatterTableKernel_NoOpFunctor_WaitingOnQuestStageItemScripts, true);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_GameScript_QuestMgrInternal_WaitingOnQuestStageScripts_scalar_deleting_dtor

// @f4 0x1413510a0
namespace ns_GameScript_QuestMgrInternal_WaitingOnQuestStartScripts_scalar_deleting_dtor {
struct MemoryManager;
struct ScriptEntry;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, uint32_t options);

struct ScriptEntryArray
{
    ScriptEntry* entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t count;
};

void BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_dtor(ScriptEntryArray* entries);

struct WaitingOnQuestStartScripts
{
    const void* dispatch;
    ScriptEntryArray entries;

    WaitingOnQuestStartScripts* GameScript_QuestMgrInternal_WaitingOnQuestStartScripts_scalar_deleting_dtor(uint32_t deleteFlags);
};

WaitingOnQuestStartScripts* WaitingOnQuestStartScripts::GameScript_QuestMgrInternal_WaitingOnQuestStartScripts_scalar_deleting_dtor(uint32_t deleteFlags)
{
    BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_dtor(&entries);
    if (deleteFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_GameScript_QuestMgrInternal_WaitingOnQuestStartScripts_scalar_deleting_dtor

// @f4 0x141351140  bscore/BSTArray.inl:602
namespace ns_BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_Add_BGSGameScriptQuestCallbackMgr {
struct Object;
struct ScriptWithStage;
struct Elem2_0;
struct IVirtualMachine;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct ScriptWithStage
{
	unsigned char bSetStageOnStart;
	char pad01[0x3];
	unsigned int uiStageToSet;
	unsigned int uiStackID;
	char pad0c[0x4];
	IVirtualMachine* pVM;
};

struct Elem2_0
{
	unsigned char bSetStageOnStart;
	char pad01[0x3];
	unsigned int uiStageToSet;
	unsigned int uiStackID;
	char pad0c[0x4];
	IVirtualMachine* pVM;
};

struct IVirtualMachine
{
	char pad00[0x8];
	volatile long uiRefCount;
};

unsigned int BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_Add_BGSGameScriptQuestCallbackMgr(Object* apThis, ScriptWithStage* amValue)
{
	unsigned int capacity2 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int iindex = apThis->k10.AddUninitialized(kLocalm18, capacity2, 0x18);
	unsigned int v1 = (unsigned int)iindex;
	Elem2_0* ploc = (Elem2_0*)&((Elem2_0*)apThis->k0.data)[(unsigned __int64)(v1)];
	if (ploc)
	{
	ploc->bSetStageOnStart = (unsigned char)amValue->bSetStageOnStart;
	ploc->uiStageToSet = amValue->uiStageToSet;
	ploc->uiStackID = amValue->uiStackID;
	ploc->pVM = amValue->pVM;
	IVirtualMachine* p102 = amValue->pVM;
	if (p102)
	{
	_InterlockedIncrement(&p102->uiRefCount);
	}
	}
	return v1;
}
}   // namespace ns_BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_Add_BGSGameScriptQuestCallbackMgr

// @f4 0x1413511c0  bscore/BSTArray.inl:584
namespace ns_BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_Add_BGSGameScriptQuestCallbackMgr_2 {
struct Object;
struct ScriptWithStage;
struct Elem2_0;
struct IVirtualMachine;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct ScriptWithStage
{
	unsigned char bSetStageOnStart;
	char pad01[0x3];
	unsigned int uiStageToSet;
	unsigned int uiStackID;
	char pad0c[0x4];
	IVirtualMachine* pVM;
};

struct Elem2_0
{
	unsigned char u0;
	char pad01[0x3];
	unsigned int u4;
	unsigned int u8;
	char pad0c[0x4];
	IVirtualMachine* p10;
};

struct IVirtualMachine
{
	char pad00[0x8];
	volatile long uiRefCount;
};

unsigned int BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_Add_BGSGameScriptQuestCallbackMgr_2(Object* apThis, ScriptWithStage* aValue)
{
	unsigned int capacity2 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int iindex = apThis->k10.AddUninitialized(kLocalm18, capacity2, 0x18);
	unsigned int v1 = (unsigned int)iindex;
	if ((unsigned int)iindex != 0xffffffff)
	{
	Elem2_0* v2 = (Elem2_0*)&((Elem2_0*)apThis->k0.data)[(unsigned __int64)v1];
	if (v2)
	{
	v2->u0 = (unsigned char)aValue->bSetStageOnStart;
	v2->u4 = aValue->uiStageToSet;
	v2->u8 = aValue->uiStackID;
	v2->p10 = aValue->pVM;
	IVirtualMachine* p102 = aValue->pVM;
	if (p102)
	{
	_InterlockedIncrement(&p102->uiRefCount);
	}
	}
	}
	return v1;
}
}   // namespace ns_BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_Add_BGSGameScriptQuestCallbackMgr_2

// @f4 0x141351250  bscore/BSTArray.inl:602
namespace ns_BSTArray_GameScript_SuspendedScript_BSTArrayHeapAllocator_Add_BGSGameScriptQuestCallbackMgr {
struct Object;
struct SuspendedScript;
struct GameScript_SuspendedScript;
struct IVirtualMachine;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct SuspendedScript
{
	unsigned int uiStackID;
	char pad04[0x4];
	IVirtualMachine* pVM;
};

struct GameScript_SuspendedScript
{
	unsigned int uiStackID;
	char pad04[0x4];
	IVirtualMachine* pVM;
};

struct IVirtualMachine
{
	char pad00[0x8];
	volatile long uiRefCount;
};

unsigned int BSTArray_GameScript_SuspendedScript_BSTArrayHeapAllocator_Add_BGSGameScriptQuestCallbackMgr(Object* apThis, SuspendedScript* amValue)
{
	unsigned int capacity2 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int iindex = apThis->k10.AddUninitialized(kLocalm18, capacity2, 0x10);
	GameScript_SuspendedScript* ploc = (GameScript_SuspendedScript*)&((GameScript_SuspendedScript*)apThis->k0.data)[(unsigned __int64)((unsigned int)iindex)];
	if (ploc)
	{
	ploc->uiStackID = amValue->uiStackID;
	ploc->pVM = amValue->pVM;
	IVirtualMachine* v2 = amValue->pVM;
	if (v2)
	{
	_InterlockedIncrement(&v2->uiRefCount);
	}
	}
	return iindex;
}
}   // namespace ns_BSTArray_GameScript_SuspendedScript_BSTArrayHeapAllocator_Add_BGSGameScriptQuestCallbackMgr

// @f4 0x1413512c0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_ScriptWithStage {
struct GameScript_Anonymous_namespace_ScriptWithStage;  // GameScript::`anonymous_namespace'::ScriptWithStage

// BSTArray<GameScript::`anonymous_namespace'::ScriptWithStage, BSTArrayHeapAllocator>
struct GameScript_Anonymous_namespace_ScriptWithStageArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t GameScript_Anonymous_namespace_ScriptWithStageArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 24  /* sizeof(GameScript::`anonymous_namespace'::ScriptWithStage) */);
}
}   // namespace ns_BSTArray_AddUninitialized_ScriptWithStage

// @f4 0x141351300  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_SuspendedScript {
struct GameScript_SuspendedScript;  // GameScript::SuspendedScript

// BSTArray<GameScript::SuspendedScript, BSTArrayHeapAllocator>
struct GameScript_SuspendedScriptArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t GameScript_SuspendedScriptArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(GameScript::SuspendedScript) */);
}
}   // namespace ns_BSTArray_AddUninitialized_SuspendedScript

// @f4 0x141351340  game/script/eventhandlers/BGSGameScriptQuestCallbackMgr.cpp:556
namespace ns_GameScript_QuestMgrInternal_WaitingOnProcessEventScripts_AddWaitingScript {
// The virtual machine handle retains a reference while it is queued.  src: PDB 1.10.155
namespace BSScript
{
    struct IVirtualMachine
    {
        virtual ~IVirtualMachine();
        long uiRefCount;
    };
}

// One queued script: a completion flag, a stage, the stack id and the VM.  src: PDB 1.10.155
struct ScriptWithStage
{
    uint8_t flag;
    uint32_t reserved;
    uint32_t stackID;
    BSScript::IVirtualMachine* vm;
};

// The block an array grows: its allocator followed by the shared array base.  src: PDB 1.10.155
struct ArrayBlock
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;
};

// Callback value passed to AddUninitialized; points back at the array.  src: PDB 1.10.155
struct ArrayFunctor
{
    const void* vftable;
    BSTArrayHeapAllocator* allocator;
};

// vftable of BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>.  src: RTTI
extern const unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];

namespace GameScript
{
    namespace QuestMgrInternal
    {
        struct WaitingOnProcessEventScripts // src: PC_PDB_2019 0x141351340
        {
            uint64_t refCountStorage;
            ArrayBlock kScripts;

            void AddWaitingScript(unsigned int auiStackID, BSScript::IVirtualMachine* apVM); // src: PC_PDB_2019 0x141351340
        };

        void WaitingOnProcessEventScripts::AddWaitingScript(unsigned int auiStackID, BSScript::IVirtualMachine* apVM)
        {
            if (apVM)
                _InterlockedIncrement(&apVM->uiRefCount);

            ArrayBlock* block = &kScripts;
            uint32_t iAllocSize = block->allocator.capacity;

            ArrayFunctor functor;
            functor.vftable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
            functor.allocator = &block->allocator;

            uint32_t index = block->array.AddUninitialized(
                reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), iAllocSize, 0x18);

            ScriptWithStage* entry = reinterpret_cast<ScriptWithStage*>(block->allocator.data) + index;
            if (entry)
            {
                entry->flag = 0;
                entry->reserved = 0;
                entry->stackID = auiStackID;
                entry->vm = apVM;

                if (apVM)
                    _InterlockedIncrement(&apVM->uiRefCount);
            }

            if (apVM && _InterlockedDecrement(&apVM->uiRefCount) == 0)
                delete apVM;
        }
    }
}
}   // namespace ns_GameScript_QuestMgrInternal_WaitingOnProcessEventScripts_AddWaitingScript

// @f4 0x1413513e0  game/script/eventhandlers/BGSGameScriptQuestCallbackMgr.cpp:126
namespace ns_GameScript_WaitingOnQuestStageItemScripts_AddWaitingScript {
// A reference-counted object (count at 0x08, deleting destructor first in the vtable).
class IVirtualMachine
{
public:
    virtual ~IVirtualMachine();
    volatile long uiRefCount; // 0x08
};

// src: Gamebryo NiPointer
struct LocalNiPointer
{
    LocalNiPointer(IVirtualMachine* object) : object(object)
    {
        if (object)
            _InterlockedIncrement(&object->uiRefCount);
    }
    LocalNiPointer(const LocalNiPointer& other) : object(other.object)
    {
        if (object)
            _InterlockedIncrement(&object->uiRefCount);
    }
    ~LocalNiPointer()
    {
        if (object && _InterlockedDecrement(&object->uiRefCount) == 0)
            delete object;
    }
    IVirtualMachine* object;
};

// An id with the object it names (16 bytes).
struct GameScript_WaitingOnQuestStageItemScripts_AddWaitingScript_Entry
{
    GameScript_WaitingOnQuestStageItemScripts_AddWaitingScript_Entry(uint32_t id, const LocalNiPointer& object) throw() : id(id), object(object) {}
    uint32_t            id;     // 0x00
    LocalNiPointer object; // 0x08
};

// src: Bethesda's BSTArray of entries
class GameScript_WaitingOnQuestStageItemScripts_AddWaitingScript_Array : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    void Add(uint32_t id, const LocalNiPointer& object) throw()
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(GameScript_WaitingOnQuestStageItemScripts_AddWaitingScript_Entry));
        new (&static_cast<GameScript_WaitingOnQuestStageItemScripts_AddWaitingScript_Entry*>(data)[index]) GameScript_WaitingOnQuestStageItemScripts_AddWaitingScript_Entry(id, object);
    }
};

// Reasoned: a list of objects by id (the array at 0x08).
struct WaitingOnQuestStageItemScripts
{
    void GameScript_WaitingOnQuestStageItemScripts_AddWaitingScript(uint32_t id, IVirtualMachine* object);

    uint64_t            unk00;
    GameScript_WaitingOnQuestStageItemScripts_AddWaitingScript_Array kScripts; // 0x08
};

void WaitingOnQuestStageItemScripts::GameScript_WaitingOnQuestStageItemScripts_AddWaitingScript(uint32_t auiStackID, IVirtualMachine* apVM)
{
    LocalNiPointer held(apVM);
    kScripts.Add(auiStackID, held);
}
}   // namespace ns_GameScript_WaitingOnQuestStageItemScripts_AddWaitingScript

// @f4 0x141351470  game/script/eventhandlers/BGSGameScriptQuestCallbackMgr.cpp:340
namespace ns_GameScript_QuestMgrInternal_WaitingOnQuestStartScripts_AddWaitingScript {
namespace BSScript {
class IVirtualMachine {
public:
    void** vtbl;              // +0
    volatile long uiRefCount;   // +8
};
} // namespace BSScript

namespace GameScript {
namespace QuestMgrInternal {

namespace {
struct ScriptWithStage {
    bool        bSetStageOnStart;  // +0x00
    uint32_t    uiStageToSet;      // +0x04
    uint32_t    uiStackID;         // +0x08
    void*       pVM;               // +0x10
};
struct BSIntrusiveRefCounted {
    uint32_t owningThread;
    volatile uint32_t refCount;
};
}

class WaitingOnQuestStartScripts {
    BSIntrusiveRefCounted refCountBase;  // +0x00
public:
    void AddWaitingScript(bool abSetStageOnStart, unsigned int auiStageToSet,
                          unsigned int auiStackID, BSScript::IVirtualMachine* apVM);

    BSTArrayHeapAllocator kScriptsAlloc;  // +0x08
    BSTArrayBase kScriptsBase;            // +0x18
};

} // namespace QuestMgrInternal
} // namespace GameScript

// src: PC_PDB_2019 0x141351470
void GameScript::QuestMgrInternal::WaitingOnQuestStartScripts::AddWaitingScript(
    bool abSetStageOnStart, unsigned int auiStageToSet,
    unsigned int auiStackID, BSScript::IVirtualMachine* apVM)
{
    if (apVM) _InterlockedIncrement(&apVM->uiRefCount);

    BSTArrayHeapAllocator* alloc = (BSTArrayHeapAllocator*)((char*)this + 8);
    BSTArrayBase* base = (BSTArrayBase*)((char*)alloc + 0x10);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(alloc);
    uint32_t index = base->AddUninitialized(functor, alloc->capacity, sizeof(ScriptWithStage));
    ScriptWithStage* item = (ScriptWithStage*)alloc->data + index;
    if (item) {
        item->bSetStageOnStart = abSetStageOnStart;
        item->uiStageToSet = auiStageToSet;
        item->uiStackID = auiStackID;
        item->pVM = apVM;
        if (apVM) _InterlockedIncrement(&apVM->uiRefCount);
    }
    if (apVM) {
        BSScript::IVirtualMachine* p = apVM;
        if (_InterlockedDecrement(&p->uiRefCount) == 0)
            delete (::BSScript::IVirtualMachine *)p;
    }
}
}   // namespace ns_GameScript_QuestMgrInternal_WaitingOnQuestStartScripts_AddWaitingScript

// @f4 0x141351530  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_WaitingOnProcessEventScripts {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_WaitingOnProcessEventScripts(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_WaitingOnProcessEventScripts

// @f4 0x141351580  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_WaitingOnQuestStageItemScripts {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_WaitingOnQuestStageItemScripts(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_WaitingOnQuestStageItemScripts

// @f4 0x1413515d0  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_WaitingOnQuestStageScripts {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_WaitingOnQuestStageScripts(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_WaitingOnQuestStageScripts

// @f4 0x141351620  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_WaitingOnQuestStartScripts {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_WaitingOnQuestStartScripts(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_WaitingOnQuestStartScripts

// @f4 0x1413517b0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_Clear {
// src: reasoned name (BSTArray<T>::Clear(bool freeMemory) shape): releases the smart pointer (+0x10) of every 24-byte
// entry, optionally frees the block, and empties the array.

class IVirtualMachine
{
public:
    virtual ~IVirtualMachine();

    volatile long refCount;   // 08
};

template <class T>
struct SmartPtr
{
    ~SmartPtr()
    {
        T* object = ptr;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            delete object;
    }

    T* ptr;
};

struct Entry
{
    void* unk00;                                     // 00
    void* unk08;                                     // 08
    SmartPtr<IVirtualMachine> object; // 10
};

class EntryArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    void Clear(bool freeMemory);
};

void EntryArray::Clear(bool abFreeMemory)
{
    Entry* items = (Entry*)data;
    if (items) {
        uint32_t count = size;
        for (uint32_t i = 0; i < count; ++i) {
            items->~Entry();
            ++items;
        }
        if (abFreeMemory)
            Deallocate();
        size = 0;
    }
}
}   // namespace ns_BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_Clear

// @f4 0x141351830  bscore/BSTArray.inl:1188
namespace ns_BSTArray_GameScript_SuspendedScript_BSTArrayHeapAllocator_Clear {
// A reference-counted object whose first virtual slot releases it when the count
// reaches zero.  src: reasoned name from the lock-decrement / virtual-release pattern
struct IVirtualMachine {
    virtual void release(int freeStorage) = 0;
    volatile long refCount;             // +0x08
};

// One managed element: the reference sits at offset 0x08 of a 16-byte element.
// src: reasoned name from the array stride and pointer offset
struct RefCountedElement {
    void* reserved;                     // +0x00
    IVirtualMachine* object;           // +0x08
};

// A BSTArray-like container: allocator block at 0x00 and element count at 0x10.
// src: RTTI (BSTArrayHeapAllocator) and the layout used by its allocator
struct BSTArray_GameScript_SuspendedScript : BSTArrayHeapAllocator {
    uint32_t iSize;                     // +0x10
};

void BSTArray_GameScript_SuspendedScript_BSTArrayHeapAllocator_Clear(BSTArray_GameScript_SuspendedScript* self, bool abFreeMemory)
{
    char* data = (char*)self->data;
    if (!data)
        return;

    uint32_t available = self->iSize;
    if (available) {
        size_t n = available;
        RefCountedElement* elem = (RefCountedElement*)data;
        do {
            IVirtualMachine* object = elem->object;
            if (object && _InterlockedDecrement(&object->refCount) == 0)
                object->release(1);
            ++elem;
        } while (--n);
    }

    if (abFreeMemory)
        self->Deallocate();
    self->iSize = 0;
}
}   // namespace ns_BSTArray_GameScript_SuspendedScript_BSTArrayHeapAllocator_Clear

// @f4 0x141351a00  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_WaitingOnProcessEventScripts {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_WaitingOnProcessEventScripts(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_WaitingOnProcessEventScripts

// @f4 0x141351a40  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_WaitingOnQuestStageItemScripts {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_WaitingOnQuestStageItemScripts(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_WaitingOnQuestStageItemScripts

// @f4 0x141351a80  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_WaitingOnQuestStageScripts {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_WaitingOnQuestStageScripts(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_WaitingOnQuestStageScripts

// @f4 0x141351ac0  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_WaitingOnQuestStartScripts {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_WaitingOnQuestStartScripts(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_WaitingOnQuestStartScripts

// @f4 0x141351b40  bscore/BSTArray.inl:1452
namespace ns_BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_DestructItems {
namespace GameScript {
namespace {
struct QuestScript {
    virtual ~QuestScript();
    long refCount;

};

struct ScriptWithStage {
    unsigned __int64 scriptHandle;
    unsigned stage;
    QuestScript* script;

    ~ScriptWithStage() {
        QuestScript* owned = script;
        if (owned && _InterlockedDecrement(&owned->refCount) == 0)
            delete owned;
    }
};
}
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

// src: PC_PDB_2019 0x141351b40
template <>
void BSTArray<GameScript::ScriptWithStage, BSTArrayHeapAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount)
{
    GameScript::ScriptWithStage* item = static_cast<GameScript::ScriptWithStage*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++item)
        item->~ScriptWithStage();
}
}   // namespace ns_BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_DestructItems

// @f4 0x141351ba0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_GameScript_SuspendedScript_BSTArrayHeapAllocator_DestructItems {
struct GameScript_SuspendedScript
{
    uint64_t key;
    RefCountedObject* pVM;
};

struct BSTArray_GameScript_SuspendedScript
{
    GameScript_SuspendedScript* pBuffer;
};

void BSTArray_GameScript_SuspendedScript_BSTArrayHeapAllocator_DestructItems(BSTArray_GameScript_SuspendedScript* array, uint32_t aiStartIndex, uint32_t aiCount)
{
    GameScript_SuspendedScript* ploc = array->pBuffer + aiStartIndex;
    for (uint32_t i = 0; i < aiCount; ++i)
    {
        RefCountedObject* object = ploc[i].pVM;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            delete object;
    }
}
}   // namespace ns_BSTArray_GameScript_SuspendedScript_BSTArrayHeapAllocator_DestructItems

// @f4 0x141351d20  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_5 {
struct BSTScatterTableEntry {
    uint32_t Key;
    uint32_t pad04;
    uint64_t Value;
    BSTScatterTableEntry* pNext;
};

struct BSTScatterTableKernel {
    uint32_t unk00;
    uint32_t uiSize;
    uint64_t m_next;
    BSTScatterTableEntry* pTerminator;

    BSTScatterTableEntry* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_5(BSTScatterTableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

BSTScatterTableEntry* BSTScatterTableKernel::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_5(BSTScatterTableEntry* apTable, uint32_t aHashValue, const uint32_t& aKey) const {
    BSTScatterTableEntry* presult = 0;
    if (apTable) {
        BSTScatterTableEntry* pentry = &apTable[aHashValue & (uiSize - 1)];
        if (pentry && pentry->pNext) {
            uint32_t k = aKey;
            do {
                if (pentry->Key == k) {
                    presult = pentry;
                    break;
                }
                pentry = pentry->pNext;
            } while (pentry && pentry != pTerminator);
        }
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_5

// @f4 0x141351d80  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_6 {
// One entry of the hash map: key, value, chain link.
struct Entry {
    uint32_t Key;            // 00
    void* Value;             // 08
    Entry* pNext;    // 10 (null when the slot is empty)
};

// A BSTScatterTable keyed by uint32_t.
struct ScatterTable {
    char pad00[4];
    uint32_t uiSize;          // 04
    char pad08[8];
    Entry* pTerminator;   // 10 (end of chain)

    Entry* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_6(Entry* entries, uint32_t hash, const uint32_t& key);
};

// BSTScatterTable::find: the entry for `key` in the chain of its bucket, or null.
Entry* ScatterTable::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_6(Entry* apTable, uint32_t aHashValue, const uint32_t& aKey)
{
    Entry* presult = NULL;
    if (apTable != NULL)
    {
        Entry* pentry = &apTable[aHashValue & (uiSize - 1)];
        if (pentry != NULL && pentry->pNext != NULL)
        {
            do
            {
                if (pentry->Key == aKey)
                {
                    presult = pentry;
                    break;
                }
                pentry = pentry->pNext;
            } while (pentry != NULL && pentry != pTerminator);
        }
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_6

// @f4 0x141351de0  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_7 {
struct BSTScatterTableEntry {
    uint32_t Key;
    uint32_t pad04;
    uint64_t Value;
    BSTScatterTableEntry* pNext;
};

struct BSTScatterTableKernel {
    uint32_t unk00;
    uint32_t uiSize;
    uint64_t m_next;
    BSTScatterTableEntry* pTerminator;

    BSTScatterTableEntry* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_7(BSTScatterTableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

BSTScatterTableEntry* BSTScatterTableKernel::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_7(BSTScatterTableEntry* apTable, uint32_t aHashValue, const uint32_t& aKey) const {
    BSTScatterTableEntry* presult = 0;
    if (apTable) {
        BSTScatterTableEntry* pentry = &apTable[aHashValue & (uiSize - 1)];
        if (pentry && pentry->pNext) {
            uint32_t k = aKey;
            do {
                if (pentry->Key == k) {
                    presult = pentry;
                    break;
                }
                pentry = pentry->pNext;
            } while (pentry && pentry != pTerminator);
        }
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_7

// @f4 0x141351e40  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_8 {
struct BSTScatterTableEntry {
    uint32_t Key;
    uint32_t pad04;
    uint64_t Value;
    BSTScatterTableEntry* pNext;
};

struct BSTScatterTableKernel {
    uint32_t unk00;
    uint32_t uiSize;
    uint64_t m_next;
    BSTScatterTableEntry* pTerminator;

    BSTScatterTableEntry* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_8(BSTScatterTableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

BSTScatterTableEntry* BSTScatterTableKernel::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_8(BSTScatterTableEntry* apTable, uint32_t aHashValue, const uint32_t& aKey) const {
    BSTScatterTableEntry* presult = 0;
    if (apTable) {
        BSTScatterTableEntry* pentry = &apTable[aHashValue & (uiSize - 1)];
        if (pentry && pentry->pNext) {
            uint32_t k = aKey;
            do {
                if (pentry->Key == k) {
                    presult = pentry;
                    break;
                }
                pentry = pentry->pNext;
            } while (pentry && pentry != pTerminator);
        }
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_8

// @f4 0x141351ea0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_WaitingOnProcessEventScripts {
struct BSTScatterTableEntry
{
    uint32_t Key;
    uintptr_t Value;
    BSTScatterTableEntry* pNext;
};

struct BSTScatterTableBase
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    BSTScatterTableEntry* pTerminator;
    uint64_t field_18;
    BSTScatterTableEntry* pTable;
};

extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);
extern void BSTSmartPointer_operator_assign_BGSGameScriptQuestCallbackMgr(void* destination, uintptr_t* source);

// Looks up a key in a chained scatter table and copies the value out if it is present.
bool BSTScatterTableBase_GetAtImpl_WaitingOnProcessEventScripts(BSTScatterTableBase* table, const uint32_t* aKey, void* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    BSTScatterTableEntry* found = 0;
    if (table->pTable) {
        BSTScatterTableEntry* entry = &table->pTable[size_t(hash) & (table->uiSize - 1)];
        if (entry && entry->pNext) {
            do {
                if (entry->Key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->pNext;
            } while (entry && entry != table->pTerminator);
        }
    }
    bool present = found != 0;
    if (present) {
        BSTSmartPointer_operator_assign_BGSGameScriptQuestCallbackMgr(aValue, &found->Value);
    }
    return present;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_WaitingOnProcessEventScripts

// @f4 0x141351f40  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_WaitingOnQuestStageItemScripts {
struct HashEntry
{
    uint32_t Key;
    uintptr_t Value;
    HashEntry* pNext;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    HashEntry* pTerminator;
    uint64_t field_18;
    HashEntry* pTable;
};

extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);
extern void BSTSmartPointer_operator_assign_BGSGameScriptQuestCallbackMgr_3(void* destination, uintptr_t* source);

// Looks up a key in a chained scatter table and copies the value out if it is present.
bool BSTScatterTableBase_GetAtImpl_WaitingOnQuestStageItemScripts(HashTable* table, const uint32_t* aKey, void* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    HashEntry* found = 0;
    if (table->pTable) {
        HashEntry* entry = &table->pTable[size_t(hash) & (table->uiSize - 1)];
        if (entry && entry->pNext) {
            do {
                if (entry->Key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->pNext;
            } while (entry && entry != table->pTerminator);
        }
    }
    bool present = found != 0;
    if (present) {
        BSTSmartPointer_operator_assign_BGSGameScriptQuestCallbackMgr_3(aValue, &found->Value);
    }
    return present;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_WaitingOnQuestStageItemScripts

// @f4 0x141351fe0  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_WaitingOnQuestStageScripts {
struct RegistryObject;
struct RegistryPointer
{
    RegistryObject* pPtr;
};

struct BSTScatterTableEntry
{
    uint32_t Key;
    RegistryPointer Value;
    BSTScatterTableEntry* pNext;
};

struct Registry
{
    uint32_t resizePolicy;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t firstFree;
    BSTScatterTableEntry* chainEnd;
    void* allocator;
    BSTScatterTableEntry* entries;
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t id, uint32_t seed);
RegistryPointer* BSTSmartPointer_operator_assign_BGSGameScriptQuestCallbackMgr_5(RegistryPointer* destination, const RegistryPointer* source);

inline BSTScatterTableEntry* FindEntry(const Registry* registry, const uint32_t& id, uint32_t hash)
{
    BSTScatterTableEntry* found = 0;
    if (registry->entries)
    {
        BSTScatterTableEntry* entry = registry->entries + (size_t(registry->capacity - 1) & size_t(hash));
        if (entry && entry->pNext)
        {
            do
            {
                if (entry->Key == id)
                {
                    found = entry;
                    break;
                }
                entry = entry->pNext;
            }
            while (entry && entry != registry->chainEnd);
        }
    }
    return found;
}

bool BSTScatterTableBase_GetAtImpl_WaitingOnQuestStageScripts(const Registry* registry, const uint32_t& aKey, RegistryPointer* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, aKey, 0);
    const BSTScatterTableEntry* entry = FindEntry(registry, aKey, hash);
    const bool found = entry != 0;
    if (found)
    {
        BSTSmartPointer_operator_assign_BGSGameScriptQuestCallbackMgr_5(aValue, &entry->Value);
    }
    return found;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_WaitingOnQuestStageScripts

// @f4 0x141352080  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_WaitingOnQuestStartScripts {
struct BSTScatterTableEntry
{
    uint32_t Key;
    uintptr_t Value;
    BSTScatterTableEntry* pNext;
};

struct BSTScatterTableBase
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    BSTScatterTableEntry* pTerminator;
    uint64_t field_18;
    BSTScatterTableEntry* pTable;
};

extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);
extern void BSTSmartPointer_operator_assign_BGSGameScriptQuestCallbackMgr_7(void* destination, uintptr_t* source);

// Looks up a key in a chained scatter table and copies the value out if it is present.
bool BSTScatterTableBase_GetAtImpl_WaitingOnQuestStartScripts(BSTScatterTableBase* table, const uint32_t* aKey, void* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    BSTScatterTableEntry* found = 0;
    if (table->pTable) {
        BSTScatterTableEntry* entry = &table->pTable[size_t(hash) & (table->uiSize - 1)];
        if (entry && entry->pNext) {
            do {
                if (entry->Key == *aKey) {
                    found = entry;
                    break;
                }
                entry = entry->pNext;
            } while (entry && entry != table->pTerminator);
        }
    }
    bool present = found != 0;
    if (present) {
        BSTSmartPointer_operator_assign_BGSGameScriptQuestCallbackMgr_7(aValue, &found->Value);
    }
    return present;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_WaitingOnQuestStartScripts

// @f4 0x141352120  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_WaitingOnProcessEventScripts {
// BSTScatterTableEntry<uint, BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnProcessEventScripts,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct BSTScatterTableEntry {
    uint32_t Key;
    void* Value;
    BSTScatterTableEntry* pNext;
};

// BSTScatterTableKernel for keys uint and values BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnProcessEventScripts,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct BSTScatterTableKernel {
    uint32_t pad00;
    uint32_t uiSize;   // a power of two
    uint32_t uiFree;
    uint32_t uiLastFree;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSTScatterTableEntry* GetNewEntry(BSTScatterTableEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSTScatterTableEntry* BSTScatterTableKernel::GetNewEntry(BSTScatterTableEntry* apTable)
{
    BSTScatterTableEntry* presult = nullptr;
    if (uiFree) {
        uint32_t mask = uiSize - 1;
        do {
            uiLastFree = (uiLastFree - 1) & mask;
            if (!apTable[uiLastFree].pNext) {
                presult = &apTable[uiLastFree];
            }
        } while (!presult);
        --uiFree;
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_WaitingOnProcessEventScripts

// @f4 0x141352180  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_WaitingOnQuestStageItemScripts {
// BSTScatterTableEntry<uint, BSTSmartPointer<GameScript::`anonymous_namespace'::WaitingOnQuestStageItemScripts,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct UintBSTSmartPointerGameScript_Anonymous_namespace_WaitingOnQuestStageItemScriptsBSTSmartPointerIntrusiveRefCountEntry {
    uint32_t Key;
    void* Value;
    UintBSTSmartPointerGameScript_Anonymous_namespace_WaitingOnQuestStageItemScriptsBSTSmartPointerIntrusiveRefCountEntry* pNext;
};

// BSTScatterTableKernel for keys uint and values BSTSmartPointer<GameScript::`anonymous_namespace'::WaitingOnQuestStageItemScripts,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct UintBSTSmartPointerGameScript_Anonymous_namespace_WaitingOnQuestStageItemScriptsBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t uiSize;   // a power of two
    uint32_t uiFree;
    uint32_t uiLastFree;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBSTSmartPointerGameScript_Anonymous_namespace_WaitingOnQuestStageItemScriptsBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(UintBSTSmartPointerGameScript_Anonymous_namespace_WaitingOnQuestStageItemScriptsBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBSTSmartPointerGameScript_Anonymous_namespace_WaitingOnQuestStageItemScriptsBSTSmartPointerIntrusiveRefCountEntry* UintBSTSmartPointerGameScript_Anonymous_namespace_WaitingOnQuestStageItemScriptsBSTSmartPointerIntrusiveRefCountEntryKernel::GetNewEntry(UintBSTSmartPointerGameScript_Anonymous_namespace_WaitingOnQuestStageItemScriptsBSTSmartPointerIntrusiveRefCountEntry* apTable)
{
    UintBSTSmartPointerGameScript_Anonymous_namespace_WaitingOnQuestStageItemScriptsBSTSmartPointerIntrusiveRefCountEntry* presult = nullptr;
    if (uiFree) {
        uint32_t mask = uiSize - 1;
        do {
            uiLastFree = (uiLastFree - 1) & mask;
            if (!apTable[uiLastFree].pNext) {
                presult = &apTable[uiLastFree];
            }
        } while (!presult);
        --uiFree;
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_WaitingOnQuestStageItemScripts

// @f4 0x1413521e0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_WaitingOnQuestStageScripts {
// BSTScatterTableEntry<uint, BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnQuestStageScripts,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct BSTScatterTableEntry {
    uint32_t Key;
    void* Value;
    BSTScatterTableEntry* pNext;
};

// BSTScatterTableKernel for keys uint and values BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnQuestStageScripts,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct BSTScatterTableKernel {
    uint32_t pad00;
    uint32_t uiSize;   // a power of two
    uint32_t uiFree;
    uint32_t uiLastFree;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSTScatterTableEntry* GetNewEntry(BSTScatterTableEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSTScatterTableEntry* BSTScatterTableKernel::GetNewEntry(BSTScatterTableEntry* apTable)
{
    BSTScatterTableEntry* presult = nullptr;
    if (uiFree) {
        uint32_t mask = uiSize - 1;
        do {
            uiLastFree = (uiLastFree - 1) & mask;
            if (!apTable[uiLastFree].pNext) {
                presult = &apTable[uiLastFree];
            }
        } while (!presult);
        --uiFree;
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_WaitingOnQuestStageScripts

// @f4 0x141352240  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_WaitingOnQuestStartScripts {
// BSTScatterTableEntry<uint, BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnQuestStartScripts,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct BSTScatterTableEntry {
    uint32_t Key;
    void* Value;
    BSTScatterTableEntry* pNext;
};

// BSTScatterTableKernel for keys uint and values BSTSmartPointer<GameScript::QuestMgrInternal::WaitingOnQuestStartScripts,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct BSTScatterTableKernel {
    uint32_t pad00;
    uint32_t uiSize;   // a power of two
    uint32_t uiFree;
    uint32_t uiLastFree;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSTScatterTableEntry* GetNewEntry(BSTScatterTableEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSTScatterTableEntry* BSTScatterTableKernel::GetNewEntry(BSTScatterTableEntry* apTable)
{
    BSTScatterTableEntry* presult = nullptr;
    if (uiFree) {
        uint32_t mask = uiSize - 1;
        do {
            uiLastFree = (uiLastFree - 1) & mask;
            if (!apTable[uiLastFree].pNext) {
                presult = &apTable[uiLastFree];
            }
        } while (!presult);
        --uiFree;
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_WaitingOnQuestStartScripts

// @f4 0x141352510  bscore/BSTArray.inl:1478
// src: REASONED moves the requested elements in the array’s allocated storage.
void MoveHeapArrayItemsOfSize10(uint8_t* array, uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount) {
    reinterpret_cast<BSTArrayBase*>(array + 0x10)->MoveItems(reinterpret_cast<BSTArrayHeapAllocator*>(array)->data, aiDestIndex, aiSrcIndex, aiCount, 0x10);
}

// @f4 0x141352540  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_WaitingOnProcessEventScripts {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_WaitingOnProcessEventScripts()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_WaitingOnProcessEventScripts

// @f4 0x141352550  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_WaitingOnQuestStageItemScripts {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_WaitingOnQuestStageItemScripts()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_WaitingOnQuestStageItemScripts

// @f4 0x141352560  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_WaitingOnQuestStageScripts {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_WaitingOnQuestStageScripts()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_WaitingOnQuestStageScripts

// @f4 0x141352570  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_WaitingOnQuestStartScripts {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_WaitingOnQuestStartScripts()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_WaitingOnQuestStartScripts

// @f4 0x141352580  game/script/eventhandlers/BGSGameScriptQuestCallbackMgr.cpp:120
// src: reasoned - negated dword field test at 0x18
bool GameScript_WaitingOnQuestStageItemScripts_QEmpty(void* self)
{
    return !(*(int*)((char*)self + 0x18));
}

// @f4 0x141352590  game/script/eventhandlers/BGSGameScriptQuestCallbackMgr.cpp:437
// An object with two signed 32-bit values at +0x14 and +0x18.
struct Counter
{
	void* unk00;   // 00
	void* unk08;   // 08
	int unk10;     // 10
	int kStages_uiSize;   // 14
	int kStages_uiFree;  // 18

	bool GameScript_QuestMgrInternal_WaitingOnQuestStageScripts_QEmpty() const;
};

// True when the two values are equal (their difference is zero).
bool Counter::GameScript_QuestMgrInternal_WaitingOnQuestStageScripts_QEmpty() const
{
	return kStages_uiSize - kStages_uiFree == 0;
}

// @f4 0x1413525a0  bscore/bstsingleton.h:200
namespace ns_BSTSingletonSDM_QInstance_QuestCallbackMgr {
// A global singleton pointer.
extern void* BSTSingletonSDMBase_pinstanceS_QuestCallbackMgr;

// Returns the singleton stored at BSTSingletonSDMBase_pinstanceS_QuestCallbackMgr.
void* BSTSingletonSDM_QInstance_QuestCallbackMgr()
{
    return BSTSingletonSDMBase_pinstanceS_QuestCallbackMgr;
}
}   // namespace ns_BSTSingletonSDM_QInstance_QuestCallbackMgr

// @f4 0x1413525b0  bscore/bstsingleton.h:138
namespace ns_BSTSingletonSDMBase_QInstance_QuestCallbackMgr {
// A global singleton pointer.
extern void* BSTSingletonSDMBase_pinstanceS_QuestCallbackMgr;

// Returns the singleton stored at BSTSingletonSDMBase_pinstanceS_QuestCallbackMgr.
void* BSTSingletonSDMBase_QInstance_QuestCallbackMgr()
{
    return BSTSingletonSDMBase_pinstanceS_QuestCallbackMgr;
}
}   // namespace ns_BSTSingletonSDMBase_QInstance_QuestCallbackMgr

// @f4 0x1413525c0  bscore/bstsingleton.h:81
namespace ns_BSTSingletonSDMBase_QInstancePtr_QuestCallbackMgr {
extern char BSTSingletonSDMBase_pinstanceS_QuestCallbackMgr;

class BGSProcedureRangeExecState
{
public:
    const void* BSTSingletonSDMBase_QInstancePtr_QuestCallbackMgr() const;
};

const void* BGSProcedureRangeExecState::BSTSingletonSDMBase_QInstancePtr_QuestCallbackMgr() const
{
    return &BSTSingletonSDMBase_pinstanceS_QuestCallbackMgr;
}
}   // namespace ns_BSTSingletonSDMBase_QInstancePtr_QuestCallbackMgr

// @f4 0x1413525d0  bscore/BSTScatterTable.h:1615
void* BSTScatterTableDefaultKVStorage_QKey_WaitingOnProcessEventScripts(void* value)
{
    return value;
}

// @f4 0x1413525e0  bscore/BSTScatterTable.h:1615
void* BSTScatterTableDefaultKVStorage_QKey_WaitingOnQuestStageItemScripts(void* value)
{
    return value;
}

// @f4 0x1413525f0  bscore/BSTScatterTable.h:1615
void* BSTScatterTableDefaultKVStorage_QKey_WaitingOnQuestStageScripts(void* value)
{
    return value;
}

// @f4 0x141352600  bscore/BSTScatterTable.h:1615
void* BSTScatterTableDefaultKVStorage_QKey_WaitingOnQuestStartScripts(void* value)
{
    return value;
}

// @f4 0x141352610  bscore/BSTScatterTable.h:77
void* BSTScatterTableEntry_QKey_WaitingOnProcessEventScripts(void* value)
{
    return value;
}

// @f4 0x141352620  bscore/BSTScatterTable.h:77
void* BSTScatterTableEntry_QKey_WaitingOnQuestStageItemScripts(void* value)
{
    return value;
}

// @f4 0x141352630  bscore/BSTScatterTable.h:77
void* BSTScatterTableEntry_QKey_WaitingOnQuestStageScripts(void* value)
{
    return value;
}

// @f4 0x141352640  bscore/BSTScatterTable.h:77
void* BSTScatterTableEntry_QKey_WaitingOnQuestStartScripts(void* value)
{
    return value;
}

// @f4 0x141352650  bscore/bsthashmap.h:309
namespace ns_BSTHashMapBase_QSize_WaitingOnProcessEventScripts {
struct BSTHashMapBase {
    char m_pad_0x0[0xc];
    int uiSize;
    int uiFree;
};
int BSTHashMapBase_QSize_WaitingOnProcessEventScripts(BSTHashMapBase* self) { return self->uiSize - self->uiFree; }
}   // namespace ns_BSTHashMapBase_QSize_WaitingOnProcessEventScripts

// @f4 0x141352660  bscore/bsthashmap.h:309
namespace ns_BSTHashMapBase_QSize_WaitingOnQuestStageItemScripts {
struct Obj {
    char m_pad_0x0[0xc];
    int uiSize;
    int uiFree;
};
int BSTHashMapBase_QSize_WaitingOnQuestStageItemScripts(Obj* self) { return self->uiSize - self->uiFree; }
}   // namespace ns_BSTHashMapBase_QSize_WaitingOnQuestStageItemScripts

// @f4 0x141352670  bscore/bsthashmap.h:309
namespace ns_BSTHashMapBase_QSize_WaitingOnQuestStageScripts {
struct BSTHashMapBase {
    char m_pad_0x0[0xc];
    int uiSize;
    int uiFree;
};
int BSTHashMapBase_QSize_WaitingOnQuestStageScripts(BSTHashMapBase* self) { return self->uiSize - self->uiFree; }
}   // namespace ns_BSTHashMapBase_QSize_WaitingOnQuestStageScripts

// @f4 0x141352680  bscore/bsthashmap.h:309
namespace ns_BSTHashMapBase_QSize_WaitingOnQuestStartScripts {
struct BSTHashMapBase {
    char m_pad_0x0[0xc];
    int uiSize;
    int uiFree;
};
int BSTHashMapBase_QSize_WaitingOnQuestStartScripts(BSTHashMapBase* self) { return self->uiSize - self->uiFree; }
}   // namespace ns_BSTHashMapBase_QSize_WaitingOnQuestStartScripts

// @f4 0x141352690  bscore/bsthashmap.h:309
namespace ns_BSTHashMapBase_QSize_uint_bool {
struct BSTHashMapBase {
    char m_pad_0x0[0xc];
    int uiSize;
    int uiFree;
};
int BSTHashMapBase_QSize_uint_bool(BSTHashMapBase* self) { return self->uiSize - self->uiFree; }
}   // namespace ns_BSTHashMapBase_QSize_uint_bool

// @f4 0x1413526a0  bscore/BSTScatterTable.h:1243
namespace ns_BSTScatterTableBase_QSizeImpl_WaitingOnProcessEventScripts {
struct BSTScatterTableBase
{
    unsigned int unk00;
    unsigned int uiSize;
    unsigned int uiFree;
};
unsigned int BSTScatterTableBase_QSizeImpl_WaitingOnProcessEventScripts(const BSTScatterTableBase* record)
{
    return record->uiSize - record->uiFree;
}
}   // namespace ns_BSTScatterTableBase_QSizeImpl_WaitingOnProcessEventScripts

// @f4 0x1413526b0  bscore/BSTScatterTable.h:1243
namespace ns_BSTScatterTableBase_QSizeImpl_WaitingOnQuestStageItemScripts {
struct Record
{
    unsigned int unk00;
    unsigned int uiSize;
    unsigned int uiFree;
};
unsigned int BSTScatterTableBase_QSizeImpl_WaitingOnQuestStageItemScripts(const Record* record)
{
    return record->uiSize - record->uiFree;
}
}   // namespace ns_BSTScatterTableBase_QSizeImpl_WaitingOnQuestStageItemScripts

// @f4 0x1413526c0  bscore/BSTScatterTable.h:1243
namespace ns_BSTScatterTableBase_QSizeImpl_WaitingOnQuestStageScripts {
struct BSTScatterTableBase
{
    unsigned int unk00;
    unsigned int uiSize;
    unsigned int uiFree;
};
unsigned int BSTScatterTableBase_QSizeImpl_WaitingOnQuestStageScripts(const BSTScatterTableBase* record)
{
    return record->uiSize - record->uiFree;
}
}   // namespace ns_BSTScatterTableBase_QSizeImpl_WaitingOnQuestStageScripts

// @f4 0x1413526d0  bscore/BSTScatterTable.h:1243
namespace ns_BSTScatterTableBase_QSizeImpl_WaitingOnQuestStartScripts {
struct BSTScatterTableBase
{
    unsigned int unk00;
    unsigned int uiSize;
    unsigned int uiFree;
};
unsigned int BSTScatterTableBase_QSizeImpl_WaitingOnQuestStartScripts(const BSTScatterTableBase* record)
{
    return record->uiSize - record->uiFree;
}
}   // namespace ns_BSTScatterTableBase_QSizeImpl_WaitingOnQuestStartScripts

// @f4 0x1413526e0  bscore/BSTScatterTable.h:1243
namespace ns_BSTScatterTableBase_QSizeImpl_uint_bool {
struct BSTScatterTableBase
{
    unsigned int unk00;
    unsigned int uiSize;
    unsigned int uiFree;
};
unsigned int BSTScatterTableBase_QSizeImpl_uint_bool(const BSTScatterTableBase* record)
{
    return record->uiSize - record->uiFree;
}
}   // namespace ns_BSTScatterTableBase_QSizeImpl_uint_bool

// @f4 0x1413526f0  game/script/eventhandlers/BGSGameScriptQuestCallbackMgr.cpp:275
unsigned char GameScript_WriteIntMapFunctor_QSuccess_WaitingOnProcessEventScripts(const unsigned char* value)
{
    return *value;
}

// @f4 0x141352700  game/script/eventhandlers/BGSGameScriptQuestCallbackMgr.cpp:275
unsigned char GameScript_WriteIntMapFunctor_QSuccess_WaitingOnQuestStageItemScripts(const unsigned char* value)
{
    return *value;
}

// @f4 0x141352710  game/script/eventhandlers/BGSGameScriptQuestCallbackMgr.cpp:275
unsigned char GameScript_WriteIntMapFunctor_QSuccess_WaitingOnQuestStageScripts(const unsigned char* value)
{
    return *value;
}

// @f4 0x141352720  game/script/eventhandlers/BGSGameScriptQuestCallbackMgr.cpp:275
unsigned char GameScript_WriteIntMapFunctor_QSuccess_WaitingOnQuestStartScripts(const unsigned char* value)
{
    return *value;
}

// @f4 0x141352730  game/script/eventhandlers/BGSGameScriptQuestCallbackMgr.cpp:91
unsigned char GameScript_SaveItemsDoneFunctor_QSuccess(const unsigned char* value)
{
    return *value;
}

// @f4 0x141352740  game/script/eventhandlers/BGSGameScriptQuestCallbackMgr.cpp:245
unsigned char GameScript_WriteScriptsWithStageFunctor_QSuccess(const unsigned char* value)
{
    return *value;
}

// @f4 0x141352750  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_WaitingOnProcessEventScripts {
extern char BSTScatterTableKernel_deadbeef_WaitingOnProcessEventScripts;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_WaitingOnProcessEventScripts() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_WaitingOnProcessEventScripts() const
{
    return &BSTScatterTableKernel_deadbeef_WaitingOnProcessEventScripts;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_WaitingOnProcessEventScripts

// @f4 0x141352760  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_WaitingOnQuestStageItemScripts {
extern char BSTScatterTableKernel_deadbeef_WaitingOnQuestStageItemScripts;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_WaitingOnQuestStageItemScripts() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_WaitingOnQuestStageItemScripts() const
{
    return &BSTScatterTableKernel_deadbeef_WaitingOnQuestStageItemScripts;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_WaitingOnQuestStageItemScripts

// @f4 0x141352770  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_WaitingOnQuestStageScripts {
extern char BSTScatterTableKernel_deadbeef_WaitingOnQuestStageScripts;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_WaitingOnQuestStageScripts() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_WaitingOnQuestStageScripts() const
{
    return &BSTScatterTableKernel_deadbeef_WaitingOnQuestStageScripts;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_WaitingOnQuestStageScripts

// @f4 0x141352780  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_WaitingOnQuestStartScripts {
extern char BSTScatterTableKernel_deadbeef_WaitingOnQuestStartScripts;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_WaitingOnQuestStartScripts() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_WaitingOnQuestStartScripts() const
{
    return &BSTScatterTableKernel_deadbeef_WaitingOnQuestStartScripts;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_WaitingOnQuestStartScripts

// @f4 0x141352790  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_QValue_WaitingOnProcessEventScripts {
struct UnkObject {
    uint64_t unk00;
    void* Value;
};

void* BSTScatterTableDefaultKVStorage_QValue_WaitingOnProcessEventScripts(UnkObject* self) {
    return &self->Value;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_WaitingOnProcessEventScripts

// @f4 0x1413527a0  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_QValue_WaitingOnQuestStageItemScripts {
struct UnkObject {
    uint64_t unk00;
    void* Value;
};

void* BSTScatterTableDefaultKVStorage_QValue_WaitingOnQuestStageItemScripts(UnkObject* self) {
    return &self->Value;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_WaitingOnQuestStageItemScripts

// @f4 0x1413527b0  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_QValue_WaitingOnQuestStageScripts {
struct UnkObject {
    uint64_t unk00;
    void* Value;
};

void* BSTScatterTableDefaultKVStorage_QValue_WaitingOnQuestStageScripts(UnkObject* self) {
    return &self->Value;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_WaitingOnQuestStageScripts

// @f4 0x1413527c0  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_QValue_WaitingOnQuestStartScripts {
struct UnkObject {
    uint64_t unk00;
    void* Value;
};

void* BSTScatterTableDefaultKVStorage_QValue_WaitingOnQuestStartScripts(UnkObject* self) {
    return &self->Value;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_WaitingOnQuestStartScripts

// @f4 0x1413527d0  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_WaitingOnProcessEventScripts {
struct UnkObject {
    uint64_t unk00;
    void* Value;
};

void* BSTScatterTableEntry_QValue_WaitingOnProcessEventScripts(UnkObject* self) {
    return &self->Value;
}
}   // namespace ns_BSTScatterTableEntry_QValue_WaitingOnProcessEventScripts

// @f4 0x1413527e0  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_WaitingOnQuestStageItemScripts {
struct UnkObject {
    uint64_t unk00;
    void* Value;
};

void* BSTScatterTableEntry_QValue_WaitingOnQuestStageItemScripts(UnkObject* self) {
    return &self->Value;
}
}   // namespace ns_BSTScatterTableEntry_QValue_WaitingOnQuestStageItemScripts

// @f4 0x1413527f0  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_WaitingOnQuestStageScripts {
struct UnkObject {
    uint64_t unk00;
    void* Value;
};

void* BSTScatterTableEntry_QValue_WaitingOnQuestStageScripts(UnkObject* self) {
    return &self->Value;
}
}   // namespace ns_BSTScatterTableEntry_QValue_WaitingOnQuestStageScripts

// @f4 0x141352800  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_WaitingOnQuestStartScripts {
struct UnkObject {
    uint64_t unk00;
    void* Value;
};

void* BSTScatterTableEntry_QValue_WaitingOnQuestStartScripts(UnkObject* self) {
    return &self->Value;
}
}   // namespace ns_BSTScatterTableEntry_QValue_WaitingOnQuestStartScripts

// @f4 0x141352810  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_WaitingOnProcessEventScripts {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, unsigned int seed);

struct BSTScatterTableEntry
{
    unsigned int Key;
    unsigned int pad04;
    void* Value;
    BSTScatterTableEntry* pNext;
};

struct Table_BSTScatterTableBase_Rehash_WaitingOnProcessEventScripts
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    BSTScatterTableEntry* entries;
};

void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_5(Table_BSTScatterTableBase_Rehash_WaitingOnProcessEventScripts* table, BSTScatterTableEntry* entries, unsigned int hash, BSTScatterTableEntry* source);

void BSTScatterTableBase_Rehash_WaitingOnProcessEventScripts(Table_BSTScatterTableBase_Rehash_WaitingOnProcessEventScripts* table)
{
    unsigned int uioldsize = table->capacity;
    BSTScatterTableEntry* poldTable = table->entries;
    unsigned int uinewsize = uioldsize ? uioldsize * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    BSTScatterTableEntry* entries = (BSTScatterTableEntry*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)uinewsize * sizeof(BSTScatterTableEntry), 0, false);
    table->capacity = uinewsize;
    table->freeCount = uinewsize;
    table->entries = entries;
    table->freeIndex = uinewsize;

    if (entries)
    {
        for (unsigned int n = uinewsize; n; --n)
        {
            entries->pNext = 0;
            ++entries;
        }
    }

    if (poldTable)
    {
        BSTScatterTableEntry* pentry = poldTable;
        while (uioldsize)
        {
            --uioldsize;
            if (pentry->pNext)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_2(&hash, pentry->Key, 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_5(table, table->entries, hash, pentry);
            }
            ++pentry;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, poldTable, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_WaitingOnProcessEventScripts

// @f4 0x141352920  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_WaitingOnQuestStageItemScripts {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_BSTScatterTableBase_Rehash_WaitingOnQuestStageItemScripts
{
    unsigned int Key;
    unsigned int pad04;
    void* Value;
    Entry_BSTScatterTableBase_Rehash_WaitingOnQuestStageItemScripts* pNext;
};

struct Table_BSTScatterTableBase_Rehash_WaitingOnQuestStageItemScripts
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_BSTScatterTableBase_Rehash_WaitingOnQuestStageItemScripts* entries;
};

void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_6(Table_BSTScatterTableBase_Rehash_WaitingOnQuestStageItemScripts* table, Entry_BSTScatterTableBase_Rehash_WaitingOnQuestStageItemScripts* entries, unsigned int hash, Entry_BSTScatterTableBase_Rehash_WaitingOnQuestStageItemScripts* source);

void BSTScatterTableBase_Rehash_WaitingOnQuestStageItemScripts(Table_BSTScatterTableBase_Rehash_WaitingOnQuestStageItemScripts* table)
{
    unsigned int uioldsize = table->capacity;
    Entry_BSTScatterTableBase_Rehash_WaitingOnQuestStageItemScripts* poldTable = table->entries;
    unsigned int uinewsize = uioldsize ? uioldsize * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Entry_BSTScatterTableBase_Rehash_WaitingOnQuestStageItemScripts* entries = (Entry_BSTScatterTableBase_Rehash_WaitingOnQuestStageItemScripts*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)uinewsize * sizeof(Entry_BSTScatterTableBase_Rehash_WaitingOnQuestStageItemScripts), 0, false);
    table->capacity = uinewsize;
    table->freeCount = uinewsize;
    table->entries = entries;
    table->freeIndex = uinewsize;

    if (entries)
    {
        for (unsigned int n = uinewsize; n; --n)
        {
            entries->pNext = 0;
            ++entries;
        }
    }

    if (poldTable)
    {
        Entry_BSTScatterTableBase_Rehash_WaitingOnQuestStageItemScripts* pentry = poldTable;
        while (uioldsize)
        {
            --uioldsize;
            if (pentry->pNext)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_2(&hash, pentry->Key, 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_6(table, table->entries, hash, pentry);
            }
            ++pentry;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, poldTable, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_WaitingOnQuestStageItemScripts

// @f4 0x141352a30  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_WaitingOnQuestStageScripts {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

inline MemoryManager* GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return &MemoryManager_Instance_cbuffer;
}


struct ScatterTable;
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_7(ScatterTable* table, ScatterEntry* buckets, uint32_t hash, const ScatterEntry* entry);

struct ScatterTable
{
    uint32_t allocationFlags;
    uint32_t capacity;
    uint32_t freeEntries;
    uint32_t nextFree;
    ScatterEntry* chainEnd;
    void* allocator;
    ScatterEntry* buckets;

    __forceinline void Allocate(uint32_t newCapacity)
    {
        ScatterEntry* newBuckets = static_cast<ScatterEntry*>(
            MemoryManager_Allocate(GetMemoryManager(), static_cast<size_t>(newCapacity) * sizeof(ScatterEntry), 0, false));
        capacity = newCapacity;
        freeEntries = newCapacity;
        buckets = newBuckets;
        nextFree = newCapacity;
        if (newBuckets)
        {
            for (; newCapacity; --newCapacity, ++newBuckets)
                newBuckets->next = 0;
        }
    }

    void BSTScatterTableBase_Rehash_WaitingOnQuestStageScripts();
};

void ScatterTable::BSTScatterTableBase_Rehash_WaitingOnQuestStageScripts()
{
    uint32_t uioldsize = capacity;
    ScatterEntry* poldTable = buckets;
    Allocate(uioldsize ? uioldsize * 2 : 8);

    if (poldTable)
    {
        ScatterEntry* pentry = poldTable;
        while (uioldsize)
        {
            --uioldsize;
            if (pentry->next)
            {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, pentry->key, 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_7(this, buckets, hash, pentry);
            }
            ++pentry;
        }
        MemoryManager_Deallocate(GetMemoryManager(), poldTable, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_WaitingOnQuestStageScripts

// @f4 0x141352b40  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_WaitingOnQuestStartScripts {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, unsigned int seed);

struct BSTScatterTableEntry
{
    unsigned int Key;
    unsigned int pad04;
    void* Value;
    BSTScatterTableEntry* pNext;
};

struct Table_BSTScatterTableBase_Rehash_WaitingOnQuestStartScripts
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    BSTScatterTableEntry* entries;
};

void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_8(Table_BSTScatterTableBase_Rehash_WaitingOnQuestStartScripts* table, BSTScatterTableEntry* entries, unsigned int hash, BSTScatterTableEntry* source);

void BSTScatterTableBase_Rehash_WaitingOnQuestStartScripts(Table_BSTScatterTableBase_Rehash_WaitingOnQuestStartScripts* table)
{
    unsigned int uioldsize = table->capacity;
    BSTScatterTableEntry* poldTable = table->entries;
    unsigned int uinewsize = uioldsize ? uioldsize * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    BSTScatterTableEntry* entries = (BSTScatterTableEntry*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)uinewsize * sizeof(BSTScatterTableEntry), 0, false);
    table->capacity = uinewsize;
    table->freeCount = uinewsize;
    table->entries = entries;
    table->freeIndex = uinewsize;

    if (entries)
    {
        for (unsigned int n = uinewsize; n; --n)
        {
            entries->pNext = 0;
            ++entries;
        }
    }

    if (poldTable)
    {
        BSTScatterTableEntry* pentry = poldTable;
        while (uioldsize)
        {
            --uioldsize;
            if (pentry->pNext)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_2(&hash, pentry->Key, 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_8(table, table->entries, hash, pentry);
            }
            ++pentry;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, poldTable, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_WaitingOnQuestStartScripts

// @f4 0x141352c50  bssystem/BSTSmartPointer.h:428
namespace ns_BSTSmartPointerIntrusiveRefCount_Release_WaitingOnProcessEventScripts {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

void BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_dtor(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTSmartPointerIntrusiveRefCount_Release_WaitingOnProcessEventScripts(char* apPtr)
{
    if (apPtr != 0) {
        long interlockedDecrement = _InterlockedDecrement(reinterpret_cast<long*>(apPtr));
        if (interlockedDecrement == 0) {
            BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_dtor((apPtr + 0x8));
            int value3 = MemoryManager_Instance_uiinitFence;
            if (value3 != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(apPtr, false);
        }
    }
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_Release_WaitingOnProcessEventScripts

// @f4 0x141352ca0  bssystem/BSTSmartPointer.h:428
namespace ns_BSTSmartPointerIntrusiveRefCount_Release_WaitingOnQuestStageItemScripts {
struct WaitingOnQuestStageItemScripts {
    volatile long uiRefCount;
    uint8_t reserved0[4];
    uint8_t first[0x20];
    uint8_t second[1];
};

void BSTScatterTableBase_dtor_uint_bool(void* member);
void BSTArray_GameScript_SuspendedScript_BSTArrayHeapAllocator_dtor(void* member);
void MemoryManager_UpdateInitState(void* pool, void* flag);
void MemoryManager_Deallocate(void* pool, void* block, int alignment);

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

// Drops a reference; at zero destroys the two members and frees the object through the pool.
void BSTSmartPointerIntrusiveRefCount_Release_WaitingOnQuestStageItemScripts(WaitingOnQuestStageItemScripts* apPtr)
{
    if (apPtr && _InterlockedDecrement(&apPtr->uiRefCount) == 0) {
        BSTScatterTableBase_dtor_uint_bool(apPtr->second);
        BSTArray_GameScript_SuspendedScript_BSTArrayHeapAllocator_dtor(apPtr->first);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apPtr, 0);
    }
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_Release_WaitingOnQuestStageItemScripts

// @f4 0x141352d00  bssystem/BSTSmartPointer.h:428
namespace ns_BSTSmartPointerIntrusiveRefCount_Release_WaitingOnQuestStageScripts {
// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Clear the contents, calling `destroy` for each item.
void BSTScatterTableBase_KillTable_WaitingOnQuestStageItemScripts(void* contents, void (*destroy)(void* item), bool release);
// The per-item destroy callback.
void BSTScatterTableKernel_NoOpFunctor_WaitingOnQuestStageItemScripts_address(void* item);

// A BSIntrusiveRefCounted container.
struct WaitingOnQuestStageScripts {
    long uiRefCount;      // 00
    char pad04[0xc];
    char contents[8];   // 10
};

// Drop a reference to `shared`; the last one clears and frees it.
void BSTSmartPointerIntrusiveRefCount_Release_WaitingOnQuestStageScripts(WaitingOnQuestStageScripts* apPtr)
{
    if (apPtr != NULL && _InterlockedDecrement(&apPtr->uiRefCount) == 0)
    {
        BSTScatterTableBase_KillTable_WaitingOnQuestStageItemScripts(apPtr->contents, BSTScatterTableKernel_NoOpFunctor_WaitingOnQuestStageItemScripts_address, true);
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apPtr, false);
    }
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_Release_WaitingOnQuestStageScripts

// @f4 0x141352d60  bssystem/BSTSmartPointer.h:428
namespace ns_BSTSmartPointerIntrusiveRefCount_Release_WaitingOnQuestStartScripts {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

void BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_dtor(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTSmartPointerIntrusiveRefCount_Release_WaitingOnQuestStartScripts(char* apPtr)
{
    if (apPtr != 0) {
        long interlockedDecrement = _InterlockedDecrement(reinterpret_cast<long*>(apPtr));
        if (interlockedDecrement == 0) {
            BSTArray_GameScript_ScriptWithStage_BSTArrayHeapAllocator_dtor((apPtr + 0x8));
            int value3 = MemoryManager_Instance_uiinitFence;
            if (value3 != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(apPtr, false);
        }
    }
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_Release_WaitingOnQuestStartScripts

// @f4 0x141352db0  bscore/BSTArray.inl:1040
namespace ns_BSTArray_GameScript_SuspendedScript_BSTArrayHeapAllocator_Remove {
struct IVirtualMachine {
    virtual void Destroy(uint32_t flags);
    long uiRefCount;
};

struct GameScript_SuspendedScript {
    uint64_t unk00;
    IVirtualMachine* pVM;
};

struct BSTArray_GameScript_SuspendedScript {
    GameScript_SuspendedScript* pBuffer;
    uint32_t iAllocSize;
    uint32_t unk0C;
    BSTArrayBase base;
};

// src: PC_PDB_2019 0x141352db0
void BSTArray_GameScript_SuspendedScript_BSTArrayHeapAllocator_Remove(BSTArray_GameScript_SuspendedScript* arr, uint32_t aiIndex, uint32_t aiHowMany) {
    uint32_t size = arr->base.size;
    if (aiHowMany == size) {
        GameScript_SuspendedScript* it = arr->pBuffer;
        if (it) {
            if (size) {
                IVirtualMachine** pIt = &it->pVM;
                size_t i = size;
                do {
                    IVirtualMachine* p = *pIt;
                    if (p && _InterlockedDecrement(&p->uiRefCount) == 0) {
                        p->Destroy(1);
                    }
                    pIt += 2;
                    --i;
                } while (i);
            }
            arr->base.size = 0;
        }
        return;
    }
    GameScript_SuspendedScript* it = arr->pBuffer + aiIndex;
    if (aiHowMany) {
        size_t i = aiHowMany;
        do {
            IVirtualMachine* p = it->pVM;
            if (p && _InterlockedDecrement(&p->uiRefCount) == 0) {
                p->Destroy(1);
            }
            ++it;
            --i;
        } while (i);
    }
    uint32_t moveCount = arr->base.size - aiIndex - aiHowMany;
    arr->base.MoveItems(arr->pBuffer, aiIndex, aiIndex + aiHowMany, moveCount, sizeof(GameScript_SuspendedScript));
    arr->base.size -= aiHowMany;
}
}   // namespace ns_BSTArray_GameScript_SuspendedScript_BSTArrayHeapAllocator_Remove

// @f4 0x141352ea0  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_WaitingOnProcessEventScripts {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner
{
    uint64_t unk00;
    UnkMap map;  // 08
};

void BSCRC32_GenerateCRC_2(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_WaitingOnProcessEventScripts(UnkMap* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTHashMapBase_Remove_WaitingOnProcessEventScripts(UnkOwner* a_this, const uint32_t* aKey)
{
    UnkMap* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_WaitingOnProcessEventScripts(map, map->entries, hash, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_WaitingOnProcessEventScripts

// @f4 0x141352ef0  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_WaitingOnQuestStageItemScripts {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner
{
    uint64_t unk00;
    UnkMap map;  // 08
};

void BSCRC32_GenerateCRC_2(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_WaitingOnQuestStageItemScripts(UnkMap* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTHashMapBase_Remove_WaitingOnQuestStageItemScripts(UnkOwner* a_this, const uint32_t* aKey)
{
    UnkMap* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_WaitingOnQuestStageItemScripts(map, map->entries, hash, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_WaitingOnQuestStageItemScripts

// @f4 0x141352f40  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_WaitingOnQuestStageScripts {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner
{
    uint64_t unk00;
    UnkMap map;  // 08
};

void BSCRC32_GenerateCRC_2(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_WaitingOnQuestStageScripts(UnkMap* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTHashMapBase_Remove_WaitingOnQuestStageScripts(UnkOwner* a_this, const uint32_t* aKey)
{
    UnkMap* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_WaitingOnQuestStageScripts(map, map->entries, hash, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_WaitingOnQuestStageScripts

// @f4 0x141352f90  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_WaitingOnQuestStartScripts {
// BSCRC32::GenerateCRC  // src: PDB 1.10.155
void __cdecl BSCRC32_GenerateCRC_2(uint32_t* crcOut, uint32_t key, uint32_t init);


// BSTScatterTableKernel<...>::ConditionalRemoveAt  // src: PDB 1.10.155
bool __cdecl BSTScatterTableKernel_ConditionalRemoveAt_WaitingOnQuestStartScripts(void* table, void* pTable, uint32_t crc,
                           const uint32_t* key, AlwaysMatchFunctor* functor);

// BSTDefaultScatterTable<...>  // src: PDB 1.10.155
struct BSTDefaultScatterTable {
    char pad0[0x20];
    void* pTable;
};

// BSTHashMapBase<...>  // src: PDB 1.10.155
struct HashMapBase {
    void* base;
    BSTDefaultScatterTable table;
};

// BSTHashMapBase<...>::Remove  // src: PDB 1.10.155
bool BSTHashMapBase_Remove_WaitingOnQuestStartScripts(HashMapBase* self, uint32_t* aKey)
{
    BSTDefaultScatterTable* scatterTable = &self->table;
    uint32_t aiCRC;
    BSCRC32_GenerateCRC_2(&aiCRC, *aKey, 0);
    AlwaysMatchFunctor functor;
    return BSTScatterTableKernel_ConditionalRemoveAt_WaitingOnQuestStartScripts(scatterTable, scatterTable->pTable, aiCRC, aKey, &functor);
}
}   // namespace ns_BSTHashMapBase_Remove_WaitingOnQuestStartScripts

// @f4 0x141352fe0  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_WaitingOnProcessEventScripts {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_WaitingOnProcessEventScripts(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_WaitingOnProcessEventScripts(void* self, void* apTable, void* auiHashValue, void* aKey)
{
    uintptr_t functor[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_WaitingOnProcessEventScripts(self, apTable, auiHashValue, aKey, functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_WaitingOnProcessEventScripts

// @f4 0x141353000  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_WaitingOnQuestStageItemScripts {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_WaitingOnQuestStageItemScripts(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_WaitingOnQuestStageItemScripts(void* self, void* apTable, void* auiHashValue, void* aKey)
{
    uintptr_t functor[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_WaitingOnQuestStageItemScripts(self, apTable, auiHashValue, aKey, functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_WaitingOnQuestStageItemScripts

// @f4 0x141353020  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_WaitingOnQuestStageScripts {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_WaitingOnQuestStageScripts(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_WaitingOnQuestStageScripts(void* self, void* apTable, void* auiHashValue, void* aKey)
{
    uintptr_t functor[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_WaitingOnQuestStageScripts(self, apTable, auiHashValue, aKey, functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_WaitingOnQuestStageScripts

// @f4 0x141353040  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_WaitingOnQuestStartScripts {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_WaitingOnQuestStartScripts(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_WaitingOnQuestStartScripts(void* self, void* apTable, void* auiHashValue, void* aKey)
{
    uintptr_t functor[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_WaitingOnQuestStartScripts(self, apTable, auiHashValue, aKey, functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_WaitingOnQuestStartScripts

// @f4 0x141353060  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_WaitingOnProcessEventScripts {
struct BSTScatterTableBase
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t pTerminator;
    uint64_t unk18;
    void* pTable;
};

void BSCRC32_GenerateCRC_2(uint32_t* out, uint32_t key, uint32_t seed);
void* BSTScatterTableKernel_ConditionalRemoveAt_WaitingOnProcessEventScripts(BSTScatterTableBase* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* BSTScatterTableBase_RemoveImpl_WaitingOnProcessEventScripts(BSTScatterTableBase* map, const uint32_t* aKey)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    bool found;
    return BSTScatterTableKernel_ConditionalRemoveAt_WaitingOnProcessEventScripts(map, map->pTable, hash, aKey, &found);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_WaitingOnProcessEventScripts

// @f4 0x1413530b0  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_WaitingOnQuestStageItemScripts {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t pTerminator;
    uint64_t unk18;
    void* pTable;
};

void BSCRC32_GenerateCRC_2(uint32_t* out, uint32_t key, uint32_t seed);
void* BSTScatterTableKernel_ConditionalRemoveAt_WaitingOnQuestStageItemScripts(UnkMap* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* BSTScatterTableBase_RemoveImpl_WaitingOnQuestStageItemScripts(UnkMap* map, const uint32_t* aKey)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    bool found;
    return BSTScatterTableKernel_ConditionalRemoveAt_WaitingOnQuestStageItemScripts(map, map->pTable, hash, aKey, &found);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_WaitingOnQuestStageItemScripts

// @f4 0x141353100  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_WaitingOnQuestStageScripts {
struct BSTScatterTableBase
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t pTerminator;
    uint64_t unk18;
    void* pTable;
};

void BSCRC32_GenerateCRC_2(uint32_t* out, uint32_t key, uint32_t seed);
void* BSTScatterTableKernel_ConditionalRemoveAt_WaitingOnQuestStageScripts(BSTScatterTableBase* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* BSTScatterTableBase_RemoveImpl_WaitingOnQuestStageScripts(BSTScatterTableBase* map, const uint32_t* aKey)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    bool found;
    return BSTScatterTableKernel_ConditionalRemoveAt_WaitingOnQuestStageScripts(map, map->pTable, hash, aKey, &found);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_WaitingOnQuestStageScripts

// @f4 0x141353150  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_WaitingOnQuestStartScripts {
struct BSTScatterTableBase
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t pTerminator;
    uint64_t unk18;
    void* pTable;
};

void BSCRC32_GenerateCRC_2(uint32_t* out, uint32_t key, uint32_t seed);
void* BSTScatterTableKernel_ConditionalRemoveAt_WaitingOnQuestStartScripts(BSTScatterTableBase* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* BSTScatterTableBase_RemoveImpl_WaitingOnQuestStartScripts(BSTScatterTableBase* map, const uint32_t* aKey)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    bool found;
    return BSTScatterTableKernel_ConditionalRemoveAt_WaitingOnQuestStartScripts(map, map->pTable, hash, aKey, &found);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_WaitingOnQuestStartScripts

// @f4 0x1413531e0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_5 {

struct BSTScatterTableKernel
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    ScatterEntry* pTerminator;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_WaitingOnProcessEventScripts(BSTScatterTableKernel* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_5(BSTScatterTableKernel* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* phead = &entries[size_t(auiHashValue) & (table->uiSize - 1)];
        if (!phead->next) {
            memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
            phead->next = table->pTerminator;
            --table->uiFree;
            inserted = true;
        } else {
            ScatterEntry* pentry = BSTScatterTableKernel_GetNewEntry_WaitingOnProcessEventScripts(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, phead->key, 0);
            ScatterEntry* pcoll = &entries[size_t(residentHash) & (table->uiSize - 1)];
            if (phead == pcoll) {
                memcpy_s(pentry, sizeof(*pentry), apEntry, sizeof(*apEntry));
                pentry->next = phead->next;
                phead->next = pentry;
            } else {
                while (pcoll->next != phead) {
                    pcoll = pcoll->next;
                }
                memcpy_s(pentry, sizeof(*pentry), phead, sizeof(*phead));
                pcoll->next = pentry;
                memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
                phead->next = table->pTerminator;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_5

// @f4 0x141353330  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_6 {

struct ScatterTable
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    ScatterEntry* pTerminator;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_WaitingOnQuestStageItemScripts(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_6(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* phead = &entries[size_t(auiHashValue) & (table->uiSize - 1)];
        if (!phead->next) {
            memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
            phead->next = table->pTerminator;
            --table->uiFree;
            inserted = true;
        } else {
            ScatterEntry* pentry = BSTScatterTableKernel_GetNewEntry_WaitingOnQuestStageItemScripts(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, phead->key, 0);
            ScatterEntry* pcoll = &entries[size_t(residentHash) & (table->uiSize - 1)];
            if (phead == pcoll) {
                memcpy_s(pentry, sizeof(*pentry), apEntry, sizeof(*apEntry));
                pentry->next = phead->next;
                phead->next = pentry;
            } else {
                while (pcoll->next != phead) {
                    pcoll = pcoll->next;
                }
                memcpy_s(pentry, sizeof(*pentry), phead, sizeof(*phead));
                pcoll->next = pentry;
                memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
                phead->next = table->pTerminator;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_6

// @f4 0x141353480  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_7 {

struct BSTScatterTableKernel
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    ScatterEntry* pTerminator;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_WaitingOnQuestStageScripts(BSTScatterTableKernel* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_7(BSTScatterTableKernel* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* phead = &entries[size_t(auiHashValue) & (table->uiSize - 1)];
        if (!phead->next) {
            memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
            phead->next = table->pTerminator;
            --table->uiFree;
            inserted = true;
        } else {
            ScatterEntry* pentry = BSTScatterTableKernel_GetNewEntry_WaitingOnQuestStageScripts(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, phead->key, 0);
            ScatterEntry* pcoll = &entries[size_t(residentHash) & (table->uiSize - 1)];
            if (phead == pcoll) {
                memcpy_s(pentry, sizeof(*pentry), apEntry, sizeof(*apEntry));
                pentry->next = phead->next;
                phead->next = pentry;
            } else {
                while (pcoll->next != phead) {
                    pcoll = pcoll->next;
                }
                memcpy_s(pentry, sizeof(*pentry), phead, sizeof(*phead));
                pcoll->next = pentry;
                memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
                phead->next = table->pTerminator;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_7

// @f4 0x1413535d0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_8 {

struct BSTScatterTableKernel
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    ScatterEntry* pTerminator;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_WaitingOnQuestStartScripts(BSTScatterTableKernel* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_8(BSTScatterTableKernel* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* phead = &entries[size_t(auiHashValue) & (table->uiSize - 1)];
        if (!phead->next) {
            memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
            phead->next = table->pTerminator;
            --table->uiFree;
            inserted = true;
        } else {
            ScatterEntry* pentry = BSTScatterTableKernel_GetNewEntry_WaitingOnQuestStartScripts(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, phead->key, 0);
            ScatterEntry* pcoll = &entries[size_t(residentHash) & (table->uiSize - 1)];
            if (phead == pcoll) {
                memcpy_s(pentry, sizeof(*pentry), apEntry, sizeof(*apEntry));
                pentry->next = phead->next;
                phead->next = pentry;
            } else {
                while (pcoll->next != phead) {
                    pcoll = pcoll->next;
                }
                memcpy_s(pentry, sizeof(*pentry), phead, sizeof(*phead));
                pcoll->next = pentry;
                memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
                phead->next = table->pTerminator;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_8

// @f4 0x141353720  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BGSGameScriptQuestCallbackMgr_5 {
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_WaitingOnProcessEventScripts(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BGSGameScriptQuestCallbackMgr_5(HashMap* map, const uint32_t* aKey, void* aValue)
{
    uint32_t hash = CalcHash(*aKey);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr(map, map->entries, hash, aKey, aValue, &existed))
    {
        BSTScatterTableBase_Rehash_WaitingOnProcessEventScripts(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BGSGameScriptQuestCallbackMgr_5

// @f4 0x1413537b0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BGSGameScriptQuestCallbackMgr_6 {
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_2(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_WaitingOnQuestStageItemScripts(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BGSGameScriptQuestCallbackMgr_6(HashMap* map, const uint32_t* aKey, void* aValue)
{
    uint32_t hash = CalcHash(*aKey);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_2(map, map->entries, hash, aKey, aValue, &existed))
    {
        BSTScatterTableBase_Rehash_WaitingOnQuestStageItemScripts(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BGSGameScriptQuestCallbackMgr_6

// @f4 0x141353840  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BGSGameScriptQuestCallbackMgr_7 {
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_3(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_WaitingOnQuestStageScripts(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BGSGameScriptQuestCallbackMgr_7(HashMap* map, const uint32_t* aKey, void* aValue)
{
    uint32_t hash = CalcHash(*aKey);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_3(map, map->entries, hash, aKey, aValue, &existed))
    {
        BSTScatterTableBase_Rehash_WaitingOnQuestStageScripts(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BGSGameScriptQuestCallbackMgr_7

// @f4 0x1413538d0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BGSGameScriptQuestCallbackMgr_8 {
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_4(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_WaitingOnQuestStartScripts(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BGSGameScriptQuestCallbackMgr_8(HashMap* map, const uint32_t* aKey, void* aValue)
{
    uint32_t hash = CalcHash(*aKey);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_GameScript_BGSGameScriptQuestCallbackMgr_4(map, map->entries, hash, aKey, aValue, &existed))
    {
        BSTScatterTableBase_Rehash_WaitingOnQuestStartScripts(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_BSTSmartPointer_BGSGameScriptQuestCallbackMgr_8

// @f4 0x142ad41c0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSGameScriptQuestCallbackMgr[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSGameScriptQuestCallbackMgr()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSGameScriptQuestCallbackMgr, 0);
}

// @f4 0x142ad41d0  game/script/eventhandlers/BGSGameScriptQuestCallbackMgr.cpp:24
namespace ns_init_GameScript_OnAliasShutdownEventC {
class BSFixedString;
extern BSFixedString OnAliasShutdownEventC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_GameScript_OnAliasShutdownEventC();
int atexit_atonexit(void (*cleanup)());

void init_GameScript_OnAliasShutdownEventC()
{
    BSFixedString_ctor_char(&OnAliasShutdownEventC, "OnAliasShutdown");
    atexit_atonexit(atexit_GameScript_OnAliasShutdownEventC);
}
}   // namespace ns_init_GameScript_OnAliasShutdownEventC

// @f4 0x142ad4200  game/script/eventhandlers/BGSGameScriptQuestCallbackMgr.cpp:25
namespace ns_init_GameScript_OnQuestShutdownEventC {
class BSFixedString;
extern BSFixedString OnQuestShutdownEventC;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_GameScript_OnQuestShutdownEventC();
int atexit_atonexit(void (*cleanup)());

void init_GameScript_OnQuestShutdownEventC()
{
    BSFixedString_ctor_char(&OnQuestShutdownEventC, "OnQuestShutdown");
    atexit_atonexit(atexit_GameScript_OnQuestShutdownEventC);
}
}   // namespace ns_init_GameScript_OnQuestShutdownEventC

// @f4 0x142ad4230  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSGameScriptQuestCallbackMgr {
extern float fHk2BSScaleSC_BGSGameScriptQuestCallbackMgr;
extern float fBS2HkScaleSC_BGSGameScriptQuestCallbackMgr;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BGSGameScriptQuestCallbackMgr()
{
    fBS2HkScaleSC_BGSGameScriptQuestCallbackMgr = 1.0f / fHk2BSScaleSC_BGSGameScriptQuestCallbackMgr;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSGameScriptQuestCallbackMgr

// @f4 0x142ad4250  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSGameScriptQuestCallbackMgr {
class BSFixedString;
extern BSFixedString sBaseObjectNameC_BGSGameScriptQuestCallbackMgr;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptQuestCallbackMgr();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSGameScriptQuestCallbackMgr()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSGameScriptQuestCallbackMgr, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptQuestCallbackMgr);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSGameScriptQuestCallbackMgr

// @f4 0x142ad4280  bsscript/bsscriptconstants.h:42
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptQuestCallbackMgr {
extern unsigned char sEmptyStateNameC_BGSGameScriptQuestCallbackMgr[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptQuestCallbackMgr();

void init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptQuestCallbackMgr()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSGameScriptQuestCallbackMgr, "");
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptQuestCallbackMgr);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptQuestCallbackMgr

// @f4 0x142ad42b0  bsscript/bsscriptconstants.h:45
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSGameScriptQuestCallbackMgr {
class BSFixedString;
extern BSFixedString sSelfVarNameC_BGSGameScriptQuestCallbackMgr;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptQuestCallbackMgr();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSGameScriptQuestCallbackMgr()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSGameScriptQuestCallbackMgr, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptQuestCallbackMgr);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSGameScriptQuestCallbackMgr

// @f4 0x142ad42e0  bsscript/bsscriptconstants.h:44
namespace ns_init_BSScript_Constants_sStateVarNameC_BGSGameScriptQuestCallbackMgr {
class BSFixedString;
extern BSFixedString sStateVarNameC_BGSGameScriptQuestCallbackMgr;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptQuestCallbackMgr();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSGameScriptQuestCallbackMgr()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSGameScriptQuestCallbackMgr, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptQuestCallbackMgr);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BGSGameScriptQuestCallbackMgr

// @f4 0x142ad4310  bsscript/bsscriptconstants.h:43
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptQuestCallbackMgr {
extern unsigned char sUngroupedPropertyGroupNameC_BGSGameScriptQuestCallbackMgr[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptQuestCallbackMgr();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptQuestCallbackMgr()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSGameScriptQuestCallbackMgr, "");
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptQuestCallbackMgr);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptQuestCallbackMgr

// @f4 0x142ad4340  game/script/BGSGameScriptUtils.h:49
namespace ns_init_ScriptShared_sUserFlagConditional_BGSGameScriptQuestCallbackMgr {
class BSFixedString;
extern BSFixedString sUserFlagConditional_BGSGameScriptQuestCallbackMgr;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_ScriptShared_sUserFlagConditional_BGSGameScriptQuestCallbackMgr();
int atexit_atonexit(void (*cleanup)());

void init_ScriptShared_sUserFlagConditional_BGSGameScriptQuestCallbackMgr()
{
    BSFixedString_ctor_char(&sUserFlagConditional_BGSGameScriptQuestCallbackMgr, "conditional");
    atexit_atonexit(atexit_ScriptShared_sUserFlagConditional_BGSGameScriptQuestCallbackMgr);
}
}   // namespace ns_init_ScriptShared_sUserFlagConditional_BGSGameScriptQuestCallbackMgr

// @f4 0x142ad4370  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSGameScriptQuestCallbackMgr {
extern float fBS2HkScaleSC_BGSGameScriptQuestCallbackMgr;
extern float vBS2HkScaleSC_BGSGameScriptQuestCallbackMgr;
extern float vBS2HkScaleSC_m128_f32_1_BGSGameScriptQuestCallbackMgr;
extern float vBS2HkScaleSC_m128_f32_2_BGSGameScriptQuestCallbackMgr;

// Static initializer: sets all three components of the vector to the same scale.
void init_bhkConvert_vBS2HkScaleSC_BGSGameScriptQuestCallbackMgr()
{
    vBS2HkScaleSC_BGSGameScriptQuestCallbackMgr = fBS2HkScaleSC_BGSGameScriptQuestCallbackMgr;
    vBS2HkScaleSC_m128_f32_1_BGSGameScriptQuestCallbackMgr = fBS2HkScaleSC_BGSGameScriptQuestCallbackMgr;
    vBS2HkScaleSC_m128_f32_2_BGSGameScriptQuestCallbackMgr = fBS2HkScaleSC_BGSGameScriptQuestCallbackMgr;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSGameScriptQuestCallbackMgr

// @f4 0x142ad43a0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSGameScriptQuestCallbackMgr {
extern float fHk2BSScaleSC_BGSGameScriptQuestCallbackMgr;
extern float vHk2BSScaleSC_BGSGameScriptQuestCallbackMgr;
extern float vHk2BSScaleSC_m128_f32_1_BGSGameScriptQuestCallbackMgr;
extern float vHk2BSScaleSC_m128_f32_2_BGSGameScriptQuestCallbackMgr;

void init_bhkConvert_vHk2BSScaleSC_BGSGameScriptQuestCallbackMgr()
{
	vHk2BSScaleSC_BGSGameScriptQuestCallbackMgr = fHk2BSScaleSC_BGSGameScriptQuestCallbackMgr;
	vHk2BSScaleSC_m128_f32_1_BGSGameScriptQuestCallbackMgr = fHk2BSScaleSC_BGSGameScriptQuestCallbackMgr;
	vHk2BSScaleSC_m128_f32_2_BGSGameScriptQuestCallbackMgr = fHk2BSScaleSC_BGSGameScriptQuestCallbackMgr;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSGameScriptQuestCallbackMgr

// @f4 0x142bf7900
// Does nothing (an empty override or callback).
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSGameScriptQuestCallbackMgr()
{
}

// @f4 0x142bf7910
// Does nothing (an empty override or callback).
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSGameScriptQuestCallbackMgr()
{
}

// @f4 0x142bf7920
namespace ns_atexit_GameScript_OnAliasShutdownEventC {
class BSFixedString;
extern BSFixedString OnAliasShutdownEventC;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING atexit_GameScript_OnAliasShutdownEventC destroys the static string. The paired initializer constructs the "OnAliasShutdown" fixed string.
void DestroyOnAliasShutdownString()
{
    BSFixedString_dtor(&OnAliasShutdownEventC);
}
}   // namespace ns_atexit_GameScript_OnAliasShutdownEventC

// @f4 0x142bf7930
namespace ns_atexit_GameScript_OnQuestShutdownEventC {
class BSFixedString;
extern BSFixedString OnQuestShutdownEventC;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING atexit_GameScript_OnQuestShutdownEventC destroys the static string. The paired initializer constructs the "OnQuestShutdown" fixed string.
void DestroyOnQuestShutdownString()
{
    BSFixedString_dtor(&OnQuestShutdownEventC);
}
}   // namespace ns_atexit_GameScript_OnQuestShutdownEventC

// @f4 0x142bf7940
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptQuestCallbackMgr {
class BSFixedString;
extern BSFixedString sBaseObjectNameC_BGSGameScriptQuestCallbackMgr;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "ScriptObject" is the initial value of the static released by atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptQuestCallbackMgr.
void atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptQuestCallbackMgr()
{
    BSFixedString_dtor(&sBaseObjectNameC_BGSGameScriptQuestCallbackMgr);
}
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptQuestCallbackMgr

// @f4 0x142bf7950
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptQuestCallbackMgr {
void BSFixedString_dtor(void* object);
extern char sEmptyStateNameC_BGSGameScriptQuestCallbackMgr;

void atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptQuestCallbackMgr()
{
    BSFixedString_dtor(&sEmptyStateNameC_BGSGameScriptQuestCallbackMgr);
}
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptQuestCallbackMgr

// @f4 0x142bf7960
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptQuestCallbackMgr {
class BSFixedString;
extern BSFixedString sSelfVarNameC_BGSGameScriptQuestCallbackMgr;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "self" is the initial value of the static released by atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptQuestCallbackMgr.
void atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptQuestCallbackMgr()
{
    BSFixedString_dtor(&sSelfVarNameC_BGSGameScriptQuestCallbackMgr);
}
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptQuestCallbackMgr

// @f4 0x142bf7970
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptQuestCallbackMgr {
class BSFixedString;
extern BSFixedString sStateVarNameC_BGSGameScriptQuestCallbackMgr;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "::State" is the initial value of the static released by atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptQuestCallbackMgr.
void atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptQuestCallbackMgr()
{
    BSFixedString_dtor(&sStateVarNameC_BGSGameScriptQuestCallbackMgr);
}
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptQuestCallbackMgr

// @f4 0x142bf7980
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptQuestCallbackMgr {
void BSFixedString_dtor(void* object);
extern char sUngroupedPropertyGroupNameC_BGSGameScriptQuestCallbackMgr;

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptQuestCallbackMgr()
{
    BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSGameScriptQuestCallbackMgr);
}
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptQuestCallbackMgr

// @f4 0x142bf7990
namespace ns_atexit_ScriptShared_sUserFlagConditional_BGSGameScriptQuestCallbackMgr {
class BSFixedString;
extern BSFixedString sUserFlagConditional_BGSGameScriptQuestCallbackMgr;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "conditional" is the initial value of the static released by atexit_ScriptShared_sUserFlagConditional_BGSGameScriptQuestCallbackMgr.
void atexit_ScriptShared_sUserFlagConditional_BGSGameScriptQuestCallbackMgr()
{
    BSFixedString_dtor(&sUserFlagConditional_BGSGameScriptQuestCallbackMgr);
}
}   // namespace ns_atexit_ScriptShared_sUserFlagConditional_BGSGameScriptQuestCallbackMgr
