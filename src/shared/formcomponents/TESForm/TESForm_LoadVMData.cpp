#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <new>

class ScrapHeap
{
public:
    void* Allocate(uint64_t auiSize, uint64_t auiAlignment);
    void Deallocate(void* apMemory);
};

extern __declspec(thread) uint32_t etMemContextS;

class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    uint32_t uiPrevious;
};


namespace BSCoreMessage
{
    void Command(const char* apText, uint64_t, uint64_t, uint64_t);
}

class TESFile;
class TESForm;

struct FORM
{
    uint32_t form;
    uint32_t length;
    uint32_t flags;
    uint32_t iFormID;
    uint16_t sTimeStamp;
    uint16_t sVCID;
    uint16_t sFormVersion;
    uint16_t sVCVersion;
};

class TESFile
{
public:
    bool GetChunkData(void* apData, uint32_t auiMaxSize);

    char pad0[0x29c];
    FORM m_currentform;         // 29c
    uint32_t m_currentchunkID;  // 2b4
    uint32_t m_actualChunkSize; // 2b8
};

class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : uiRefCount(0) {}

    uint32_t uiRefCount;
};

class BSStorage : public BSIntrusiveRefCounted
{
public:
    virtual ~BSStorage();

    void* upStreamBuffer;
    bool UseStreamBuffer;
};

class BSMemStorage : public BSStorage
{
public:
    BSMemStorage(void* apBuffer, uint64_t auiSize)
    {
        upStreamBuffer = 0;
        UseStreamBuffer = false;
        uiBufferSize = auiSize;
        uiCurrentPos = 0;
        pBuffer = apBuffer;
    }
    ~BSMemStorage();

    uint64_t uiBufferSize;
    uint64_t uiCurrentPos;
    void* pBuffer;
};

namespace BSScript
{
    struct IObjectHandlePolicy
    {
        virtual ~IObjectHandlePolicy();
        virtual void HandleIsType();
        virtual void GetHandleType();
        virtual void IsHandleLoaded();
        virtual void IsHandleObjectAvailable();
        virtual void ShouldAttemptToCleanHandle();
        virtual void EmptyHandle();
        virtual uint64_t GetHandleForObject(uint32_t auiType, const void* apObject);
    };

    struct IHandleReaderWriter
    {
        virtual ~IHandleReaderWriter();
        void* pPolicy;
        void* pUnk;
    };

    class ObjectBindPolicy
    {
    public:
        void LoadFromBoundInfoBuffer(uint64_t auiHandle, const IHandleReaderWriter& arReaderWriter, const BSStorage& arStorage);
    };
}

namespace GameScript
{
    struct DataFileHandleReaderWriter : public BSScript::IHandleReaderWriter
    {
        DataFileHandleReaderWriter(TESFile& arFile, const BSScript::IObjectHandlePolicy& arPolicy);
    };
}

namespace BSScript
{
class IVirtualMachine
{
public:
    void IncRef() { _InterlockedIncrement(&uiRefCount); }
    void DecRef()
    {
        if (_InterlockedDecrement(&uiRefCount) == 0)
            DeleteThis(1);
    }

    virtual void DeleteThis(uint32_t auiFlags);
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void GetTypeIDForScriptObject();
    virtual void GetScriptObjectsWithATypeID();
    virtual void GetParentNativeType();
    virtual void TypeIsValid();
    virtual void ReloadType();
    virtual void TasksToJobs();
    virtual void CalculateFullReloadList();
    virtual void GetScriptStructType();
    virtual void GetScriptStructTypeNoLoad();
    virtual void GetChildStructTypes();
    virtual void v22();
    virtual void v23();
    virtual void CreateStruct();
    virtual void v25();
    virtual void v26();
    virtual void BindNativeMethod();
    virtual void v28();
    virtual void v29();
    virtual void ForEachBoundObject();
    virtual void FindBoundObject();
    virtual void MoveBoundObjects();
    virtual void ResetAllBoundObjects();
    virtual void CastObject();
    virtual void SetPropertyValue();
    virtual void GetPropertyValue();
    virtual void v37();
    virtual void v38();
    virtual void HandleImplementsEvent();
    virtual void AddEventRelay();
    virtual void RemoveEventRelay();
    virtual void RemoveAllEventRelays();
    virtual void SendEvent();
    virtual void DispatchStaticCall();
    virtual void v45();
    virtual void v46();
    virtual void DispatchUnboundMethodCall();
    virtual void IsWaitingOnLatent();
    virtual void ReturnFromLatent();
    virtual void GetErrorLogger();
    virtual BSScript::IObjectHandlePolicy& GetObjectHandlePolicy();
    virtual void v52();
    virtual BSScript::ObjectBindPolicy& GetObjectBindPolicy();

    volatile long uiRefCount;
};
}

namespace BSScript
{
    class IVirtualMachine;
}

class BSTSmartPointerVM
{
public:
    BSTSmartPointerVM(const BSTSmartPointerVM& ar) : pPtr(0)
    {
        if (ar.pPtr)
        {
            pPtr = ar.pPtr;
            pPtr->IncRef();
        }
    }
    ~BSTSmartPointerVM() {  if (pPtr) pPtr->DecRef();  }
    BSScript::IVirtualMachine* operator->() const { return pPtr; }

    BSScript::IVirtualMachine* pPtr;
};

class GameVM
{
public:
    char pad0[0xb0];
     class BSTSmartPointerVM spVM;
};

extern GameVM* BSTSingletonSDMBase_pinstanceS_GameVM;

class TESDataHandler
{
public:
    char pad0[0x1010];
    bool bBackgroundLoadVMData;
};
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern bool bBackgroundLoadVMData_uValue_str;

class IOTask
{
};
class IOManager
{
public:
    bool AddTask(IOTask* apTask);
};
extern IOManager* pIOManager;

void* AllocateDefaultAlignedBytes(uint64_t auiSize);

class BSVMLoadTask : public IOTask
{
public:
    BSVMLoadTask(void* apBuffer, uint32_t auiSize, uint64_t auiHandle, TESFile* apFile, bool abUnk);

    void* operator new(size_t auiSize) { return AllocateDefaultAlignedBytes(auiSize); }
    void operator delete(void*) {}

    char pad0[0x60];
};

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class TESFileArray;
class TESForm : public BaseFormComponent
{
public:
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk05();
    virtual void Unk06();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void* Unk50() const;

    void LoadVMData(TESFile* apFile) const;

    TESFileArray* SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

void TESForm::LoadVMData(TESFile* apFile) const
{
    MemoryContextScope context(0x16);
    if (apFile->m_currentform.sFormVersion >= 0x12)
    {
        BSTSmartPointerVM pvm(BSTSingletonSDMBase_pinstanceS_GameVM->spVM);
        BSScript::ObjectBindPolicy& rbindPolicy = pvm->GetObjectBindPolicy();
        uint32_t uisize = apFile->m_actualChunkSize;
        if (uisize)
        {
            if (uisize > 0x100000)
            {
                BSCoreMessage::Command("ShowNext", 0, 0, 0);
            }
            else
            {
                void* pbuffer = MemoryManager::Instance().GetThreadScrapHeap()->Allocate(uisize, 8);
                uint64_t kobjHandle = pvm->GetObjectHandlePolicy().GetHandleForObject(cFormType, this);
                apFile->GetChunkData(pbuffer, uisize);
                if (bBackgroundLoadVMData_uValue_str && BSTSingletonSDMBase_pinstanceS_TESDataHandler->bBackgroundLoadVMData)
                {
                    BSVMLoadTask* ptask = new BSVMLoadTask(pbuffer, uisize, kobjHandle, apFile, Unk50() != 0);
                    pIOManager->AddTask(ptask);
                }
                else
                {
                    {
                        BSMemStorage kstorage(pbuffer, uisize);
                        GameScript::DataFileHandleReaderWriter khandleReaderWriter(*apFile, pvm->GetObjectHandlePolicy());
                        rbindPolicy.LoadFromBoundInfoBuffer(kobjHandle, khandleReaderWriter, kstorage);
                    }
                    MemoryManager::Instance().GetThreadScrapHeap()->Deallocate(pbuffer);
                }
            }
        }
    }
}
