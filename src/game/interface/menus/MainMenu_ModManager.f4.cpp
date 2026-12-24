// Functions of game/interface/menus/MainMenu_ModManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSScrapArray.h"
#include <new>
#include <stdlib.h>
#include <string.h>
#include <memory>
#include "BSTArray.h"
#include "Setting.h"
#include <functional>
#include <stddef.h>
#include <stdint.h>
#include "BSSpinLock.h"

// @f4 0x140b64670
namespace ns_ModManagerPluginUtility_GetPluginFilesFromManifest {
class BSFixedStringCS;

class BSFixedString {
public:
    BSFixedString();
    BSFixedString(const char* apString);
    BSFixedString(const BSFixedStringCS& arOther);
    ~BSFixedString();
    BSFixedString& operator=(BSFixedString&& arOther);
    const char* QString() const;

private:
    void* pData;
};

void** AssignStringHandle(void** appHandle, const char* apString);

class BSFixedStringCS {
public:
    static const BSFixedStringCS& QEmptyString();
    BSFixedStringCS();
    BSFixedStringCS(const char* apString);
    ~BSFixedStringCS();
    BSFixedStringCS& operator=(const BSFixedStringCS& arOther);

    BSFixedStringCS& operator=(const char* apString)
    {
        AssignStringHandle(&pData, apString);
        return *this;
    }

private:
    void* pData;
};

extern BSFixedStringCS BSFixedStringCS_QEmptyString_empty;
extern unsigned int BSFixedStringCS_QEmptyString_local_static_guard;
extern const char string_2[];
extern void atexit_BSFixedStringCS_QEmptyString_empty();

inline const BSFixedStringCS& BSFixedStringCS::QEmptyString()
{
    // Q14: Use the shared empty string, its initialization guard, and its exit callback.
    if (!(BSFixedStringCS_QEmptyString_local_static_guard & 1)) {
        BSFixedStringCS_QEmptyString_local_static_guard |= 1;
        new (&BSFixedStringCS_QEmptyString_empty) BSFixedStringCS(string_2);
        atexit(atexit_BSFixedStringCS_QEmptyString_empty);
    }
    return BSFixedStringCS_QEmptyString_empty;
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(T&& arItem);
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
};

namespace BSStorageDefs {
enum ErrorCode { kSuccess };
enum SeekMode { kBegin };
}

class BSStorage {
public:
    virtual ~BSStorage();
    virtual uint64_t GetSize() const;
    virtual uint64_t GetPosition() const;
    virtual BSStorageDefs::ErrorCode Seek(int64_t aOffset, BSStorageDefs::SeekMode aMode) const;
    virtual BSStorageDefs::ErrorCode Read(uint64_t aSize, unsigned char* apBuffer) const;
    virtual BSStorageDefs::ErrorCode Write(uint64_t aSize, const unsigned char* apBuffer);

    template <class T>
    __forceinline BSStorageDefs::ErrorCode Read(T& arValue) const
    {
        T value;
        BSStorageDefs::ErrorCode result = Read(sizeof(T), reinterpret_cast<unsigned char*>(&value));
        arValue = T();
        if (result == BSStorageDefs::kSuccess)
            arValue = value;
        return result;
    }

    __forceinline BSStorageDefs::ErrorCode ReadString(BSFixedStringCS& arString, bool aShortLength) const
    {
        uint32_t length;
        BSStorageDefs::ErrorCode result;
        if (aShortLength) {
            uint16_t shortLength;
            result = Read(shortLength);
            length = shortLength;
        } else {
            result = Read(length);
        }

        if (result == BSStorageDefs::kSuccess) {
            if (length) {
                MemoryManager::AutoScrapBuffer buffer(length + 1, 8);
                unsigned char* text = static_cast<unsigned char*>(buffer.pPtr);
                result = Read(length, text);
                text[length] = 0;
                arString = reinterpret_cast<const char*>(text);
            } else {
                arString = BSFixedStringCS::QEmptyString();
            }
        }
        return result;
    }

    __forceinline BSStorageDefs::ErrorCode ReadString(BSFixedString& arString, bool aShortLength) const
    {
        BSFixedStringCS string;
        BSStorageDefs::ErrorCode result = ReadString(string, aShortLength);
        arString = BSFixedString(string);
        return result;
    }
};

class BSSystemFileStorage : public BSStorage {
public:
    bool IsGood() const;
};

namespace ModManagerPluginUtility {
void GetPluginFilesFromManifest(const BSSystemFileStorage& arManifestFile, BSScrapArray<BSFixedString>& aPluginFiles);
}

// src: PC_PDB_2019 0x140b64670
void ModManagerPluginUtility::GetPluginFilesFromManifest(const BSSystemFileStorage& arManifestFile, BSScrapArray<BSFixedString>& aPluginFiles)
{
    if (arManifestFile.IsGood()) {
        arManifestFile.Seek(0, BSStorageDefs::kBegin);
        BSFixedString stringHolder;
        while (arManifestFile.ReadString(stringHolder, true) == BSStorageDefs::kSuccess) {
            const char* slash = strrchr(stringHolder.QString(), '/');
            const char* dot = strrchr(stringHolder.QString(), '.');
            if (!slash)
                slash = strrchr(stringHolder.QString(), '\\');
            if (dot && *dot && slash && *slash) {
                if (!_stricmp(dot, ".esm") || !_stricmp(dot, ".esp") || !_stricmp(dot, ".esl"))
                    aPluginFiles.Add(BSFixedString(slash + 1));
            }
        }
    }
}
}   // namespace ns_ModManagerPluginUtility_GetPluginFilesFromManifest

// @f4 0x140b648d0
namespace ns_ModManagerPluginUtility_DeleteFilesUsingManifest {
class BSFixedStringCS;
extern uint32_t BSFixedStringCS_QEmptyString_local_static_guard;
extern BSFixedStringCS BSFixedStringCS_QEmptyString_empty;
extern "C" void atexit_BSFixedStringCS_QEmptyString_empty();

namespace BSStringPool { class Entry; }

class BSFixedStringCS {
public:
    BSFixedStringCS();
    BSFixedStringCS(const char* apString);
    ~BSFixedStringCS();
    BSFixedStringCS& operator=(const BSFixedStringCS& arRhs);
    BSFixedStringCS& operator<<(const char* apString);

    static const BSFixedStringCS& QEmptyString()
    {
        if (!(BSFixedStringCS_QEmptyString_local_static_guard & 1)) {
            BSFixedStringCS_QEmptyString_local_static_guard |= 1;
            new (&BSFixedStringCS_QEmptyString_empty) BSFixedStringCS("");
            atexit(atexit_BSFixedStringCS_QEmptyString_empty);
        }
        return BSFixedStringCS_QEmptyString_empty;
    }

    BSStringPool::Entry* pData;
};

class BSFixedString {
public:
    BSFixedString();
    BSFixedString(const char* apString);
    BSFixedString(const BSFixedStringCS& arString);
    ~BSFixedString();
    BSFixedString& operator=(BSFixedString&& arRhs);
    const char* QString() const;

    BSStringPool::Entry* pData;
};

class FixedLengthMemoryManagementPol;

template <class T, int N, class Policy>
class BSStringT {
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
    ~BSStringT() { pString = 0; }
    operator const T*() const { return pString ? pString : ""; }
    int SPrintF(const T* apFormat, ...);

private:
    T cBuffer[N];
    T* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

class BSIntrusiveRefCounted {
    uint32_t uiRefCount;
};

namespace BSStorageDefs {
    enum ErrorCode { kSuccess };   // other values unknown
    enum SeekMode : int;
    class StreamBuffer;
}

class BSStorage : public BSIntrusiveRefCounted {
public:
    virtual ~BSStorage();
    virtual uint64_t GetSize() const;
    virtual uint64_t GetPosition() const;
    virtual BSStorageDefs::ErrorCode Seek(int64_t, BSStorageDefs::SeekMode) const;
    virtual BSStorageDefs::ErrorCode Read(uint64_t auiNumBytes, uint8_t* apBuffer) const;
    virtual BSStorageDefs::ErrorCode Write(uint64_t auiNumBytes, const uint8_t* apBuffer);

    template <class T> BSStorageDefs::ErrorCode Read(T& arValue) const
    {
        T value;
        T result = T();
        BSStorageDefs::ErrorCode eResult = Read(sizeof(T), reinterpret_cast<uint8_t*>(&value));
        if (eResult == BSStorageDefs::kSuccess)
            result = value;
        arValue = result;
        return eResult;
    }

    // Body rebuilt from the game's out-of-line copy (0x1404666e0).
    BSStorageDefs::ErrorCode ReadString(BSFixedStringCS& arString, bool abShortLength) const
    {
        uint32_t uiLength;
        BSStorageDefs::ErrorCode eResult;
        if (abShortLength) {
            uint16_t usLength;
            eResult = Read(usLength);
            uiLength = usLength;
        } else {
            eResult = Read(uiLength);
        }
        if (eResult == BSStorageDefs::kSuccess) {
            if (uiLength) {
                MemoryManager::AutoScrapBuffer buffer(uiLength + 1, 8);
                char* pText = static_cast<char*>(buffer.pPtr);
                eResult = Read(uiLength, reinterpret_cast<uint8_t*>(pText));
                pText[uiLength] = '\0';
                arString << pText;
            } else {
                arString = BSFixedStringCS::QEmptyString();
            }
        }
        return eResult;
    }

protected:
    std::unique_ptr<BSStorageDefs::StreamBuffer> upStreamBuffer;
    bool UseStreamBuffer;
};

class BSSystemFile {
public:
    enum ErrorCode { kSuccess };   // other values unknown
    enum AccessMode { kAccessRead };   // name guessed; other values unknown
    enum OpenMode { kOpenDefault };    // name guessed; other values unknown

    static ErrorCode DeleteFileA(const char* apPath);

    unsigned int uiFlags;
    void* hFile;
};

class BSSystemFileStorage : public BSStorage {
public:
    BSSystemFileStorage(const char* apPath, BSSystemFile::AccessMode aAccess, BSSystemFile::OpenMode aOpen);
    virtual ~BSSystemFileStorage();
    bool IsGood() const;

    BSSystemFile kFile;   // name guessed
    bool bUnknown30;      // meaning unknown
    bool bUnknown31;      // meaning unknown
    bool bUnknown32;      // meaning unknown
};

class BSGameDataSystemUtility {
public:
    static BSGameDataSystemUtility& QInstance();
    virtual ~BSGameDataSystemUtility();

    uint16_t usUnknown08;    // meaning unknown
    uint8_t ucUnknown0A;     // meaning unknown
    uint32_t uiUnknown0C;    // meaning unknown
    char cUnknown10[0x420];  // text buffer (the constructor clears its first byte); meaning unknown
    uint64_t uiUnknown430;   // meaning unknown
    uint64_t uiUnknown438;   // meaning unknown
    uint64_t uiUnknown440;   // meaning unknown
    uint32_t uiUnknown448;   // meaning unknown
    char cDataPath[260];     // name guessed: folder the manifest paths are relative to
};

class TESFile {
public:
    void SetChecked(bool abChecked);
    bool CloseTES(bool abForce);
};

class TESDataHandler {
public:
    TESFile* GetListFile(const char* apFileName);
    bool RemoveListFile(TESFile* apFile);
    void CloseRegisteredArchive(const BSFixedString& arName);
};

class FileFinder {
public:
    enum FILE_LOCATION { kNotFound };   // other values unknown
    FILE_LOCATION Exist(const char* apPath, char* apFullPath, unsigned int auiFlags, unsigned int auiLocations);
};

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_17;   // TESDataHandler pinstanceS
extern FileFinder* FileFinder_pFinder;       // FileFinder instance (real name unknown)

namespace ModManagerPluginUtility {

// src: PC_PDB_2019 0x140b648d0
void DeleteFilesUsingManifest(const char* strManifestFilename)
{
    BSSystemFile::ErrorCode eDeleteResult = BSSystemFile::kSuccess;
    BSSystemFileStorage manifestFile(strManifestFilename, BSSystemFile::kAccessRead, BSSystemFile::kOpenDefault);
    if (manifestFile.IsGood()) {
        BSFixedString strpath;
        BSStringT<char, 260, FixedLengthMemoryManagementPol> strFilename;
        do {
            BSStorageDefs::ErrorCode eReadResult;
            {
                BSFixedStringCS stringHolder;
                eReadResult = manifestFile.ReadString(stringHolder, true);
                strpath = BSFixedString(stringHolder);
            }
            if (eReadResult != BSStorageDefs::kSuccess)
                break;

            const char* pSlash = strrchr(strpath.QString(), '/');
            const char* pExtension = strrchr(strpath.QString(), '.');
            if (!pSlash)
                pSlash = strrchr(strpath.QString(), '\\');

            if (pExtension && *pExtension && pSlash && *pSlash) {
                if (!_stricmp(pExtension, ".esm") || !_stricmp(pExtension, ".esp") || !_stricmp(pExtension, ".esl")) {
                    TESFile* pFile = BSTSingletonSDMBase_pinstanceS_17->GetListFile(pSlash + 1);
                    if (pFile) {
                        pFile->SetChecked(false);
                        pFile->CloseTES(true);
                        BSTSingletonSDMBase_pinstanceS_17->RemoveListFile(pFile);
                    }
                } else if (!_stricmp(pExtension, ".ba2")) {
                    BSTSingletonSDMBase_pinstanceS_17->CloseRegisteredArchive(pSlash + 1);
                }
            }

            BSGameDataSystemUtility& gameDataUtility = BSGameDataSystemUtility::QInstance();
            strFilename.SPrintF("%s%s", gameDataUtility.cDataPath, strpath.QString());
            if (FileFinder_pFinder->Exist(strFilename, 0, 1, 0xFFFFFFFF))
                eDeleteResult = BSSystemFile::DeleteFileA(strFilename);
        } while (eDeleteResult == BSSystemFile::kSuccess);
    }
}

}
}   // namespace ns_ModManagerPluginUtility_DeleteFilesUsingManifest

// @f4 0x140b64fa0
#pragma push_macro("SF_INLINE")
namespace ns_ModManager_FinishInitModManager {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Instance_cbuffer;
    }

    // MemoryManager::Allocate  src: PC_PDB_2019 (bound name)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    // MemoryManager::Deallocate  // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* instance, unsigned int* state);

    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager MemoryManager_Instance_cbuffer;
    static unsigned int MemoryManager_Instance_uiinitFence;
};

// Scaleform's own inline marker (Kernel/SF_Types.h: __forceinline under MSVC).  src: modding community (Scaleform SDK)
#define SF_INLINE __forceinline

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_UInt = 4,
        VT_Number = 5,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        unsigned int UIValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        virtual ~ObjectInterface();
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool GetElement(void* data, unsigned int index, Value* value) const;
        unsigned int GetArraySize(void* data) const;
        bool RemoveElements(void* data, unsigned int index, int count);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);

        // The movie the values belong to.  src: modding community (Scaleform SDK: pMovieRoot)
        class Movie* pMovieRoot;
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }
    Value(double v) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    Value& operator=(const Value& src)
    {
        if (this != &src) {
            if (IsManagedValue()) {
                ReleaseManagedValue();
            }
            Type = src.Type;
            mValue = src.mValue;
            DataAux = src.DataAux;
            if (src.IsManagedValue()) {
                AcquireManagedValue(src);
            }
        }
        return *this;
    }
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsBool() const { return GetType() == VT_Boolean; }
    bool IsString() const { return GetType() == VT_String; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool GetBool() const { return mValue.BValue; }
    SF_INLINE const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    bool GetElement(unsigned int index, Value* value) const
    {
        return pObjectInterface->GetElement(mValue.pData, index, value);
    }
    unsigned int GetArraySize() const { return pObjectInterface->GetArraySize(mValue.pData); }
    bool RemoveElements(unsigned int index, int count = -1)
    {
        return pObjectInterface->RemoveElements(mValue.pData, index, count);
    }
    bool RemoveElement(unsigned int index) { return RemoveElements(index, 1); }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

// A Scaleform movie.  src: PC_PDB_2019 (class name)
class Movie {
public:
    // Scaleform::GFx::Movie::CreateObject  // src: PC_PDB_2019 0x1420ff480 (the shared symbol map does not bind its
    // decorated name)
    void CreateObject(Value* value, const char* className, const Value* args, unsigned int argCount);
};

}  // namespace GFx
}  // namespace Scaleform

// The system's platform services (Steam on PC).  src: PC_PDB_2019 (class name)
class BSSystemUtility {
public:
    // BSSystemUtility::QInstance  src: PC_PDB_2019 (bound name)
    static BSSystemUtility& QInstance();
    virtual ~BSSystemUtility();
    // Gives the signed-in user's encrypted app ticket and its size.  src: reasoned (the Steam version stores a buffer
    // and its length)
    virtual void GetEncryptedAppTicket(unsigned char*& ticket, uint64_t& size);
    // src: PC_PDB_2019 (bound name)
    void AuthenticateUser();

    uint8_t pad08[0xa0];
    // Called when AuthenticateUser has an answer.  src: reasoned
    void (*authenticateCallback)(int result);   // +A8
};

// A texture the game gives to Scaleform movies by name.  src: PC_PDB_2019 (class name)
class BSScaleformExternalTexture {
public:
    // src: PC_PDB_2019 (bound names)
    BSScaleformExternalTexture();
    ~BSScaleformExternalTexture();

    void* pad00[3];
};

namespace BSPlatform {
    // The result of a Bethesda.net request.  src: PC_PDB_2019 (enum name)
    enum BNetResult {};

    // The Bethesda.net platform.  src: PC_PDB_2019 (class name)
    class BSBethesdaPlatform {
    public:
        // src: PC_PDB_2019 (bound names)
        BNetResult Logout();
        bool IsLoggedIn(bool flag) const;
    };
}

// The platform singleton.  src: reasoned
extern BSPlatform::BSBethesdaPlatform* BSTSingletonSDMBase_pinstanceS_256;

// The game's data folders.  src: PC_PDB_2019 (class name); layout src: reasoned (the free space read by the menu)
class BSGameDataSystemUtility {
public:
    // src: PC_PDB_2019 (bound name)
    static BSGameDataSystemUtility& QInstance();
    uint8_t pad000[0x430];
    unsigned int freeSpace;   // +430
};

// The mod manager menu's functions.  src: PC_PDB_2019 (namespace name)
namespace ModManager {
    // A texture downloaded for the menu.  src: PC_PDB_2019 (class name and layout)
    class DownloadedTextureData {
    public:
        // How the texture is used.  src: PC_PDB_2019 (enum name); values src: reasoned
        enum USAGE {
            kFreed = 3,
        };

        static void* operator new[](size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
        static void operator delete[](void* block) { MemoryManager::GetSingleton().Deallocate(block, false); }
        DownloadedTextureData() : _Usage(kFreed), _UserCount(0), _CurrAge(0) {}

        BSScaleformExternalTexture _SFTexture;  // +00
        USAGE _Usage;                           // +18
        unsigned int _UserCount;                // +1C
        unsigned int _CurrAge;                  // +20
    };

    // The menu's textures, movie values, state and two login states.  src: reasoned
    extern DownloadedTextureData* ModManager_DownloadedTexturesA;
    extern Scaleform::GFx::Value ModManager_ManagerObj;
    extern Scaleform::GFx::Value ModManager_ModsDataMap;
    extern Scaleform::GFx::Value ModManager_BlacklistedMods;
    extern int ModManager_QueuedActions;
    extern bool ModManager_bNeedEula;
    extern bool ModManager_bLoginNeedsLink;

    // src: PC_PDB_2019 (bound names)
    void InitModsStagingFolders();
    void PopulateLibraryPluginList();
    void ShowSpinnerText(const char* text);
    void SteamAuthLoginCallback(int result);
    void DoStandardLogin(bool gotoQuickAccount);
    void FinishInitModManager();
}

// Makes the menu's textures, staging folders and data objects, fills the library, then logs in: through Steam when
// there is a Steam ticket, otherwise with the saved login, otherwise on the login screen; then shows the free space.
// src: PC_PDB_2019 0x140b64fa0
void ModManager::FinishInitModManager()
{
    ModManager_QueuedActions = 0;
    ModManager_DownloadedTexturesA = new DownloadedTextureData[125];
    InitModsStagingFolders();
    ModManager_ManagerObj.pObjectInterface->pMovieRoot->CreateObject(&ModManager_ModsDataMap, 0, 0, 0);
    ModManager_ManagerObj.pObjectInterface->pMovieRoot->CreateObject(&ModManager_BlacklistedMods, 0, 0, 0);
    PopulateLibraryPluginList();
    ModManager_bNeedEula = false;
    ModManager_bLoginNeedsLink = true;
    unsigned char* ticket;
    uint64_t ticketSize;
    BSSystemUtility::QInstance().GetEncryptedAppTicket(ticket, ticketSize);
    if (ticket && *ticket) {
        BSTSingletonSDMBase_pinstanceS_256->Logout();
        ShowSpinnerText("$Logging you in...");
        BSSystemUtility::QInstance().authenticateCallback = SteamAuthLoginCallback;
        BSSystemUtility::QInstance().AuthenticateUser();
        if (BSTSingletonSDMBase_pinstanceS_256->IsLoggedIn(true)) {
            ShowSpinnerText("$Verifying Connection");
        }
    } else if (BSTSingletonSDMBase_pinstanceS_256->IsLoggedIn(true)) {
        ShowSpinnerText("$Waiting for data...");
        ModManager_QueuedActions |= 2;
    } else {
        ModManager_bLoginNeedsLink = false;
        DoStandardLogin(false);
    }
    Scaleform::GFx::Value freeSpace(BSGameDataSystemUtility::QInstance().freeSpace * 1024.0);
    ModManager_ManagerObj.Invoke("SetLibraryFreeSpace", 0, &freeSpace, 1);
}
}   // namespace ns_ModManager_FinishInitModManager
#pragma pop_macro("SF_INLINE")

// @f4 0x140b65210
namespace ns_ModManager_PopulateEmail {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* a_manager, int32_t* a_state);

// Heap string: buffer, length, capacity.
struct BSStringT
{
    char* data;         // 00
    uint16_t size;      // 08
    uint16_t capacity;  // 0A

    void Set(const char* a_text, uint32_t a_length);
};

// Scaleform GFx::Value as laid out in the game: object interface, type, payload, aux data.
namespace Scaleform { namespace GFx {
class Value
{
public:
    class ObjectInterface;

    enum
    {
        kManagedBit = 0x40,
        kTypeMask = 0x8F,
        kDisplayObject = 10
    };

    Value() : objectInterface(0), type(0) {}
    ~Value();
    bool IsManaged() const { return (type & kManagedBit) != 0; }
    bool IsDisplayObject() const { return (type & kTypeMask) == kDisplayObject; }

    ObjectInterface* objectInterface;  // 00
    uint32_t type;                     // 08
    union ValueUnion { void* data; double number; } value;  // 10
    uint64_t dataAux;                  // 18
};

class MovieRoot;
}}
void UIUtils_CreateManagedString(Scaleform::GFx::MovieRoot* a_movie, Scaleform::GFx::Value* a_value, const char* a_text);
namespace Scaleform { namespace GFx {

class Value::ObjectInterface
{
public:
    void* unk00;          // 00
    MovieRoot* movieRoot;  // 08

    bool Scaleform_GFx_Value_ObjectInterface_SetMember(void* a_data, const char* a_name, const Value& a_value, bool a_isDisplayObject);
    void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(Value* a_value, void* a_data);
};

class MovieRoot
{
public:
    void UIUtils_CreateManagedString(Value* a_value, const char* a_text);
};

inline Value::~Value()
{
    if (IsManaged()) {
        objectInterface->Scaleform_GFx_Value_ObjectInterface_ObjectRelease(this, value.data);
    }
}
} }

extern BSStringT ModManager_strDefaultEmail;
extern Scaleform::GFx::Value ModManager_LoginObj;
void ModManager_PopulateEULA(void* a_arg);
extern char string_2[];

void ModManager_PopulateEmail(const char* a_email)
{
    BSStringT text;
    text.data = 0;
    text.size = 0;
    text.capacity = 0;
    text.Set(a_email, 0);

    char* old = ModManager_strDefaultEmail.data;
    ModManager_strDefaultEmail.data = text.data;
    ModManager_strDefaultEmail.size = text.size;
    ModManager_strDefaultEmail.capacity = text.capacity;
    if (old) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(old, false);
    }

    Scaleform::GFx::Value value;
    UIUtils_CreateManagedString(ModManager_LoginObj.objectInterface->movieRoot, &value, ModManager_strDefaultEmail.data ? ModManager_strDefaultEmail.data : string_2);
    ModManager_LoginObj.objectInterface->Scaleform_GFx_Value_ObjectInterface_SetMember(ModManager_LoginObj.value.data, "DefaultEmail", value, ModManager_LoginObj.IsDisplayObject());
    ModManager_PopulateEULA(0);
}
}   // namespace ns_ModManager_PopulateEmail

// @f4 0x140b65330
namespace ns_ModManager_ShowSpinnerText {
// ModManager_ShowSpinnerText: calls ShowSpinner on the interface object held in ModManager_LoginObj with the given text, when that value
// is neither undefined nor null. Scaleform::GFx::Value after CommonLibF4 (GFx_Player.h: layout, types, the inline
// constructor, destructor and Invoke); the object interface's out-of-line Invoke and ObjectRelease are placeholders;
// private stand-ins until include/ has them.

namespace Scaleform
{
    namespace GFx
    {
        // src: CommonLibF4 GFx_Player.h
        class Value
        {
        public:
            enum ValueType
            {
                kUndefined,
                kNull,
                kBoolean,
                kInt,
                kUInt,
                kNumber,
                kString,
                kStringW,
                kObject,
                kArray,
                kDisplayObject,
                kClosure,

                kManagedBit = 1 << 6,
                kConvertBit = 1 << 7,
                kTypeMask = kConvertBit | 0x0F
            };

            class ObjectInterface
            {
            public:
                bool Invoke(void* data, Value* result, const char* name, const Value* args, size_t numArgs, bool isDisplayObject);   // Invoke
                void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(Value* value, void* object);   // ObjectRelease
            };

            Value(const char* text) : _objectInterface(0), _type(kString) { _value.string = text; }

            ~Value()
            {
                if (IsManagedValue())
                    ReleaseManagedValue();
                _type = kUndefined;
            }

            int GetType() const { return _type & kTypeMask; }
            bool IsUndefined() const { return GetType() == kUndefined; }
            bool IsNull() const { return GetType() == kNull; }
            bool IsDisplayObject() const { return GetType() == kDisplayObject; }
            bool IsManagedValue() const { return (_type & kManagedBit) != 0; }
            void ReleaseManagedValue() { _objectInterface->Scaleform_GFx_Value_ObjectInterface_ObjectRelease(this, _value.data); }

            bool Invoke(const char* name, Value* result, const Value* args, size_t numArgs)
            {
                return _objectInterface->Invoke(_value.data, result, name, args, numArgs, IsDisplayObject());
            }

            union ValueUnion
            {
                const char* string;
                void* data;
            };

            ObjectInterface* _objectInterface;
            int _type;
            ValueUnion _value;
        };
    }
}

extern Scaleform::GFx::Value ModManager_LoginObj;   // the interface object

void ModManager_ShowSpinnerText(const char* text)
{
    if (!ModManager_LoginObj.IsUndefined() && !ModManager_LoginObj.IsNull())
    {
        Scaleform::GFx::Value argument(text);
        ModManager_LoginObj.Invoke("ShowSpinner", 0, &argument, 1);
    }
}
}   // namespace ns_ModManager_ShowSpinnerText

// @f4 0x140b653c0
#pragma push_macro("SF_INLINE")
namespace ns_ModManager_DoStandardLogin {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Instance_cbuffer;
    }

    // MemoryManager::Allocate  src: PC_PDB_2019 (bound name)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    // MemoryManager::Deallocate  // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* instance, unsigned int* state);

    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager MemoryManager_Instance_cbuffer;
    static unsigned int MemoryManager_Instance_uiinitFence;
};

// Scaleform's own inline marker (Kernel/SF_Types.h: __forceinline under MSVC).  src: modding community (Scaleform SDK)
#define SF_INLINE __forceinline

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_UInt = 4,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        unsigned int UIValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool GetElement(void* data, unsigned int index, Value* value) const;
        unsigned int GetArraySize(void* data) const;
        bool RemoveElements(void* data, unsigned int index, int count);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    Value& operator=(const Value& src)
    {
        if (this != &src) {
            if (IsManagedValue()) {
                ReleaseManagedValue();
            }
            Type = src.Type;
            mValue = src.mValue;
            DataAux = src.DataAux;
            if (src.IsManagedValue()) {
                AcquireManagedValue(src);
            }
        }
        return *this;
    }
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsBool() const { return GetType() == VT_Boolean; }
    bool IsString() const { return GetType() == VT_String; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool GetBool() const { return mValue.BValue; }
    SF_INLINE const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    bool GetElement(unsigned int index, Value* value) const
    {
        return pObjectInterface->GetElement(mValue.pData, index, value);
    }
    unsigned int GetArraySize() const { return pObjectInterface->GetArraySize(mValue.pData); }
    bool RemoveElements(unsigned int index, int count = -1)
    {
        return pObjectInterface->RemoveElements(mValue.pData, index, count);
    }
    bool RemoveElement(unsigned int index) { return RemoveElements(index, 1); }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

}  // namespace GFx
}  // namespace Scaleform

namespace BSPlatform {
    // The Bethesda.net platform.  src: PC_PDB_2019 (class name)
    class BSBethesdaPlatform {
    public:
        // src: PC_PDB_2019 (bound name)
        bool GetDefaultNewsOptIn() const;
    };
}

// The platform singleton.  src: reasoned
extern BSPlatform::BSBethesdaPlatform* BSTSingletonSDMBase_pinstanceS_256;
// An empty message.  src: reasoned (points at an empty string)
extern const char* sBNetDeveloperUsername_uValue_str;

// The mod manager menu's functions.  src: PC_PDB_2019 (namespace name)
namespace ModManager {
    // The menu's movie root.  src: reasoned
    extern Scaleform::GFx::Value ModManager_LoginObj;

    // src: PC_PDB_2019 (bound name)
    void DoStandardLogin(bool gotoQuickAccount);
}

// Tells the movie whether news is wanted by default, then shows the quick account page or the login screen.
// src: PC_PDB_2019 0x140b653c0
void ModManager::DoStandardLogin(bool gotoQuickAccount)
{
    ModManager_LoginObj.SetMember("GetNewsByDefault", Scaleform::GFx::Value(BSTSingletonSDMBase_pinstanceS_256->GetDefaultNewsOptIn()));
    if (gotoQuickAccount) {
        ModManager_LoginObj.Invoke("ShowNewAccountPage", 0, 0, 0);
    } else {
        Scaleform::GFx::Value message(sBNetDeveloperUsername_uValue_str);
        ModManager_LoginObj.Invoke("ShowLoginScreen", 0, &message, 1);
    }
}
}   // namespace ns_ModManager_DoStandardLogin
#pragma pop_macro("SF_INLINE")

// @f4 0x140b65510
namespace ns_ModManager_AttemptLogin {
class DynamicMemoryManagementPol
{
};

template <class T, int N, class P>
class BSStringT : public P
{
public:
	BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
	BSStringT(const T* apString) : pString(0), sLen(0), sMaxLen(0) { Set(apString, 0); }
	~BSStringT()
	{
		if (pString)
			MemoryManager::Instance().Deallocate(pString, false);
	}
	BSStringT& operator=(BSStringT&& arOther)
	{
		T* pTmp = pString;
		pString = arOther.pString;
		arOther.pString = pTmp;
		unsigned short sTmp = sLen;
		sLen = arOther.sLen;
		arOther.sLen = sTmp;
		sTmp = sMaxLen;
		sMaxLen = arOther.sMaxLen;
		arOther.sMaxLen = sTmp;
		return *this;
	}
	// __declspec(noalias): Set receives the temporary string's address; the game never reloads the
	// temporary after the move into the static, so the address must not escape (noalias-on-address-taker).
	__declspec(noalias) bool Set(const T* apString, unsigned __int64 auiLength);   // 0x140044040

	T* pString;
	unsigned short sLen;
	unsigned short sMaxLen;
};

namespace BSPlatform
{
	enum BNetResult
	{
		BNET_RESULT_LOGIN_FAILED = 0x142
	};

	class BSBethesdaPlatform
	{
	public:
		BNetResult Logout();                                                                                          // 0x142572dd0
		unsigned __int64 LoginAsync(const char* astrUsername, const char* astrPassword,
			std::function<void(BNetResult, unsigned __int64)> afCallback);                                            // 0x1425729c0
	};
}

extern BSPlatform::BSBethesdaPlatform* BSTSingletonSDMBase_pinstanceS_256;   // BSBethesdaPlatform pInstanceS

namespace ModManager
{
	enum ASYNC_REQUEST_TYPE
	{
		ART_DEV_LOGIN = 1,
		ART_LOGIN = 4
	};

	struct AsyncModRequest;

	void StandardBnetCallbackFn(BSPlatform::BNetResult aeResult, unsigned __int64 auiRequestID);
	void ShowSpinnerText(const char* astrText);                                                                  // 0x140b65330
	AsyncModRequest* AddAsyncRequest(ASYNC_REQUEST_TYPE aeType, unsigned __int64 auiRequestID, const char* astrName);   // 0x140b6e9c0
	void ReturnToLoginAfterFailure(BSPlatform::BNetResult aeResult, ASYNC_REQUEST_TYPE aeType);                   // 0x140b65760
	bool ProcessAuthResult();                                                                                    // 0x140b6f2a0

	bool AttemptLogin(const char* astrUsername, const char* astrPassword, bool aIsDevLogin);
}

extern BSStringT<char, -1, DynamicMemoryManagementPol> ModManager_strLastUsername;   // username
extern BSStringT<char, -1, DynamicMemoryManagementPol> ModManager_strLastPassword;   // password
extern int ModManager_AuthResult;

// src: PC_PDB_2019 0x140b65510
bool ModManager::AttemptLogin(const char* astrUsername, const char* astrPassword, bool aIsDevLogin)
{
	bool bResult = false;
	if (astrUsername && *astrUsername && astrPassword && *astrPassword)
	{
		BSTSingletonSDMBase_pinstanceS_256->Logout();
		unsigned __int64 uiRequestID = BSTSingletonSDMBase_pinstanceS_256->LoginAsync(astrUsername, astrPassword, StandardBnetCallbackFn);
		ModManager_strLastUsername = astrUsername;
		ModManager_strLastPassword = astrPassword;
		if (uiRequestID != (unsigned __int64)-1)
		{
			ShowSpinnerText("$Logging you in...");
			AddAsyncRequest(aIsDevLogin ? ART_DEV_LOGIN : ART_LOGIN, uiRequestID, 0);
			bResult = true;
		}
		else if (ModManager_AuthResult)
		{
			ProcessAuthResult();
		}
		else
		{
			ReturnToLoginAfterFailure(BSPlatform::BNET_RESULT_LOGIN_FAILED, aIsDevLogin ? ART_DEV_LOGIN : ART_LOGIN);
		}
	}
	return bResult;
}
}   // namespace ns_ModManager_AttemptLogin

// @f4 0x140b65760
#pragma push_macro("SF_INLINE")
namespace ns_ModManager_ReturnToLoginAfterFailure {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Instance_cbuffer;
    }

    // MemoryManager::Allocate  src: PC_PDB_2019 (bound name)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    // MemoryManager::Deallocate  // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* instance, unsigned int* state);

    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager MemoryManager_Instance_cbuffer;
    static unsigned int MemoryManager_Instance_uiinitFence;
};

// Scaleform's own inline marker (Kernel/SF_Types.h: __forceinline under MSVC).  src: modding community (Scaleform SDK)
#define SF_INLINE __forceinline

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_UInt = 4,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        unsigned int UIValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool GetElement(void* data, unsigned int index, Value* value) const;
        unsigned int GetArraySize(void* data) const;
        bool RemoveElements(void* data, unsigned int index, int count);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    Value& operator=(const Value& src)
    {
        if (this != &src) {
            if (IsManagedValue()) {
                ReleaseManagedValue();
            }
            Type = src.Type;
            mValue = src.mValue;
            DataAux = src.DataAux;
            if (src.IsManagedValue()) {
                AcquireManagedValue(src);
            }
        }
        return *this;
    }
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsBool() const { return GetType() == VT_Boolean; }
    bool IsString() const { return GetType() == VT_String; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool GetBool() const { return mValue.BValue; }
    SF_INLINE const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    bool GetElement(unsigned int index, Value* value) const
    {
        return pObjectInterface->GetElement(mValue.pData, index, value);
    }
    unsigned int GetArraySize() const { return pObjectInterface->GetArraySize(mValue.pData); }
    bool RemoveElements(unsigned int index, int count = -1)
    {
        return pObjectInterface->RemoveElements(mValue.pData, index, count);
    }
    bool RemoveElement(unsigned int index) { return RemoveElements(index, 1); }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

}  // namespace GFx
}  // namespace Scaleform

// The engine's reader-writer lock.  src: PC_PDB_2019 (class name)
class BSReadWriteLock {
public:
    // src: PC_PDB_2019 (bound names)
    void LockForWrite();
    void UnlockWrite();
    uint32_t threadID;
    volatile int lockValue;
};

template <class T>
class BSTArrayIterator {
public:
    BSTArrayIterator(T* item) : current(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : current(other.current) {}
    ~BSTArrayIterator() {}
    T& operator*() const { return *current; }
    BSTArrayIterator& operator++()
    {
        ++current;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return current != other.current; }
    T* current;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;
    iterator begin()
    {
        T* item = static_cast<T*>(data);
        if (!size) {
            item = 0;
        }
        return iterator(item);
    }
    iterator end()
    {
        T* item;
        if (!size) {
            item = 0;
        } else {
            item = static_cast<T*>(data) + size;
        }
        return iterator(item);
    }
    void clear()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
};

namespace BSPlatform {
    // The result of a Bethesda.net request.  src: PC_PDB_2019 (enum name)
    enum BNetResult {
        kResultNone = 0,
    };
    namespace Logger {
        // Which part of the game logs an error.  src: PC_PDB_2019 (enum name); values src: reasoned
        enum ClientModule {
            kModuleModManager = 1,
            kModuleCreationClub = 2,
        };
    }
    // The Bethesda.net service.  src: PC_PDB_2019 (class name)
    class BSBethesdaPlatform {
    public:
        // src: PC_PDB_2019 (bound names)
        void CancelRequest(uint64_t aID);
        BNetResult Logout();
        static void LogClientErrorToBNet(Logger::ClientModule module, __int64 code, __int64 result, const char* format, ...);
        // BSPlatform::BSBethesdaPlatform::GetBNetResultString  // src: PC_PDB_2019 0x142576d70 (the shared symbol map
        // does not bind its decorated name)
        static const char* GetBNetResultString(BNetResult result);
    };
}
// The Bethesda.net service object.  src: reasoned
extern BSPlatform::BSBethesdaPlatform* BSTSingletonSDMBase_pinstanceS_256;

// The mod manager menu's functions.  src: PC_PDB_2019 (namespace name)
namespace ModManager {
    // What a pending request was for.  src: PC_PDB_2019 (enum name)
    enum ASYNC_REQUEST_TYPE : unsigned int {
        kRequestNone = 0,
    };

    // A request waiting for Bethesda.net.  src: PC_PDB_2019 (struct name and layout)
    struct AsyncModRequest {
        virtual ~AsyncModRequest();
        uint64_t _ID;
    };

    // The menu's movie values, state and request lists.  src: reasoned
    extern Scaleform::GFx::Value ModManager_ManagerObj;
    extern Scaleform::GFx::Value ModManager_LoginObj;
    extern int ModManager_ModDataInitState;
    extern bool ModManager_DeletingMod;
    extern BSTArray<AsyncModRequest*> ModManager_AsyncRequestLog;
    extern BSTArray<AsyncModRequest*> ModManager_PendingRequests;

    // src: PC_PDB_2019 (bound name)
    void ReturnToLoginAfterFailure(BSPlatform::BNetResult aResult, ASYNC_REQUEST_TYPE aType);
}

// Logs the failed request, sends the menu back to its login screen with the error text, drops every request and
// logs out.  src: PC_PDB_2019 0x140b65760
void ModManager::ReturnToLoginAfterFailure(BSPlatform::BNetResult aResult, ASYNC_REQUEST_TYPE aType)
{
    const char* errorText = BSPlatform::BSBethesdaPlatform::GetBNetResultString(aResult);
    BSPlatform::BSBethesdaPlatform::LogClientErrorToBNet(BSPlatform::Logger::kModuleModManager, aType, aResult,
        "ModsMenu.AsyncRequestHandler: Did not handle: %s [ART: %u]", errorText, aType);
    ModManager_ManagerObj.Invoke("BackToLogin", 0, 0, 0);
    Scaleform::GFx::Value text(errorText);
    ModManager_LoginObj.Invoke("ShowLoginScreen_AfterFailure", 0, &text, 1);
    ModManager_ModDataInitState = 0;
    ModManager_DeletingMod = false;
    for (BSTArray<AsyncModRequest*>::iterator it = ModManager_AsyncRequestLog.begin(), end = ModManager_AsyncRequestLog.end(); it != end; ++it) {
        BSTSingletonSDMBase_pinstanceS_256->CancelRequest((*it)->_ID);
    }
    for (BSTArray<AsyncModRequest*>::iterator it = ModManager_AsyncRequestLog.begin(), end = ModManager_AsyncRequestLog.end(); it != end; ++it) {
        delete *it;
    }
    ModManager_AsyncRequestLog.clear();
    for (BSTArray<AsyncModRequest*>::iterator it = ModManager_PendingRequests.begin(), end = ModManager_PendingRequests.end(); it != end; ++it) {
        delete *it;
    }
    ModManager_PendingRequests.clear();
    BSTSingletonSDMBase_pinstanceS_256->Logout();
}
}   // namespace ns_ModManager_ReturnToLoginAfterFailure
#pragma pop_macro("SF_INLINE")

// @f4 0x140b65b70
namespace ns_ModManager_PopulateModData {
class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* buffer, uint32_t* initFence);

class MemoryManager
{
public:
    static MemoryManager& Instance()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Instance_cbuffer;
    }
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    void Deallocate(void* block, bool aligned);
};

class DynamicMemoryManagementPol
{
public:
    static void Deallocate(void* block) { MemoryManager::Instance().Deallocate(block, false); }
};

// A heap string with a 16-bit length and capacity.
template <class T, int N = -1, class Policy = DynamicMemoryManagementPol>
class BSStringT : public Policy
{
public:
    ~BSStringT()
    {
        if (pString) {
            Policy::Deallocate(pString);
            pString = 0;
        }
    }
    const T* c_str() const { return pString ? pString : ""; }

    T* pString;
    uint16_t length;
    uint16_t capacity;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArrayBase_dtor(BSTArrayBase* base);

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArray()
    {
        BSTArrayHeapAllocator_ctor(this);
        BSTArrayBase_ctor(this);
    }
    ~BSTArray()
    {
        T* items = static_cast<T*>(data);
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i)
                items[i].~T();
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
    T* begin()
    {
        T* items = static_cast<T*>(data);
        return size == 0 ? 0 : items;
    }
    T* end()
    {
        T* items = static_cast<T*>(data);
        return size == 0 ? 0 : items + size;
    }
};

namespace Scaleform
{
namespace GFx
{
class Movie;
class Value;

class ObjectInterface
{
public:
    virtual ~ObjectInterface();

    Movie* pMovieRoot;
};

bool Scaleform_GFx_Value_ObjectInterface_GetMember(ObjectInterface* self, void* data, const char* name, Value* value, bool isDisplayObject);
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(ObjectInterface* self, Value* value, void* data);
bool Scaleform_GFx_Value_ObjectInterface_PushBack(ObjectInterface* self, void* data, const Value& value);
bool Scaleform_GFx_Value_ObjectInterface_SetMember(ObjectInterface* self, void* data, const char* name, const Value& value, bool isDisplayObject);
void Scaleform_GFx_Movie_CreateArray(Movie* movie, Value* value);
void Scaleform_GFx_Movie_CreateObject(Movie* movie, Value* value, const char* className, const Value* args, uint32_t argCount);

class Value
{
public:
    enum ValueType
    {
        VT_Undefined = 0,
        VT_Null = 1,
        VT_Boolean = 2,
        VT_Int = 3,
        VT_UInt = 4,
        VT_Number = 5,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0f
    };

    union ValueUnion
    {
        double NValue;
        bool BValue;
        uint32_t UValue;
        const char* pString;
        void* pData;
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool value) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = value; }
    Value(uint32_t value) : pObjectInterface(0), Type(VT_UInt) { mValue.UValue = value; }
    Value(const char* value) : pObjectInterface(0), Type(VT_String) { mValue.pString = value; }
    ~Value()
    {
        if (IsManagedValue())
            ReleaseManagedValue();
        Type = VT_Undefined;
    }

    bool IsManagedValue() const { return ((static_cast<uint32_t>(Type) >> 6) & 1) != 0; }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    bool GetBool() const { return mValue.BValue; }
    Movie* GetMovie() const { return pObjectInterface->pMovieRoot; }
    void ReleaseManagedValue()
    {
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(pObjectInterface, this, mValue.pData);
        pObjectInterface = 0;
    }
    bool GetMember(const char* name, Value* value) const
    {
        return Scaleform_GFx_Value_ObjectInterface_GetMember(pObjectInterface, mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return Scaleform_GFx_Value_ObjectInterface_SetMember(pObjectInterface, mValue.pData, name, value, IsDisplayObject());
    }
    bool PushBack(const Value& value) { return Scaleform_GFx_Value_ObjectInterface_PushBack(pObjectInterface, mValue.pData, value); }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};
}
}

namespace UIUtils
{
void UIUtils_CreateManagedString(Scaleform::GFx::Movie& movie, Scaleform::GFx::Value* value, const char* text);
}
using UIUtils::UIUtils_CreateManagedString;

namespace BSPlatform
{
enum BNetResult
{
    kBNetResult_OK = 0
};

class BSBethesdaPlatform;
}

typedef BSTArray<BSStringT<char>, BSTArrayHeapAllocator> StringArray;
typedef std::function<void(BSPlatform::BNetResult, unsigned __int64, const StringArray&)> StringListCallback;

BSPlatform::BNetResult BSPlatform_BSBethesdaPlatform_GetCategoriesList(BSPlatform::BSBethesdaPlatform* platform, StringArray& categories, bool cached);
unsigned __int64 BSPlatform_BSBethesdaPlatform_GetBlacklistAsync(BSPlatform::BSBethesdaPlatform* platform, StringListCallback callback);
extern BSPlatform::BSBethesdaPlatform* BSTSingletonSDMBase_pinstanceS_256;

void ModManager_ShowSpinnerText(const char* text);
void ModManager_StartCategoryRefresh(uint32_t category);
void ModManager_RefreshDownloadedModsInfo();
void ModManager_GetBlacklistCallbackFn(BSPlatform::BNetResult result, unsigned __int64 requestId, const StringArray& blacklist);

// The mod menu's state flags, its ready state, its root object and the array of category entries.
extern uint32_t ModManager_QueuedActions;
extern uint32_t ModManager_ModDataInitState;
extern Scaleform::GFx::Value ModManager_ManagerObj;
extern Scaleform::GFx::Value ModManager_ModsCategoryArray;

namespace ModManager
{
// A request to the platform that is still waiting for its answer.
struct AsyncModRequest
{
    AsyncModRequest(unsigned __int64 requestId, uint32_t type, uint32_t category)
        : requestId(requestId), type(type), category(category), userData(0)
    {
    }
    virtual ~AsyncModRequest();

    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }

    unsigned __int64 requestId;
    uint32_t type;
    uint32_t category;
    void* userData;
};

void AddAsyncRequest_NoCreate(AsyncModRequest* request);
void PopulateModData();
}

// src: PC_PDB_2019 0x140b65b70
void ModManager::PopulateModData()
{
    using Scaleform::GFx::Value;

    ModManager_QueuedActions &= ~2;
    Value newObject;
    Value newArray;
    Value newString;
    Value minimalMode;
    ModManager_ManagerObj.GetMember("dataArray", &ModManager_ModsCategoryArray);
    ModManager_ManagerObj.GetMember("minimalMode", &minimalMode);
    if (minimalMode.GetBool())
        ModManager_ShowSpinnerText("$Loading mods...");
    else
        ModManager_ShowSpinnerText("$LoadingModsIntro");

    for (uint32_t i = 0; i < 19; ++i) {
        Scaleform_GFx_Movie_CreateObject(ModManager_ManagerObj.GetMovie(), &newObject, 0, 0, 0);
        newObject.SetMember("loaded", Value(false));
        switch (i) {
        case 1:
            newObject.SetMember("loaded", Value(true));
            break;
        case 2:
            newObject.SetMember("text", Value("$Need Updates"));
            break;
        case 3:
            newObject.SetMember("text", Value("$My Library"));
            newObject.SetMember("modLimitExist", Value(false));
            break;
        case 4:
            newObject.SetMember("text", Value("$My Favorites"));
            break;
        case 5:
            newObject.SetMember("text", Value("$My Creations"));
            break;
        case 0:
            newObject.SetMember("text", Value("$Featured"));
            break;
        case 6:
            newObject.SetMember("text", Value("$MostPopularToday"));
            newObject.SetMember("subFilterIndex", Value(6u));
            newObject.SetMember("prevSubFilter", Value(9u));
            break;
        case 7:
            newObject.SetMember("text", Value("$MostPopularThisWeek"));
            newObject.SetMember("subFilterIndex", Value(7u));
            break;
        case 8:
            newObject.SetMember("text", Value("$MostPopularThisMonth"));
            newObject.SetMember("subFilterIndex", Value(8u));
            break;
        case 9:
            newObject.SetMember("text", Value("$MostPopularAllTime"));
            newObject.SetMember("subFilterIndex", Value(9u));
            newObject.SetMember("nextSubFilter", Value(6u));
            break;
        case 10:
            newObject.SetMember("text", Value("$HighestRatedToday"));
            newObject.SetMember("subFilterIndex", Value(10u));
            newObject.SetMember("prevSubFilter", Value(13u));
            break;
        case 11:
            newObject.SetMember("text", Value("$HighestRatedThisWeek"));
            newObject.SetMember("subFilterIndex", Value(11u));
            break;
        case 12:
            newObject.SetMember("text", Value("$HighestRatedThisMonth"));
            newObject.SetMember("subFilterIndex", Value(12u));
            break;
        case 13:
            newObject.SetMember("text", Value("$HighestRatedAllTime"));
            newObject.SetMember("subFilterIndex", Value(13u));
            newObject.SetMember("nextSubFilter", Value(10u));
            break;
        case 14:
            newObject.SetMember("text", Value("$MostFavoritedToday"));
            newObject.SetMember("subFilterIndex", Value(14u));
            newObject.SetMember("prevSubFilter", Value(17u));
            break;
        case 15:
            newObject.SetMember("text", Value("$MostFavoritedThisWeek"));
            newObject.SetMember("subFilterIndex", Value(15u));
            break;
        case 16:
            newObject.SetMember("text", Value("$MostFavoritedThisMonth"));
            newObject.SetMember("subFilterIndex", Value(16u));
            break;
        case 17:
            newObject.SetMember("text", Value("$MostFavoritedAllTime"));
            newObject.SetMember("subFilterIndex", Value(17u));
            newObject.SetMember("nextSubFilter", Value(14u));
            break;
        case 18:
            newObject.SetMember("text", Value("$Latest"));
            break;
        }
        switch (i) {
        case 9:
        case 13:
        case 17:
            newObject.SetMember("filterString", Value("$TimeFilterAll"));
            newObject.SetMember("isSelectedFilter", Value(false));
            break;
        case 8:
        case 12:
        case 16:
            newObject.SetMember("filterString", Value("$TimeFilterMonth"));
            newObject.SetMember("isSelectedFilter", Value(false));
            break;
        case 7:
        case 11:
        case 15:
            newObject.SetMember("filterString", Value("$TimeFilterWeek"));
            newObject.SetMember("isSelectedFilter", Value(false));
            break;
        case 6:
        case 10:
        case 14:
            newObject.SetMember("filterString", Value("$TimeFilterToday"));
            newObject.SetMember("isSelectedFilter", Value(true));
            break;
        }
        Scaleform_GFx_Movie_CreateArray(ModManager_ManagerObj.GetMovie(), &newArray);
        newObject.SetMember("entries", newArray);
        ModManager_ModsCategoryArray.PushBack(newObject);
    }

    StringArray modCategories;
    if (BSPlatform_BSBethesdaPlatform_GetCategoriesList(BSTSingletonSDMBase_pinstanceS_256, modCategories, true) == BSPlatform::kBNetResult_OK) {
        for (BSStringT<char>& category : modCategories) {
            Scaleform_GFx_Movie_CreateObject(ModManager_ManagerObj.GetMovie(), &newObject, 0, 0, 0);
            UIUtils_CreateManagedString(*ModManager_ManagerObj.GetMovie(), &newString, category.c_str());
            newObject.SetMember("text", newString);
            Scaleform_GFx_Movie_CreateArray(ModManager_ManagerObj.GetMovie(), &newArray);
            newObject.SetMember("entries", newArray);
            newObject.SetMember("loaded", Value(false));
            ModManager_ModsCategoryArray.PushBack(newObject);
        }
    }

    unsigned __int64 requestId = BSPlatform_BSBethesdaPlatform_GetBlacklistAsync(BSTSingletonSDMBase_pinstanceS_256, StringListCallback(&ModManager_GetBlacklistCallbackFn));
    if (requestId != static_cast<unsigned __int64>(-1))
        AddAsyncRequest_NoCreate(new AsyncModRequest(requestId, 0x17, 0x145));
    ModManager_RefreshDownloadedModsInfo();
    for (uint32_t i = 0; !minimalMode.GetBool() && i < 19; ++i)
        ModManager_StartCategoryRefresh(i);
    ModManager_ModDataInitState = 1;
}
}   // namespace ns_ModManager_PopulateModData

// @f4 0x140b67650
#pragma push_macro("SF_INLINE")
namespace ns_ModManager_PopulateLibraryPluginList {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Instance_cbuffer;
    }

    // MemoryManager::Allocate  src: PC_PDB_2019 (bound name)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    // MemoryManager::Deallocate  // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* instance, unsigned int* state);

    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager MemoryManager_Instance_cbuffer;
    static unsigned int MemoryManager_Instance_uiinitFence;
};

// Scaleform's own inline marker (Kernel/SF_Types.h: __forceinline under MSVC).  src: modding community (Scaleform SDK)
#define SF_INLINE __forceinline

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_UInt = 4,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        unsigned int UIValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool GetElement(void* data, unsigned int index, Value* value) const;
        unsigned int GetArraySize(void* data) const;
        bool RemoveElements(void* data, unsigned int index, int count);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    Value& operator=(const Value& src)
    {
        if (this != &src) {
            if (IsManagedValue()) {
                ReleaseManagedValue();
            }
            Type = src.Type;
            mValue = src.mValue;
            DataAux = src.DataAux;
            if (src.IsManagedValue()) {
                AcquireManagedValue(src);
            }
        }
        return *this;
    }
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsBool() const { return GetType() == VT_Boolean; }
    bool IsString() const { return GetType() == VT_String; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool GetBool() const { return mValue.BValue; }
    SF_INLINE const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    bool GetElement(unsigned int index, Value* value) const
    {
        return pObjectInterface->GetElement(mValue.pData, index, value);
    }
    unsigned int GetArraySize() const { return pObjectInterface->GetArraySize(mValue.pData); }
    bool RemoveElements(unsigned int index, int count = -1)
    {
        return pObjectInterface->RemoveElements(mValue.pData, index, count);
    }
    bool RemoveElement(unsigned int index) { return RemoveElements(index, 1); }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

}  // namespace GFx
}  // namespace Scaleform

// A string kept in a fixed buffer of 260 characters: BSStringT<char,260,FixedLengthMemoryManagementPol> in the
// game's source (src: PC_PDB_2019), named here as the shared symbol map binds it.  src: modding community (Buffout 4
// PDB); layout src: reasoned (the string pointer and its lengths after the buffer)
class FixedStringBuffer260 {
public:
    FixedStringBuffer260() : pString(0), sLen(0), sMaxLen(0) {}
    const char* GetString() const { return pString ? pString : ""; }
    char buffer[260];
    char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};
// BSStringT<char,260,FixedLengthMemoryManagementPol>::SPrintF (src: PC_PDB_2019 0x140046b70) and BSsprintf
// (src: PC_PDB_2019 0x1400431d0), under the names the shared symbol map binds.  src: modding community (Buffout 4 PDB)
int FormatFixedString260(FixedStringBuffer260* buffer, const char* format, ...);
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

// The game's data folders.  src: PC_PDB_2019 (class name); layout src: reasoned (the root folder's text)
class BSGameDataSystemUtility {
public:
    // src: PC_PDB_2019 (bound name)
    static BSGameDataSystemUtility& QInstance();
    uint8_t pad000[0x44c];
    char rootPath[260];   // +44C
};

namespace BSSystemFile {
    // The result of a file system call.  src: PC_PDB_2019 (enum name)
    enum ErrorCode {
        kErrorNone = 0,
    };
}

// A folder being read.  src: PC_PDB_2019 (class name); layout src: reasoned (the find data at +110, the state at
// +254)
class BSSystemDir {
public:
    // src: PC_PDB_2019 (bound names)
    ~BSSystemDir();
    BSSystemFile::ErrorCode NextEntry(bool& done);
    uint8_t pad000[0x110];
    unsigned int fileAttributes;   // +110
    uint8_t pad114[0x28];
    char fileName[260];            // +13C
    uint8_t pad240[0x14];
    BSSystemFile::ErrorCode state; // +254
};
// The files of a folder.  src: modding community (Buffout 4 PDB: the name the shared symbol map binds for the
// BSSystemDir constructor, src: PC_PDB_2019 0x141b56a10)
class FileList : public BSSystemDir {
public:
    FileList(const char* path);
};

// What a visitor returns.  src: reasoned
enum VisitResult {
    kVisitStop = 0,
    kVisitContinue = 1,
};

// The menu's movie values.  src: reasoned
extern Scaleform::GFx::Value ModManager_ManagerObj;
extern Scaleform::GFx::Value ModManager_LibraryPluginArray;
// The second plugin folder's name.  src: reasoned
extern const char* sModsDownloadDirectory_uValue_str;

// The menu's two folder lambdas, written as classes named after their types (lambda types cannot be named); each
// calls its out-of-line body.  src: PC_PDB_2019 (class names)
struct _lambda_9a1c741bfada78049310d1077689a9ab_ {
    bool* captured;
    VisitResult operator()(const char* path) { return lambda_9a1c741b_operator_call(path); }
    // _lambda_9a1c741bfada78049310d1077689a9ab_::operator()  // src: PC_PDB_2019 0x140b6fb70
    VisitResult lambda_9a1c741b_operator_call(const char* path);
};
struct _lambda_aab07fd17b7a864ed4f41b5f1033cba3_ {
    char* captured;
    VisitResult operator()(const char* path) { return lambda_aab07fd1_operator_call(path); }
    // _lambda_aab07fd17b7a864ed4f41b5f1033cba3_::operator()  // src: PC_PDB_2019 0x140b70130
    VisitResult lambda_aab07fd1_operator_call(const char* path);
};

namespace ModManager {
    void PopulateLibraryPluginList();
}

// Fills the library list with the plugins of the data folder and the second plugin folder, then tells the movie.
// src: PC_PDB_2019 0x140b67650
void ModManager::PopulateLibraryPluginList()
{
    ModManager_LibraryPluginArray.RemoveElements(0);
    FixedStringBuffer260 folder;
    FormatFixedString260(&folder, "%sdata", BSGameDataSystemUtility::QInstance().rootPath);
    // Captured by the data folder lambda.  src: reasoned
    bool dataFlag;
    {
        _lambda_9a1c741bfada78049310d1077689a9ab_ dataVisitor = { &dataFlag };
        VisitResult result = kVisitContinue;
        const char* path = folder.GetString();
        FileList list(path);
        if (list.state == BSSystemFile::kErrorNone) {
        bool done = false;
        while (result == kVisitContinue && !done && list.state == BSSystemFile::kErrorNone) {
            if (list.NextEntry(done) == BSSystemFile::kErrorNone && !done && (list.fileAttributes & 0x2a0)) {
                char filePath[260];
                FormatTextBuffer(filePath, 260, "%s/%s", path, list.fileName);
                result = dataVisitor(filePath);
            }
        }
        }
    }
    char found[260] = {};
    const char* ccFolder = sModsDownloadDirectory_uValue_str;
    FormatFixedString260(&folder, "%s%s", BSGameDataSystemUtility::QInstance().rootPath, ccFolder);
    {
        _lambda_aab07fd17b7a864ed4f41b5f1033cba3_ ccVisitor = { found };
        VisitResult result = kVisitContinue;
        const char* path = folder.GetString();
        FileList list(path);
        if (list.state == BSSystemFile::kErrorNone) {
        bool done = false;
        while (result == kVisitContinue && !done && list.state == BSSystemFile::kErrorNone) {
            if (list.NextEntry(done) == BSSystemFile::kErrorNone && !done && (list.fileAttributes & 0x2a0)) {
                char filePath[260];
                FormatTextBuffer(filePath, 260, "%s/%s", path, list.fileName);
                result = ccVisitor(filePath);
            }
        }
        }
    }
    ModManager_ManagerObj.Invoke("onLibraryArrayChange", 0, 0, 0);
}
}   // namespace ns_ModManager_PopulateLibraryPluginList
#pragma pop_macro("SF_INLINE")

// @f4 0x140b678e0
#pragma push_macro("SF_INLINE")
namespace ns_ModManager_PopulateDetailedInfo {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Instance_cbuffer;
    }

    // MemoryManager::Allocate  src: PC_PDB_2019 (bound name)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    // MemoryManager::Deallocate  // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* instance, unsigned int* state);

    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager MemoryManager_Instance_cbuffer;
    static unsigned int MemoryManager_Instance_uiinitFence;
};

// Scaleform's own inline marker (Kernel/SF_Types.h: __forceinline under MSVC).  src: modding community (Scaleform SDK)
#define SF_INLINE __forceinline

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_UInt = 4,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        unsigned int UIValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool GetElement(void* data, unsigned int index, Value* value) const;
        unsigned int GetArraySize(void* data) const;
        bool RemoveElements(void* data, unsigned int index, int count);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    Value& operator=(const Value& src)
    {
        if (this != &src) {
            if (IsManagedValue()) {
                ReleaseManagedValue();
            }
            Type = src.Type;
            mValue = src.mValue;
            DataAux = src.DataAux;
            if (src.IsManagedValue()) {
                AcquireManagedValue(src);
            }
        }
        return *this;
    }
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsBool() const { return GetType() == VT_Boolean; }
    bool IsString() const { return GetType() == VT_String; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool GetBool() const { return mValue.BValue; }
    SF_INLINE const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    bool GetElement(unsigned int index, Value* value) const
    {
        return pObjectInterface->GetElement(mValue.pData, index, value);
    }
    unsigned int GetArraySize() const { return pObjectInterface->GetArraySize(mValue.pData); }
    bool RemoveElements(unsigned int index, int count = -1)
    {
        return pObjectInterface->RemoveElements(mValue.pData, index, count);
    }
    bool RemoveElement(unsigned int index) { return RemoveElements(index, 1); }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

}  // namespace GFx
}  // namespace Scaleform

// src: PC_PDB_2019 (bound name)
void* AllocateDefaultAlignedBytes(size_t size);

namespace BSPlatform {
    // The result of a Bethesda.net request.  src: PC_PDB_2019 (enum name)
    enum BNetResult {
        kResultPending = 0x145,
    };

    // A mod's details from Bethesda.net.  src: PC_PDB_2019 (class name); layout src: reasoned (0x160 bytes)
    class BSUserContent {
    public:
        // src: PC_PDB_2019 (bound name)
        BSUserContent();
        uint64_t pad00[0x2c];
    };

    // The Bethesda.net platform.  src: PC_PDB_2019 (class name)
    class BSBethesdaPlatform {
    public:
        // src: PC_PDB_2019 (bound name)
        uint64_t GetUGCAsync(const char* contentId, std::function<void (BNetResult, uint64_t, const BSUserContent&)> callback);
    };
}

// The platform singleton.  src: reasoned
extern BSPlatform::BSBethesdaPlatform* BSTSingletonSDMBase_pinstanceS_256;

// The mod manager menu's functions.  src: PC_PDB_2019 (namespace name)
namespace ModManager {
    // What a pending request was for.  src: PC_PDB_2019 (enum name)
    enum ASYNC_REQUEST_TYPE {
        kGetDetails = 0x11,
    };

    // A request waiting for Bethesda.net.  src: PC_PDB_2019 (struct name); layout src: reasoned
    struct AsyncModRequest {
        AsyncModRequest(ASYNC_REQUEST_TYPE type, uint64_t handle, const char* contentId)
            : handle(handle), type(type), result(BSPlatform::kResultPending), contentId(contentId)
        {
        }
        virtual ~AsyncModRequest();
        uint64_t handle;
        ASYNC_REQUEST_TYPE type;
        BSPlatform::BNetResult result;
        const char* contentId;
    };

    // A request that keeps a mod's details for its answer.  src: PC_PDB_2019 (struct name); layout src: reasoned
    struct GetDetailsRequest : AsyncModRequest {
        static void* operator new(size_t size) { return AllocateDefaultAlignedBytes(size); }
        static void operator delete(void* block);
        GetDetailsRequest(ASYNC_REQUEST_TYPE type, uint64_t handle, const char* contentId)
            : AsyncModRequest(type, handle, contentId)
        {
        }
        virtual ~GetDetailsRequest();
        BSPlatform::BSUserContent details;   // +20
    };

    // src: PC_PDB_2019 (bound names)
    void GetUGCCallbackFn(BSPlatform::BNetResult result, uint64_t handle, const BSPlatform::BSUserContent& content);
    void AddAsyncRequest_NoCreate(AsyncModRequest* request);
    void PopulateDetailedInfo(Scaleform::GFx::Value& arModEntry);
}

// Asks Bethesda.net for the details of the mod.  src: PC_PDB_2019 0x140b678e0
void ModManager::PopulateDetailedInfo(Scaleform::GFx::Value& arModEntry)
{
    Scaleform::GFx::Value contentId;
    if (arModEntry.GetMember("contentId", &contentId)) {
        const char* id = contentId.GetString();
        uint64_t handle = BSTSingletonSDMBase_pinstanceS_256->GetUGCAsync(contentId.GetString(), GetUGCCallbackFn);
        if (handle != (uint64_t)-1) {
            AddAsyncRequest_NoCreate(new GetDetailsRequest(kGetDetails, handle, id));
        }
    }
}
}   // namespace ns_ModManager_PopulateDetailedInfo
#pragma pop_macro("SF_INLINE")

// @f4 0x140b689c0
namespace ns_ModManager_SubscribeToMod {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Instance_cbuffer;
    }

    // MemoryManager::Allocate  src: PC_PDB_2019 (bound name)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    // MemoryManager::Deallocate  // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* instance, unsigned int* state);

    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager MemoryManager_Instance_cbuffer;
    static unsigned int MemoryManager_Instance_uiinitFence;
};

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsBool() const { return GetType() == VT_Boolean; }
    bool IsString() const { return GetType() == VT_String; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool GetBool() const { return mValue.BValue; }
    const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

}  // namespace GFx
}  // namespace Scaleform

namespace BSPlatform {
    // The result of a Bethesda.net request.  src: PC_PDB_2019 (enum name)
    enum BNetResult {};

    // The Bethesda.net platform.  src: PC_PDB_2019 (class name)
    class BSBethesdaPlatform {
    public:
        typedef std::function<void (BNetResult, uint64_t)> Callback;

        // src: PC_PDB_2019 (bound names)
        uint64_t SubscribeAsync(const char* contentId, Callback callback);
        uint64_t UnsubscribeAsync(const char* contentId, Callback callback);
        uint64_t FollowAsync(const char* contentId, Callback callback);
        uint64_t UnfollowAsync(const char* contentId, Callback callback);
    };
}

// The platform singleton.  src: reasoned
extern BSPlatform::BSBethesdaPlatform* BSTSingletonSDMBase_pinstanceS_256;

// The mod manager menu's functions.  src: PC_PDB_2019 (namespace name)
namespace ModManager {
    // What a pending request was for.  src: PC_PDB_2019 (enum name); values src: reasoned (the four requests)
    enum ASYNC_REQUEST_TYPE {
        kSubscribe = 5,
        kUnsubscribe = 6,
        kFollow = 7,
        kUnfollow = 8,
    };

    // A request waiting for Bethesda.net.  src: PC_PDB_2019 (struct name); layout src: reasoned (the stores)
    struct AsyncModRequest {
        static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
        static void operator delete(void* block) { MemoryManager::GetSingleton().Deallocate(block, false); }

        AsyncModRequest(uint64_t handle, ASYNC_REQUEST_TYPE type, uint32_t timeout, const char* contentId)
            : handle(handle), type(type), timeout(timeout), contentId(contentId)
        {
        }
        virtual ~AsyncModRequest();

        uint64_t handle;              // +08
        ASYNC_REQUEST_TYPE type;      // +10
        uint32_t timeout;             // +14
        const char* contentId;        // +18
    };

    // src: PC_PDB_2019 (bound names)
    void StandardBnetCallbackFn(BSPlatform::BNetResult result, uint64_t handle);
    void AddAsyncRequest_NoCreate(AsyncModRequest* request);

    void SubscribeToMod(Scaleform::GFx::Value& mod);
}

// Marks the mod as syncing and asks Bethesda.net to subscribe to it; the answer comes back as a request.
// src: PC_PDB_2019 0x140b689c0
void ModManager::SubscribeToMod(Scaleform::GFx::Value& mod)
{
    Scaleform::GFx::Value contentId;
    Scaleform::GFx::Value syncing;
    mod.GetMember("contentId", &contentId);
    mod.GetMember("subscribeSyncing", &syncing);
    if (contentId.IsString() && !(syncing.IsBool() && syncing.GetBool())) {
        mod.SetMember("subscribeSyncing", Scaleform::GFx::Value(true));
        const char* id = contentId.GetString();
        uint64_t handle = BSTSingletonSDMBase_pinstanceS_256->SubscribeAsync(contentId.GetString(),
                                                  BSPlatform::BSBethesdaPlatform::Callback(StandardBnetCallbackFn));
        if (handle != (uint64_t)-1) {
            AddAsyncRequest_NoCreate(new AsyncModRequest(handle, kSubscribe, 325, id));
        }
    }
}
}   // namespace ns_ModManager_SubscribeToMod

// @f4 0x140b68be0
namespace ns_ModManager_UnsubscribeFromMod {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Instance_cbuffer;
    }

    // MemoryManager::Allocate  src: PC_PDB_2019 (bound name)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    // MemoryManager::Deallocate  // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* instance, unsigned int* state);

    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager MemoryManager_Instance_cbuffer;
    static unsigned int MemoryManager_Instance_uiinitFence;
};

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsBool() const { return GetType() == VT_Boolean; }
    bool IsString() const { return GetType() == VT_String; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool GetBool() const { return mValue.BValue; }
    const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

}  // namespace GFx
}  // namespace Scaleform

namespace BSPlatform {
    // The result of a Bethesda.net request.  src: PC_PDB_2019 (enum name)
    enum BNetResult {};

    // The Bethesda.net platform.  src: PC_PDB_2019 (class name)
    class BSBethesdaPlatform {
    public:
        typedef std::function<void (BNetResult, uint64_t)> Callback;

        // src: PC_PDB_2019 (bound names)
        uint64_t SubscribeAsync(const char* contentId, Callback callback);
        uint64_t UnsubscribeAsync(const char* contentId, Callback callback);
        uint64_t FollowAsync(const char* contentId, Callback callback);
        uint64_t UnfollowAsync(const char* contentId, Callback callback);
    };
}

// The platform singleton.  src: reasoned
extern BSPlatform::BSBethesdaPlatform* BSTSingletonSDMBase_pinstanceS_256;

// The mod manager menu's functions.  src: PC_PDB_2019 (namespace name)
namespace ModManager {
    // What a pending request was for.  src: PC_PDB_2019 (enum name); values src: reasoned (the four requests)
    enum ASYNC_REQUEST_TYPE {
        kSubscribe = 5,
        kUnsubscribe = 6,
        kFollow = 7,
        kUnfollow = 8,
    };

    // A request waiting for Bethesda.net.  src: PC_PDB_2019 (struct name); layout src: reasoned (the stores)
    struct AsyncModRequest {
        static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
        static void operator delete(void* block) { MemoryManager::GetSingleton().Deallocate(block, false); }

        AsyncModRequest(uint64_t handle, ASYNC_REQUEST_TYPE type, uint32_t timeout, const char* contentId)
            : handle(handle), type(type), timeout(timeout), contentId(contentId)
        {
        }
        virtual ~AsyncModRequest();

        uint64_t handle;              // +08
        ASYNC_REQUEST_TYPE type;      // +10
        uint32_t timeout;             // +14
        const char* contentId;        // +18
    };

    // src: PC_PDB_2019 (bound names)
    void StandardBnetCallbackFn(BSPlatform::BNetResult result, uint64_t handle);
    void AddAsyncRequest_NoCreate(AsyncModRequest* request);

    void UnsubscribeFromMod(Scaleform::GFx::Value& mod);
}

// Marks the mod as syncing and asks Bethesda.net to unsubscribe from it; the answer comes back as a request.
// src: PC_PDB_2019 0x140b68be0
void ModManager::UnsubscribeFromMod(Scaleform::GFx::Value& mod)
{
    Scaleform::GFx::Value contentId;
    Scaleform::GFx::Value syncing;
    mod.GetMember("contentId", &contentId);
    mod.GetMember("subscribeSyncing", &syncing);
    if (contentId.IsString() && !(syncing.IsBool() && syncing.GetBool())) {
        mod.SetMember("subscribeSyncing", Scaleform::GFx::Value(true));
        const char* id = contentId.GetString();
        uint64_t handle = BSTSingletonSDMBase_pinstanceS_256->UnsubscribeAsync(contentId.GetString(),
                                                  BSPlatform::BSBethesdaPlatform::Callback(StandardBnetCallbackFn));
        if (handle != (uint64_t)-1) {
            AddAsyncRequest_NoCreate(new AsyncModRequest(handle, kUnsubscribe, 325, id));
        }
    }
}
}   // namespace ns_ModManager_UnsubscribeFromMod

// @f4 0x140b68e00
namespace ns_ModManager_FollowMod {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Instance_cbuffer;
    }

    // MemoryManager::Allocate  src: PC_PDB_2019 (bound name)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    // MemoryManager::Deallocate  // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* instance, unsigned int* state);

    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager MemoryManager_Instance_cbuffer;
    static unsigned int MemoryManager_Instance_uiinitFence;
};

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsBool() const { return GetType() == VT_Boolean; }
    bool IsString() const { return GetType() == VT_String; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool GetBool() const { return mValue.BValue; }
    const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

}  // namespace GFx
}  // namespace Scaleform

namespace BSPlatform {
    // The result of a Bethesda.net request.  src: PC_PDB_2019 (enum name)
    enum BNetResult {};

    // The Bethesda.net platform.  src: PC_PDB_2019 (class name)
    class BSBethesdaPlatform {
    public:
        typedef std::function<void (BNetResult, uint64_t)> Callback;

        // src: PC_PDB_2019 (bound names)
        uint64_t SubscribeAsync(const char* contentId, Callback callback);
        uint64_t UnsubscribeAsync(const char* contentId, Callback callback);
        uint64_t FollowAsync(const char* contentId, Callback callback);
        uint64_t UnfollowAsync(const char* contentId, Callback callback);
    };
}

// The platform singleton.  src: reasoned
extern BSPlatform::BSBethesdaPlatform* BSTSingletonSDMBase_pinstanceS_256;

// The mod manager menu's functions.  src: PC_PDB_2019 (namespace name)
namespace ModManager {
    // What a pending request was for.  src: PC_PDB_2019 (enum name); values src: reasoned (the four requests)
    enum ASYNC_REQUEST_TYPE {
        kSubscribe = 5,
        kUnsubscribe = 6,
        kFollow = 7,
        kUnfollow = 8,
    };

    // A request waiting for Bethesda.net.  src: PC_PDB_2019 (struct name); layout src: reasoned (the stores)
    struct AsyncModRequest {
        static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
        static void operator delete(void* block) { MemoryManager::GetSingleton().Deallocate(block, false); }

        AsyncModRequest(uint64_t handle, ASYNC_REQUEST_TYPE type, uint32_t timeout, const char* contentId)
            : handle(handle), type(type), timeout(timeout), contentId(contentId)
        {
        }
        virtual ~AsyncModRequest();

        uint64_t handle;              // +08
        ASYNC_REQUEST_TYPE type;      // +10
        uint32_t timeout;             // +14
        const char* contentId;        // +18
    };

    // src: PC_PDB_2019 (bound names)
    void StandardBnetCallbackFn(BSPlatform::BNetResult result, uint64_t handle);
    void AddAsyncRequest_NoCreate(AsyncModRequest* request);

    void FollowMod(Scaleform::GFx::Value& mod);
}

// Marks the mod as syncing and asks Bethesda.net to follow it; the answer comes back as a request.
// src: PC_PDB_2019 0x140b68e00
void ModManager::FollowMod(Scaleform::GFx::Value& mod)
{
    Scaleform::GFx::Value contentId;
    Scaleform::GFx::Value syncing;
    mod.GetMember("contentId", &contentId);
    mod.GetMember("followSyncing", &syncing);
    if (contentId.IsString() && !(syncing.IsBool() && syncing.GetBool())) {
        mod.SetMember("followSyncing", Scaleform::GFx::Value(true));
        const char* id = contentId.GetString();
        uint64_t handle = BSTSingletonSDMBase_pinstanceS_256->FollowAsync(contentId.GetString(),
                                                  BSPlatform::BSBethesdaPlatform::Callback(StandardBnetCallbackFn));
        if (handle != (uint64_t)-1) {
            AddAsyncRequest_NoCreate(new AsyncModRequest(handle, kFollow, 325, id));
        }
    }
}
}   // namespace ns_ModManager_FollowMod

// @f4 0x140b69020
namespace ns_ModManager_UnfollowMod {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Instance_cbuffer;
    }

    // MemoryManager::Allocate  src: PC_PDB_2019 (bound name)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    // MemoryManager::Deallocate  // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* instance, unsigned int* state);

    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager MemoryManager_Instance_cbuffer;
    static unsigned int MemoryManager_Instance_uiinitFence;
};

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsBool() const { return GetType() == VT_Boolean; }
    bool IsString() const { return GetType() == VT_String; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool GetBool() const { return mValue.BValue; }
    const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

}  // namespace GFx
}  // namespace Scaleform

namespace BSPlatform {
    // The result of a Bethesda.net request.  src: PC_PDB_2019 (enum name)
    enum BNetResult {};

    // The Bethesda.net platform.  src: PC_PDB_2019 (class name)
    class BSBethesdaPlatform {
    public:
        typedef std::function<void (BNetResult, uint64_t)> Callback;

        // src: PC_PDB_2019 (bound names)
        uint64_t SubscribeAsync(const char* contentId, Callback callback);
        uint64_t UnsubscribeAsync(const char* contentId, Callback callback);
        uint64_t FollowAsync(const char* contentId, Callback callback);
        uint64_t UnfollowAsync(const char* contentId, Callback callback);
    };
}

// The platform singleton.  src: reasoned
extern BSPlatform::BSBethesdaPlatform* BSTSingletonSDMBase_pinstanceS_256;

// The mod manager menu's functions.  src: PC_PDB_2019 (namespace name)
namespace ModManager {
    // What a pending request was for.  src: PC_PDB_2019 (enum name); values src: reasoned (the four requests)
    enum ASYNC_REQUEST_TYPE {
        kSubscribe = 5,
        kUnsubscribe = 6,
        kFollow = 7,
        kUnfollow = 8,
    };

    // A request waiting for Bethesda.net.  src: PC_PDB_2019 (struct name); layout src: reasoned (the stores)
    struct AsyncModRequest {
        static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
        static void operator delete(void* block) { MemoryManager::GetSingleton().Deallocate(block, false); }

        AsyncModRequest(uint64_t handle, ASYNC_REQUEST_TYPE type, uint32_t timeout, const char* contentId)
            : handle(handle), type(type), timeout(timeout), contentId(contentId)
        {
        }
        virtual ~AsyncModRequest();

        uint64_t handle;              // +08
        ASYNC_REQUEST_TYPE type;      // +10
        uint32_t timeout;             // +14
        const char* contentId;        // +18
    };

    // src: PC_PDB_2019 (bound names)
    void StandardBnetCallbackFn(BSPlatform::BNetResult result, uint64_t handle);
    void AddAsyncRequest_NoCreate(AsyncModRequest* request);

    void UnfollowMod(Scaleform::GFx::Value& mod);
}

// Marks the mod as syncing and asks Bethesda.net to unfollow it; the answer comes back as a request.
// src: PC_PDB_2019 0x140b69020
void ModManager::UnfollowMod(Scaleform::GFx::Value& mod)
{
    Scaleform::GFx::Value contentId;
    Scaleform::GFx::Value syncing;
    mod.GetMember("contentId", &contentId);
    mod.GetMember("followSyncing", &syncing);
    if (contentId.IsString() && !(syncing.IsBool() && syncing.GetBool())) {
        mod.SetMember("followSyncing", Scaleform::GFx::Value(true));
        const char* id = contentId.GetString();
        uint64_t handle = BSTSingletonSDMBase_pinstanceS_256->UnfollowAsync(contentId.GetString(),
                                                  BSPlatform::BSBethesdaPlatform::Callback(StandardBnetCallbackFn));
        if (handle != (uint64_t)-1) {
            AddAsyncRequest_NoCreate(new AsyncModRequest(handle, kUnfollow, 325, id));
        }
    }
}
}   // namespace ns_ModManager_UnfollowMod

// @f4 0x140b69240
#pragma push_macro("SF_INLINE")
namespace ns_ModManager_RateMod {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Instance_cbuffer;
    }

    // MemoryManager::Allocate  src: PC_PDB_2019 (bound name)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    // MemoryManager::Deallocate  // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* instance, unsigned int* state);

    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager MemoryManager_Instance_cbuffer;
    static unsigned int MemoryManager_Instance_uiinitFence;
};

// Scaleform's own inline marker (Kernel/SF_Types.h: __forceinline under MSVC).  src: modding community (Scaleform SDK)
#define SF_INLINE __forceinline

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_UInt = 4,
        VT_Number = 5,
        VT_String = 6,
        VT_Object = 8,
        VT_Array = 9,
        VT_DisplayObject = 10,
        VT_Closure = 11,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        unsigned int UIValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool GetElement(void* data, unsigned int index, Value* value) const;
        unsigned int GetArraySize(void* data) const;
        bool RemoveElements(void* data, unsigned int index, int count);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }
    Value(double v) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    Value& operator=(const Value& src)
    {
        if (this != &src) {
            if (IsManagedValue()) {
                ReleaseManagedValue();
            }
            Type = src.Type;
            mValue = src.mValue;
            DataAux = src.DataAux;
            if (src.IsManagedValue()) {
                AcquireManagedValue(src);
            }
        }
        return *this;
    }
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsBool() const { return GetType() == VT_Boolean; }
    bool IsString() const { return GetType() == VT_String; }
    bool IsUndefined() const { return GetType() == VT_Undefined; }
    bool IsUInt() const { return GetType() == VT_UInt; }
    bool IsArray() const { return GetType() == VT_Array; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsObject() const
    {
        return GetType() == VT_Object || GetType() == VT_Array || GetType() == VT_DisplayObject ||
               GetType() == VT_Closure;
    }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool GetBool() const { return mValue.BValue; }
    SF_INLINE const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    bool GetElement(unsigned int index, Value* value) const
    {
        return pObjectInterface->GetElement(mValue.pData, index, value);
    }
    unsigned int GetArraySize() const { return pObjectInterface->GetArraySize(mValue.pData); }
    bool RemoveElements(unsigned int index, int count = -1)
    {
        return pObjectInterface->RemoveElements(mValue.pData, index, count);
    }
    bool RemoveElement(unsigned int index) { return RemoveElements(index, 1); }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

}  // namespace GFx
}  // namespace Scaleform

// src: PC_PDB_2019 (bound name)
void* AllocateDefaultAlignedBytes(size_t size);

class DynamicMemoryManagementPol;
// The engine's string.  src: PC_PDB_2019 (class name and layout)
template <class C, int N, class Policy>
class BSStringT {
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
    C* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};
typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

namespace BSPlatform {
    // The result of a Bethesda.net request.  src: PC_PDB_2019 (enum name)
    enum BNetResult {
        kResultPending = 0x145,
    };

    // The Bethesda.net platform.  src: PC_PDB_2019 (class name)
    class BSBethesdaPlatform {
    public:
        typedef std::function<void (BNetResult, uint64_t)> Callback;
        // src: PC_PDB_2019 (bound name)
        uint64_t RateContentAsync(const char* contentId, int rating, Callback callback);
    };
}
// The platform singleton.  src: PC_PDB_2019 (BSPlatform::BSBethesdaPlatform* pinstanceS)
extern BSPlatform::BSBethesdaPlatform* BSTSingletonSDMBase_pinstanceS_256;

// The mod manager menu's functions.  src: PC_PDB_2019 (namespace name)
namespace ModManager {
    enum ASYNC_REQUEST_TYPE : unsigned int {
        kRateContent = 9,
        kDownloadMod = 11,
        kRequest14 = 14,
        kCategorySearch = 15,
        kRequest16 = 16,
        kRequest17 = 17,
        kRequest22 = 22,
        kRequest24 = 24,
    };

    // A request waiting for Bethesda.net.  src: PC_PDB_2019 (struct name); layout src: PC_PDB_2019
    struct AsyncModRequest {
        static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
        static void operator delete(void* block) { MemoryManager::GetSingleton().Deallocate(block, false); }
        AsyncModRequest(ASYNC_REQUEST_TYPE type, uint64_t handle, const char* contentId)
            : _ID(handle), _Type(type), _Result(BSPlatform::kResultPending), _AffectedContentID(contentId)
        {
        }
        virtual ~AsyncModRequest();
        uint64_t _ID;
        ASYNC_REQUEST_TYPE _Type;
        BSPlatform::BNetResult _Result;
        const char* _AffectedContentID;
    };

    // The requests that keep more for their answer.  src: PC_PDB_2019 (struct names); layouts src: reasoned (sizes
    // from the allocations)
    struct CategorySearchRequest : AsyncModRequest {
        static void* operator new(size_t size) { return AllocateDefaultAlignedBytes(size); }
        static void operator delete(void* block);
        // src: PC_PDB_2019 (bound name)
        CategorySearchRequest(ASYNC_REQUEST_TYPE type, uint64_t handle, const char* contentId);
        virtual ~CategorySearchRequest();
        uint64_t pad20[4];
    };
    struct GetDetailsRequest : AsyncModRequest {
        static void* operator new(size_t size) { return AllocateDefaultAlignedBytes(size); }
        static void operator delete(void* block);
        // The constructor, GetDetailsRequest::GetDetailsRequest (src: PC_PDB_2019 0x140b771f0); the shared symbol
        // map does not bind its decorated name, so it is declared under the address name.
        GetDetailsRequest* ModManager_GetDetailsRequest_ctor(ASYNC_REQUEST_TYPE type, uint64_t handle, const char* contentId);
        virtual ~GetDetailsRequest();
        uint64_t pad20[0x2c];
    };
    struct DownloadModRequest : AsyncModRequest {
        static void* operator new(size_t size) { return AllocateDefaultAlignedBytes(size); }
        static void operator delete(void* block);
        DownloadModRequest(ASYNC_REQUEST_TYPE type, uint64_t handle, const char* contentId)
            : AsyncModRequest(type, handle, contentId)
        {
        }
        virtual ~DownloadModRequest();
        BSString path;     // +20
    };
    struct GetIntRequest : AsyncModRequest {
        static void* operator new(size_t size) { return AllocateDefaultAlignedBytes(size); }
        static void operator delete(void* block);
        GetIntRequest(ASYNC_REQUEST_TYPE type, uint64_t handle, const char* contentId)
            : AsyncModRequest(type, handle, contentId)
        {
        }
        virtual ~GetIntRequest();
        int value;
    };
    struct SavedGFxValueRequest : AsyncModRequest {
        static void* operator new(size_t size) { return AllocateDefaultAlignedBytes(size); }
        static void operator delete(void* block);
        // src: PC_PDB_2019 (bound name)
        SavedGFxValueRequest(ASYNC_REQUEST_TYPE aType, uint64_t aID, Scaleform::GFx::Value value, const char* aAffectedContent);
        virtual ~SavedGFxValueRequest();
        Scaleform::GFx::Value _Value;   // +20
    };
    struct StringStringRequest : AsyncModRequest {
        static void* operator new(size_t size) { return AllocateDefaultAlignedBytes(size); }
        static void operator delete(void* block);
        StringStringRequest(ASYNC_REQUEST_TYPE type, uint64_t handle, const char* contentId)
            : AsyncModRequest(type, handle, contentId)
        {
        }
        virtual ~StringStringRequest();
        BSString first;    // +20
        BSString second;   // +30
    };

    // src: PC_PDB_2019 (bound names)
    void AddAsyncRequest_NoCreate(AsyncModRequest* apAddRequest);
    AsyncModRequest* AddAsyncRequest(ASYNC_REQUEST_TYPE aType, uint64_t aID, const char* aAffectedContent);
    void StandardBnetCallbackFn(BSPlatform::BNetResult aeResult, uint64_t aRequestID);
    void RateMod(Scaleform::GFx::Value& arModEntry, float aNewRating);
}

// ModManager::AddAsyncRequest (src: PC_PDB_2019 0x140b6e9c0), written out here so the compiler can inline it as the
// game's build did; marked inline so that this file defines only the function being matched.
// Makes the request object that fits the request type and adds it to the pending requests; null when Bethesda.net
// did not start the request.  src: PC_PDB_2019 0x140b6e9c0
inline ModManager::AsyncModRequest* ModManager::AddAsyncRequest(ASYNC_REQUEST_TYPE aType, uint64_t aID, const char* aAffectedContent)
{
    if (aID == (uint64_t)-1) {
        return 0;
    }
    AsyncModRequest* request;
    switch (aType) {
    case kDownloadMod:
        request = new DownloadModRequest(aType, aID, aAffectedContent);
        break;
    case kCategorySearch:
        request = new CategorySearchRequest(aType, aID, aAffectedContent);
        break;
    case kRequest16:
    case kRequest17:
        {
            void* memory = GetDetailsRequest::operator new(sizeof(GetDetailsRequest));
            request = memory ? static_cast<GetDetailsRequest*>(memory)->ModManager_GetDetailsRequest_ctor(aType, aID, aAffectedContent) : 0;
        }
        break;
    case kRequest14:
        request = new SavedGFxValueRequest(aType, aID, Scaleform::GFx::Value(aAffectedContent), 0);
        break;
    case kRequest22:
        request = new GetIntRequest(aType, aID, aAffectedContent);
        break;
    case kRequest24:
        request = new StringStringRequest(aType, aID, aAffectedContent);
        break;
    default:
        request = new AsyncModRequest(aType, aID, aAffectedContent);
        break;
    }
    AddAsyncRequest_NoCreate(request);
    return request;
}

// Sends the user's rating of a downloaded mod they did not write, rounded to a whole number, and shows it on the
// entry until Bethesda.net answers.  src: PC_PDB_2019 0x140b69240
void ModManager::RateMod(Scaleform::GFx::Value& arModEntry, float aNewRating)
{
    Scaleform::GFx::Value contentId;
    Scaleform::GFx::Value authored;
    Scaleform::GFx::Value downloaded;
    arModEntry.GetMember("contentId", &contentId);
    arModEntry.GetMember("authored", &authored);
    arModEntry.GetMember("downloaded", &downloaded);
    if (contentId.IsString() && (!authored.IsBool() || !authored.GetBool()) && downloaded.IsBool() &&
        downloaded.GetBool()) {
        arModEntry.SetMember("tempRating", Scaleform::GFx::Value((double)aNewRating));
        AddAsyncRequest(kRateContent,
            BSTSingletonSDMBase_pinstanceS_256->RateContentAsync(contentId.GetString(),
                (int)(float)((int)aNewRating + (aNewRating - (float)(int)aNewRating >= 0.5f ? 1 : 0)), StandardBnetCallbackFn),
            contentId.GetString());
    }
}
}   // namespace ns_ModManager_RateMod
#pragma pop_macro("SF_INLINE")

// @f4 0x140b69500
#pragma push_macro("SF_INLINE")
namespace ns_ModManager_ReportMod {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Instance_cbuffer;
    }

    // MemoryManager::Allocate  src: PC_PDB_2019 (bound name)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    // MemoryManager::Deallocate  // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* instance, unsigned int* state);

    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager MemoryManager_Instance_cbuffer;
    static unsigned int MemoryManager_Instance_uiinitFence;
};

// Scaleform's own inline marker (Kernel/SF_Types.h: __forceinline under MSVC).  src: modding community (Scaleform SDK)
#define SF_INLINE __forceinline

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_UInt = 4,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        unsigned int UIValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool GetElement(void* data, unsigned int index, Value* value) const;
        unsigned int GetArraySize(void* data) const;
        bool RemoveElements(void* data, unsigned int index, int count);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    Value& operator=(const Value& src)
    {
        if (this != &src) {
            if (IsManagedValue()) {
                ReleaseManagedValue();
            }
            Type = src.Type;
            mValue = src.mValue;
            DataAux = src.DataAux;
            if (src.IsManagedValue()) {
                AcquireManagedValue(src);
            }
        }
        return *this;
    }
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsBool() const { return GetType() == VT_Boolean; }
    bool IsString() const { return GetType() == VT_String; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool GetBool() const { return mValue.BValue; }
    SF_INLINE const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    bool GetElement(unsigned int index, Value* value) const
    {
        return pObjectInterface->GetElement(mValue.pData, index, value);
    }
    unsigned int GetArraySize() const { return pObjectInterface->GetArraySize(mValue.pData); }
    bool RemoveElements(unsigned int index, int count = -1)
    {
        return pObjectInterface->RemoveElements(mValue.pData, index, count);
    }
    bool RemoveElement(unsigned int index) { return RemoveElements(index, 1); }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

}  // namespace GFx
}  // namespace Scaleform

// A receiver of a message box's answer.  src: PC_PDB_2019 (class name)
class IMessageBoxCallback {
public:
    virtual ~IMessageBoxCallback();
};

// How a message box warns.  src: PC_PDB_2019 (enum name)
enum WARNING_TYPES {
    kWarning_ModManager = 0x14,
};

// Shows the game's message boxes.  src: PC_PDB_2019 (class name)
class MessageMenuManager {
public:
    // src: PC_PDB_2019 (bound name)
    void CreateYesNoMessage(const char* title, const char* body, IMessageBoxCallback* callback, WARNING_TYPES type,
                            bool flag1, bool flag2);
};

// The message box singleton.  src: reasoned
extern MessageMenuManager* BSTSingletonSDMBase_pinstanceS_39;

// The mod manager menu's functions.  src: PC_PDB_2019 (namespace name)
namespace ModManager {
    // Reports the mod when the user answers yes.  src: PC_PDB_2019 (class name); layout src: reasoned (0x30 bytes)
    class ReportMod_ConfirmCallback : public IMessageBoxCallback {
    public:
        static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
        static void operator delete(void* block) { MemoryManager::GetSingleton().Deallocate(block, false); }
        // src: PC_PDB_2019 (bound name)
        ReportMod_ConfirmCallback(Scaleform::GFx::Value& mod);
        uint8_t pad08[0x28];
    };

    // src: PC_PDB_2019 (bound name)
    void ReportMod(Scaleform::GFx::Value& arModEntry);
}

// Asks the user to confirm reporting the mod, unless a report is already being sent.  src: PC_PDB_2019 0x140b69500
void ModManager::ReportMod(Scaleform::GFx::Value& arModEntry)
{
    Scaleform::GFx::Value contentId;
    Scaleform::GFx::Value reportSyncing;
    arModEntry.GetMember("contentId", &contentId);
    arModEntry.GetMember("reportSyncing", &reportSyncing);
    if (contentId.IsString() && !(reportSyncing.IsBool() && reportSyncing.GetBool())) {
        BSTSingletonSDMBase_pinstanceS_39->CreateYesNoMessage("", "$ReportMod_Confirm", new ReportMod_ConfirmCallback(arModEntry),
                                          kWarning_ModManager, true, false);
    }
}
}   // namespace ns_ModManager_ReportMod
#pragma pop_macro("SF_INLINE")

// @f4 0x140b698d0
namespace ns_ModManager_StartModDownload {
struct Movie;
struct MovieValue;
struct ObjectInterface { void* methods; Movie* movie; };
bool Scaleform_GFx_Value_ObjectInterface_GetMember(ObjectInterface*, void*, const char*, MovieValue*, bool);
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(ObjectInterface*, MovieValue*, void*);

struct MovieValue {
    ObjectInterface* objectInterface;
    enum ValueType { Undefined, Int = 3, StringType = 6, Boolean = 2, UInt = 4, Number = 5, DisplayObject = 10, Mask = 0x8f };
    ValueType type;
    union {
        bool boolean;
        uint32_t integer;
        int32_t signedInteger;
        double number;
        const char* string;
        const char** managedString;
        void* object;
    } data;
    void* movieState;

    MovieValue() : objectInterface(0), type(Undefined) {}
    bool IsManaged() const { return (static_cast<uint8_t>(static_cast<uint32_t>(type) >> 6) & 1) != 0; }
    ValueType Type() const { return static_cast<ValueType>(type & Mask); }
    const char* String() const { return IsManaged() ? *data.managedString : data.string; }
    bool Get(const char* member, MovieValue& result) const {
        return Scaleform_GFx_Value_ObjectInterface_GetMember(objectInterface, data.object, member, &result, (type & Mask) == DisplayObject);
    }
    void Clear() {
        if (IsManaged()) {
            Scaleform_GFx_Value_ObjectInterface_ObjectRelease(objectInterface, this, data.object);
            objectInterface = 0;
        }
        type = Undefined;
    }
};

class FixedStringBuffer260 {
public:
    char inlineBuffer[260];
    char* text;
    uint32_t length;
    FixedStringBuffer260() : text(0), length(0) {}
    const char* Get() const { return text ? text : ""; }
};
int FormatFixedString260(FixedStringBuffer260*, const char*, ...);
namespace BSPlatform { enum BNetResult : int; }
typedef std::function<void(BSPlatform::BNetResult, uint64_t, const char*)> DownloadCallback;
void ModManager_DownloadCallbackFn(BSPlatform::BNetResult, uint64_t, const char*);
struct ModService;
extern ModService* BSTSingletonSDMBase_pinstanceS_256;
extern const char* ModManager_strCKMDownloadFolder;
uint64_t BSPlatform_BSBethesdaPlatform_DownloadBinaryDataAsync(ModService*, const char*, int32_t, int32_t, const char*, uint64_t, DownloadCallback);
void ModManager_AddAsyncRequest(uint32_t, uint64_t, const char*);
void ModManager_SubscribeToMod(MovieValue*);

void ModManager_StartModDownload(MovieValue* mod) {
    MovieValue subscribed, syncing, progress;
    mod->Get("subscribed", subscribed);
    mod->Get("subscribeSyncing", syncing);
    mod->Get("downloadProgress", progress);
    if (!(syncing.Type() == MovieValue::Boolean && syncing.data.boolean) && progress.Type() != MovieValue::UInt) {
        if (subscribed.Type() == MovieValue::Boolean && subscribed.data.boolean) {
            MovieValue content, project, branch, upper, lower;
            mod->Get("contentId", content);
            mod->Get("projectId", project);
            mod->Get("branchId", branch);
            mod->Get("fileSizeUpper", upper);
            mod->Get("fileSizeLower", lower);
            uint64_t size = (static_cast<uint64_t>(upper.data.integer) << 32) | lower.data.integer;
            if (content.Type() == MovieValue::StringType &&
                project.Type() == MovieValue::Int && project.data.signedInteger > -1 &&
                branch.Type() == MovieValue::Int && branch.data.signedInteger > -1 && size) {
                FixedStringBuffer260 filename;
                FormatFixedString260(&filename, "%s%s-%d.ckm", ModManager_strCKMDownloadFolder ? ModManager_strCKMDownloadFolder : "", content.String(), branch.data.signedInteger);
                ModManager_AddAsyncRequest(11, BSPlatform_BSBethesdaPlatform_DownloadBinaryDataAsync(BSTSingletonSDMBase_pinstanceS_256, content.String(), project.data.signedInteger,
                    branch.data.signedInteger, filename.Get(), size, ModManager_DownloadCallbackFn), content.String());
            }
            lower.Clear();
            upper.Clear();
            branch.Clear();
            project.Clear();
            content.Clear();
        } else {
            ModManager_SubscribeToMod(mod);
        }
    }
    progress.Clear();
    syncing.Clear();
    subscribed.Clear();
}
}   // namespace ns_ModManager_StartModDownload

// @f4 0x140b69d40
#pragma push_macro("SF_INLINE")
namespace ns_ModManager_UpdateMod {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Instance_cbuffer;
    }

    // MemoryManager::Allocate  src: PC_PDB_2019 (bound name)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    // MemoryManager::Deallocate  // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* instance, unsigned int* state);

    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager MemoryManager_Instance_cbuffer;
    static unsigned int MemoryManager_Instance_uiinitFence;
};

// Scaleform's own inline marker (Kernel/SF_Types.h: __forceinline under MSVC).  src: modding community (Scaleform SDK)
#define SF_INLINE __forceinline

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_UInt = 4,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        unsigned int UIValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool GetElement(void* data, unsigned int index, Value* value) const;
        unsigned int GetArraySize(void* data) const;
        bool RemoveElements(void* data, unsigned int index, int count);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    Value& operator=(const Value& src)
    {
        if (this != &src) {
            if (IsManagedValue()) {
                ReleaseManagedValue();
            }
            Type = src.Type;
            mValue = src.mValue;
            DataAux = src.DataAux;
            if (src.IsManagedValue()) {
                AcquireManagedValue(src);
            }
        }
        return *this;
    }
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsBool() const { return GetType() == VT_Boolean; }
    bool IsString() const { return GetType() == VT_String; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool GetBool() const { return mValue.BValue; }
    SF_INLINE const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    bool GetElement(unsigned int index, Value* value) const
    {
        return pObjectInterface->GetElement(mValue.pData, index, value);
    }
    unsigned int GetArraySize() const { return pObjectInterface->GetArraySize(mValue.pData); }
    bool RemoveElements(unsigned int index, int count = -1)
    {
        return pObjectInterface->RemoveElements(mValue.pData, index, count);
    }
    bool RemoveElement(unsigned int index) { return RemoveElements(index, 1); }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

}  // namespace GFx
}  // namespace Scaleform

// The engine's ref-counted string handle.  src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    // src: PC_PDB_2019 (bound names)
    BSFixedString();
    ~BSFixedString();
    const char* QString() const;
    void* data;
};

// The game's file functions.  src: PC_PDB_2019 (class name)
class BSSystemFile {
public:
    // The result of a file call.  src: PC_PDB_2019 (enum name)
    enum ErrorCode {};
    // src: PC_PDB_2019 (bound name)
    static ErrorCode DeleteFileA(const char* path);
};

// The plugin files of downloaded mods.  src: PC_PDB_2019 (namespace name)
namespace ModManagerPluginUtility {
    // src: PC_PDB_2019 (bound names)
    void GetManifestFilepath(Scaleform::GFx::Value& mod, BSFixedString& path);
    void DeleteFilesUsingManifest(const char* path);
}

// The mod manager menu's functions.  src: PC_PDB_2019 (namespace name)
namespace ModManager {
    // src: PC_PDB_2019 (bound names)
    void SetLoadedPlugins(bool flag);
    void StartModDownload(Scaleform::GFx::Value& mod);
    void RemoveFromNeedsUpdateCategory(Scaleform::GFx::Value& mod);
    void UpdateMod(Scaleform::GFx::Value& arModEntry);
}

// Deletes the mod's installed files and downloads it again; a mod that was not installed is marked to stay
// disabled after the update.  src: PC_PDB_2019 0x140b69d40
void ModManager::UpdateMod(Scaleform::GFx::Value& arModEntry)
{
    Scaleform::GFx::Value installed;
    if (!arModEntry.GetMember("installed", &installed) || !installed.IsBool() || !installed.GetBool()) {
        arModEntry.SetMember("update_wasDisabled", Scaleform::GFx::Value(true));
    }
    BSFixedString manifestPath;
    ModManagerPluginUtility::GetManifestFilepath(arModEntry, manifestPath);
    ModManagerPluginUtility::DeleteFilesUsingManifest(manifestPath.QString());
    BSSystemFile::DeleteFileA(manifestPath.QString());
    SetLoadedPlugins(true);
    Scaleform::GFx::Value localVersion;
    arModEntry.SetMember("localVersion", localVersion);
    StartModDownload(arModEntry);
    RemoveFromNeedsUpdateCategory(arModEntry);
}
}   // namespace ns_ModManager_UpdateMod
#pragma pop_macro("SF_INLINE")

// @f4 0x140b6a3e0
#pragma push_macro("SF_INLINE")
namespace ns_ModManager_UninstallMod_NoUpdate {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Instance_cbuffer;
    }

    // MemoryManager::Allocate  src: PC_PDB_2019 (bound name)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    // MemoryManager::Deallocate  // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* instance, unsigned int* state);

    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager MemoryManager_Instance_cbuffer;
    static unsigned int MemoryManager_Instance_uiinitFence;
};

// Scaleform's own inline marker (Kernel/SF_Types.h: __forceinline under MSVC).  src: modding community (Scaleform SDK)
#define SF_INLINE __forceinline

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_UInt = 4,
        VT_String = 6,
        VT_Object = 8,
        VT_Array = 9,
        VT_DisplayObject = 10,
        VT_Closure = 11,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        unsigned int UIValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool GetElement(void* data, unsigned int index, Value* value) const;
        unsigned int GetArraySize(void* data) const;
        bool RemoveElements(void* data, unsigned int index, int count);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    Value& operator=(const Value& src)
    {
        if (this != &src) {
            if (IsManagedValue()) {
                ReleaseManagedValue();
            }
            Type = src.Type;
            mValue = src.mValue;
            DataAux = src.DataAux;
            if (src.IsManagedValue()) {
                AcquireManagedValue(src);
            }
        }
        return *this;
    }
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsBool() const { return GetType() == VT_Boolean; }
    bool IsString() const { return GetType() == VT_String; }
    bool IsArray() const { return GetType() == VT_Array; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsObject() const
    {
        return GetType() == VT_Object || GetType() == VT_Array || GetType() == VT_DisplayObject ||
               GetType() == VT_Closure;
    }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool GetBool() const { return mValue.BValue; }
    SF_INLINE const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    bool GetElement(unsigned int index, Value* value) const
    {
        return pObjectInterface->GetElement(mValue.pData, index, value);
    }
    unsigned int GetArraySize() const { return pObjectInterface->GetArraySize(mValue.pData); }
    bool RemoveElements(unsigned int index, int count = -1)
    {
        return pObjectInterface->RemoveElements(mValue.pData, index, count);
    }
    bool RemoveElement(unsigned int index) { return RemoveElements(index, 1); }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

}  // namespace GFx
}  // namespace Scaleform

// The engine's ref-counted string handle.  src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    // src: PC_PDB_2019 (bound names)
    BSFixedString();
    ~BSFixedString();
    const char* QString() const;
    void* data;
};

// A file opened from the system.  src: PC_PDB_2019 (class name); layout src: reasoned (the size of the local, which
// ends at the saved registers)
class BSSystemFileStorage {
public:
    // src: PC_PDB_2019 (bound names)
    BSSystemFileStorage(const char* path, unsigned int accessMode, unsigned int openMode);
    virtual ~BSSystemFileStorage();
    bool IsGood() const;
    uint8_t pad08[0x38];
};

class ScrapHeap;
// A BSTArray block taken from a scrap heap.  src: PC_PDB_2019 (class name and layout)
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : heap(0), data(0), capacity(0) {}
    // BSScrapArrayAllocator::Deallocate  // src: modding community (Buffout 4 PDB)
    void Deallocate();
    ScrapHeap* heap;
    void* data;
    uint32_t capacity;
};

// BSTArrayBase::BSTArrayBase and BSTArrayBase::~BSTArrayBase, called by placeholder as BSTArray.h says.
// src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase& array);
void BSTArrayBase_dtor(BSTArrayBase* array);

template <class T>
class BSTArrayIterator {
public:
    BSTArrayIterator(T* item) : current(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : current(other.current) {}
    ~BSTArrayIterator() {}
    T& operator*() const { return *current; }
    T* operator->() const { return current; }
    BSTArrayIterator& operator++()
    {
        ++current;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return current != other.current; }
    T* current;
};

// A BSTArray on a scrap heap.  src: PC_PDB_2019 (class name)
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;
    BSScrapArray() { BSTArrayBase_ctor(*this); }
    ~BSScrapArray()
    {
        if (data) {
            T* item = static_cast<T*>(data);
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                item[i].~T();
            }
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
    iterator begin()
    {
        T* item = static_cast<T*>(data);
        if (!size) {
            item = 0;
        }
        return iterator(item);
    }
    iterator end()
    {
        T* item;
        if (!size) {
            item = 0;
        } else {
            item = static_cast<T*>(data) + size;
        }
        return iterator(item);
    }
};

// A plugin file.  src: PC_PDB_2019 (class name)
class TESFile {
public:
    // src: PC_PDB_2019 (bound name)
    void SetChecked(bool checked);
};
// The game's loaded data.  src: PC_PDB_2019 (class name)
class TESDataHandler {
public:
    // src: PC_PDB_2019 (bound name)
    TESFile* GetListFile(const char* name);
};
// The data handler.  src: PC_PDB_2019 (TESDataHandler* pinstanceS)
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_17;

// The mod manager's plugin helpers.  src: PC_PDB_2019 (namespace name)
namespace ModManagerPluginUtility {
    // src: PC_PDB_2019 (bound names)
    void GetManifestFilepath(Scaleform::GFx::Value& entry, BSFixedString& path);
    void GetPluginFilesFromManifest(const BSSystemFileStorage& manifest, BSScrapArray<BSFixedString>& plugins);
}

// The mod manager menu's functions.  src: PC_PDB_2019 (namespace name)
namespace ModManager {
    // src: PC_PDB_2019 (bound name)
    void UninstallMod_NoUpdate(Scaleform::GFx::Value& arModEntry);
}

// Unchecks the plugins the mod's manifest lists and marks the mod for uninstall, without refreshing the menu.
// src: PC_PDB_2019 0x140b6a3e0
void ModManager::UninstallMod_NoUpdate(Scaleform::GFx::Value& arModEntry)
{
    BSFixedString manifestPath;
    ModManagerPluginUtility::GetManifestFilepath(arModEntry, manifestPath);
    BSSystemFileStorage manifest(manifestPath.QString(), 0, 0);
    if (manifest.IsGood()) {
        BSScrapArray<BSFixedString> plugins;
        ModManagerPluginUtility::GetPluginFilesFromManifest(manifest, plugins);
        for (BSScrapArray<BSFixedString>::iterator it = plugins.begin(); it != plugins.end(); ++it) {
            TESFile* file = BSTSingletonSDMBase_pinstanceS_17->GetListFile(it->QString());
            if (file) {
                file->SetChecked(false);
            }
        }
        Scaleform::GFx::Value notQueued;
        arModEntry.SetMember("installQueued", notQueued);
        arModEntry.SetMember("uninstallQueued", Scaleform::GFx::Value(true));
    }
}
}   // namespace ns_ModManager_UninstallMod_NoUpdate
#pragma pop_macro("SF_INLINE")

// @f4 0x140b6a5e0
#pragma push_macro("SF_INLINE")
namespace ns_ModManager_InstallMod_NonBNet {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Instance_cbuffer;
    }

    // MemoryManager::Allocate  src: PC_PDB_2019 (bound name)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    // MemoryManager::Deallocate  // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* instance, unsigned int* state);

    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager MemoryManager_Instance_cbuffer;
    static unsigned int MemoryManager_Instance_uiinitFence;
};

// Scaleform's own inline marker (Kernel/SF_Types.h: __forceinline under MSVC).  src: modding community (Scaleform SDK)
#define SF_INLINE __forceinline

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_UInt = 4,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        unsigned int UIValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool GetElement(void* data, unsigned int index, Value* value) const;
        unsigned int GetArraySize(void* data) const;
        bool RemoveElements(void* data, unsigned int index, int count);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    Value& operator=(const Value& src)
    {
        if (this != &src) {
            if (IsManagedValue()) {
                ReleaseManagedValue();
            }
            Type = src.Type;
            mValue = src.mValue;
            DataAux = src.DataAux;
            if (src.IsManagedValue()) {
                AcquireManagedValue(src);
            }
        }
        return *this;
    }
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsBool() const { return GetType() == VT_Boolean; }
    bool IsString() const { return GetType() == VT_String; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool GetBool() const { return mValue.BValue; }
    SF_INLINE const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    bool GetElement(unsigned int index, Value* value) const
    {
        return pObjectInterface->GetElement(mValue.pData, index, value);
    }
    unsigned int GetArraySize() const { return pObjectInterface->GetArraySize(mValue.pData); }
    bool RemoveElements(unsigned int index, int count = -1)
    {
        return pObjectInterface->RemoveElements(mValue.pData, index, count);
    }
    bool RemoveElement(unsigned int index) { return RemoveElements(index, 1); }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

}  // namespace GFx
}  // namespace Scaleform

// A plugin file.  src: PC_PDB_2019 (class name)
class TESFile {
public:
    // src: PC_PDB_2019 (bound name)
    void SetChecked(bool checked);
};

// The game's forms and plugin files.  src: PC_PDB_2019 (class name)
class TESDataHandler {
public:
    // src: PC_PDB_2019 (bound name)
    TESFile* GetListFile(const char* name);
};

// The data handler singleton.  src: PC_PDB_2019 (data name)
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_17;

// The mod manager menu's functions.  src: PC_PDB_2019 (namespace name)
namespace ModManager {
    // src: PC_PDB_2019 (bound names)
    void SetLoadedPlugins(bool flag);
    void InstallMod_NonBNet(Scaleform::GFx::Value& arModEntry);
}

// Turns on a plugin that did not come from Bethesda.net.  src: PC_PDB_2019 0x140b6a5e0
void ModManager::InstallMod_NonBNet(Scaleform::GFx::Value& arModEntry)
{
    Scaleform::GFx::Value filename;
    arModEntry.GetMember("filename", &filename);
    TESFile* file = BSTSingletonSDMBase_pinstanceS_17->GetListFile(filename.GetString());
    if (file) {
        file->SetChecked(true);
    }
    SetLoadedPlugins(true);
}
}   // namespace ns_ModManager_InstallMod_NonBNet
#pragma pop_macro("SF_INLINE")

// @f4 0x140b6a9d0
#pragma push_macro("SF_INLINE")
namespace ns_ModManager_DeleteMod {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Instance_cbuffer;
    }

    // MemoryManager::Allocate  src: PC_PDB_2019 (bound name)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    // MemoryManager::Deallocate  // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* instance, unsigned int* state);

    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager MemoryManager_Instance_cbuffer;
    static unsigned int MemoryManager_Instance_uiinitFence;
};

// Scaleform's own inline marker (Kernel/SF_Types.h: __forceinline under MSVC).  src: modding community (Scaleform SDK)
#define SF_INLINE __forceinline

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_UInt = 4,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        unsigned int UIValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool GetElement(void* data, unsigned int index, Value* value) const;
        unsigned int GetArraySize(void* data) const;
        bool RemoveElements(void* data, unsigned int index, int count);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    Value& operator=(const Value& src)
    {
        if (this != &src) {
            if (IsManagedValue()) {
                ReleaseManagedValue();
            }
            Type = src.Type;
            mValue = src.mValue;
            DataAux = src.DataAux;
            if (src.IsManagedValue()) {
                AcquireManagedValue(src);
            }
        }
        return *this;
    }
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsBool() const { return GetType() == VT_Boolean; }
    bool IsString() const { return GetType() == VT_String; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool GetBool() const { return mValue.BValue; }
    SF_INLINE const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    bool GetElement(unsigned int index, Value* value) const
    {
        return pObjectInterface->GetElement(mValue.pData, index, value);
    }
    unsigned int GetArraySize() const { return pObjectInterface->GetArraySize(mValue.pData); }
    bool RemoveElements(unsigned int index, int count = -1)
    {
        return pObjectInterface->RemoveElements(mValue.pData, index, count);
    }
    bool RemoveElement(unsigned int index) { return RemoveElements(index, 1); }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

}  // namespace GFx
}  // namespace Scaleform


// A receiver of a message box's answer.  src: PC_PDB_2019 (class name)
class IMessageBoxCallback {
public:
    IMessageBoxCallback() : answer(0) {}
    virtual ~IMessageBoxCallback();
    // src: reasoned
    int answer;
};

// How a message box warns.  src: PC_PDB_2019 (enum name)
enum WARNING_TYPES {
    kWarning_ModManager = 0x14,
};

// Shows the game's message boxes.  src: PC_PDB_2019 (class name)
class MessageMenuManager {
public:
    // src: PC_PDB_2019 (bound name)
    void CreateYesNoMessage(const char* title, const char* body, IMessageBoxCallback* callback, WARNING_TYPES type,
                            bool flag1, bool flag2);
};

// The message box singleton.  src: reasoned
extern MessageMenuManager* BSTSingletonSDMBase_pinstanceS_39;

// The mod manager menu's functions.  src: PC_PDB_2019 (namespace name)
namespace ModManager {
    // Deletes the mod when the user answers yes.  src: PC_PDB_2019 (class name); layout src: reasoned
    // (0x30 bytes: the answer, then the mod's movie object)
    class DeleteMod_ConfirmCallback : public IMessageBoxCallback {
    public:
        static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
        static void operator delete(void* block) { MemoryManager::GetSingleton().Deallocate(block, false); }
        DeleteMod_ConfirmCallback(Scaleform::GFx::Value& mod) : mod(mod) {}
        Scaleform::GFx::Value mod;
    };

    // src: PC_PDB_2019 (bound name)
    void DeleteMod(Scaleform::GFx::Value& arLibraryEntry);
}

// Asks the user to confirm deleting the mod.  src: PC_PDB_2019 0x140b6a9d0
void ModManager::DeleteMod(Scaleform::GFx::Value& arLibraryEntry)
{
    BSTSingletonSDMBase_pinstanceS_39->CreateYesNoMessage("", "$DeleteMod_Confirm", new DeleteMod_ConfirmCallback(arLibraryEntry), kWarning_ModManager, true, false);
}
}   // namespace ns_ModManager_DeleteMod
#pragma pop_macro("SF_INLINE")

// @f4 0x140b6aab0
#pragma push_macro("SF_INLINE")
namespace ns_ModManager_DoDeleteMod {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Instance_cbuffer;
    }

    // MemoryManager::Allocate  src: PC_PDB_2019 (bound name)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    // MemoryManager::Deallocate  // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* instance, unsigned int* state);

    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager MemoryManager_Instance_cbuffer;
    static unsigned int MemoryManager_Instance_uiinitFence;
};

// Scaleform's own inline marker (Kernel/SF_Types.h: __forceinline under MSVC).  src: modding community (Scaleform SDK)
#define SF_INLINE __forceinline

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_Int = 3,
        VT_UInt = 4,
        VT_String = 6,
        VT_Object = 8,
        VT_Array = 9,
        VT_DisplayObject = 10,
        VT_Closure = 11,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        int IValue;
        unsigned int UIValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool GetElement(void* data, unsigned int index, Value* value) const;
        unsigned int GetArraySize(void* data) const;
        bool RemoveElements(void* data, unsigned int index, int count);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    Value& operator=(const Value& src)
    {
        if (this != &src) {
            if (IsManagedValue()) {
                ReleaseManagedValue();
            }
            Type = src.Type;
            mValue = src.mValue;
            DataAux = src.DataAux;
            if (src.IsManagedValue()) {
                AcquireManagedValue(src);
            }
        }
        return *this;
    }
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsBool() const { return GetType() == VT_Boolean; }
    bool IsString() const { return GetType() == VT_String; }
    bool IsInt() const { return GetType() == VT_Int; }
    bool IsArray() const { return GetType() == VT_Array; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsObject() const
    {
        return GetType() == VT_Object || GetType() == VT_Array || GetType() == VT_DisplayObject ||
               GetType() == VT_Closure;
    }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool GetBool() const { return mValue.BValue; }
    int GetInt() const { return mValue.IValue; }
    SF_INLINE const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    bool GetElement(unsigned int index, Value* value) const
    {
        return pObjectInterface->GetElement(mValue.pData, index, value);
    }
    unsigned int GetArraySize() const { return pObjectInterface->GetArraySize(mValue.pData); }
    bool RemoveElements(unsigned int index, int count = -1)
    {
        return pObjectInterface->RemoveElements(mValue.pData, index, count);
    }
    bool RemoveElement(unsigned int index) { return RemoveElements(index, 1); }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

}  // namespace GFx
}  // namespace Scaleform

// The engine's ref-counted string handle.  src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    // src: PC_PDB_2019 (bound names)
    BSFixedString();
    ~BSFixedString();
    const char* QString() const;
    void* data;
};

// The system's file calls.  src: PC_PDB_2019 (class name)
class BSSystemFile {
public:
    // The result of a file call.  src: PC_PDB_2019 (enum name)
    enum ErrorCode {
        kErrorNone = 0,
    };
    // BSSystemFile::DeleteFile (named DeleteFileA by the Windows header's macro, as in the game).  src: PC_PDB_2019
    // (bound name)
    static ErrorCode DeleteFileA(const char* path);
};

// The mod manager's plugin helpers.  src: PC_PDB_2019 (namespace name)
namespace ModManagerPluginUtility {
    // src: PC_PDB_2019 (bound names)
    void GetManifestFilepath(Scaleform::GFx::Value& entry, BSFixedString& path);
    void DeleteFilesUsingManifest(const char* manifestPath);
}

// The mod manager menu's functions.  src: PC_PDB_2019 (namespace name)
namespace ModManager {
    // The menu's movie root and two update states.  src: reasoned
    extern Scaleform::GFx::Value ModManager_ManagerObj;
    extern bool ModManager_ChangedPluginOrder;
    extern bool ModManager_DeletingMod;

    // src: PC_PDB_2019 (bound names)
    void SetLoadedPlugins(bool reload);
    void FixModDependencies();
    void UninstallMod_NoUpdate(Scaleform::GFx::Value& entry);
    void UnsubscribeFromMod(Scaleform::GFx::Value& entry);
    void RemoveFromNeedsUpdateCategory(Scaleform::GFx::Value& entry);
    void DoDeleteMod(Scaleform::GFx::Value& arModEntry);
}

// Deletes an unsubscribed mod's files and manifest, reloads the plugins and marks the entry as not downloaded; a
// subscribed mod (or one still syncing its subscription) is uninstalled and unsubscribed instead.
// src: PC_PDB_2019 0x140b6aab0
void ModManager::DoDeleteMod(Scaleform::GFx::Value& arModEntry)
{
    ModManager_DeletingMod = true;
    ModManager_ChangedPluginOrder = true;
    Scaleform::GFx::Value subscribed;
    Scaleform::GFx::Value subscribeSyncing;
    arModEntry.GetMember("subscribed", &subscribed);
    arModEntry.GetMember("subscribeSyncing", &subscribeSyncing);
    if (subscribed.IsBool() && !subscribed.GetBool() && !(subscribeSyncing.IsBool() && subscribeSyncing.GetBool())) {
        BSFixedString manifestPath;
        ModManagerPluginUtility::GetManifestFilepath(arModEntry, manifestPath);
        ModManagerPluginUtility::DeleteFilesUsingManifest(manifestPath.QString());
        SetLoadedPlugins(true);
        Scaleform::GFx::Value installed;
        Scaleform::GFx::Value installQueued;
        arModEntry.GetMember("installed", &installed);
        arModEntry.GetMember("installQueued", &installQueued);
        BSSystemFile::DeleteFileA(manifestPath.QString());
        FixModDependencies();
        Scaleform::GFx::Value localVersion;
        if (arModEntry.GetMember("localVersion", &localVersion) && localVersion.IsInt()) {
            RemoveFromNeedsUpdateCategory(arModEntry);
        }
        Scaleform::GFx::Value noVersion;
        arModEntry.SetMember("downloaded", Scaleform::GFx::Value(false));
        arModEntry.SetMember("installed", Scaleform::GFx::Value(false));
        arModEntry.SetMember("localVersion", noVersion);
        ModManager_ManagerObj.Invoke("onDataObjectChange", 0, &arModEntry, 1);
        ModManager_DeletingMod = false;
    } else {
        UninstallMod_NoUpdate(arModEntry);
        UnsubscribeFromMod(arModEntry);
    }
}
}   // namespace ns_ModManager_DoDeleteMod
#pragma pop_macro("SF_INLINE")

// @f4 0x140b6ae80
#pragma push_macro("SF_INLINE")
namespace ns_ModManager_DeleteModFromLibrary {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Instance_cbuffer;
    }

    // MemoryManager::Allocate  src: PC_PDB_2019 (bound name)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    // MemoryManager::Deallocate  // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* instance, unsigned int* state);

    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager MemoryManager_Instance_cbuffer;
    static unsigned int MemoryManager_Instance_uiinitFence;
};

// Scaleform's own inline marker (Kernel/SF_Types.h: __forceinline under MSVC).  src: modding community (Scaleform SDK)
#define SF_INLINE __forceinline

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_UInt = 4,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        unsigned int UIValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool GetElement(void* data, unsigned int index, Value* value) const;
        unsigned int GetArraySize(void* data) const;
        bool RemoveElements(void* data, unsigned int index, int count);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    Value& operator=(const Value& src)
    {
        if (this != &src) {
            if (IsManagedValue()) {
                ReleaseManagedValue();
            }
            Type = src.Type;
            mValue = src.mValue;
            DataAux = src.DataAux;
            if (src.IsManagedValue()) {
                AcquireManagedValue(src);
            }
        }
        return *this;
    }
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsBool() const { return GetType() == VT_Boolean; }
    bool IsString() const { return GetType() == VT_String; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool GetBool() const { return mValue.BValue; }
    SF_INLINE const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    bool GetElement(unsigned int index, Value* value) const
    {
        return pObjectInterface->GetElement(mValue.pData, index, value);
    }
    unsigned int GetArraySize() const { return pObjectInterface->GetArraySize(mValue.pData); }
    bool RemoveElements(unsigned int index, int count = -1)
    {
        return pObjectInterface->RemoveElements(mValue.pData, index, count);
    }
    bool RemoveElement(unsigned int index) { return RemoveElements(index, 1); }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

}  // namespace GFx
}  // namespace Scaleform


// A receiver of a message box's answer.  src: PC_PDB_2019 (class name)
class IMessageBoxCallback {
public:
    IMessageBoxCallback() : answer(0) {}
    virtual ~IMessageBoxCallback();
    // src: reasoned
    int answer;
};

// How a message box warns.  src: PC_PDB_2019 (enum name)
enum WARNING_TYPES {
    kWarning_ModManager = 0x14,
};

// Shows the game's message boxes.  src: PC_PDB_2019 (class name)
class MessageMenuManager {
public:
    // src: PC_PDB_2019 (bound name)
    void CreateYesNoMessage(const char* title, const char* body, IMessageBoxCallback* callback, WARNING_TYPES type,
                            bool flag1, bool flag2);
};

// The message box singleton.  src: reasoned
extern MessageMenuManager* BSTSingletonSDMBase_pinstanceS_39;

// The mod manager menu's functions.  src: PC_PDB_2019 (namespace name)
namespace ModManager {
    // Deletes the mod from the library when the user answers yes.  src: PC_PDB_2019 (class name); layout src: reasoned
    // (0x30 bytes: the answer, then the mod's movie object)
    class DeleteLibraryMod_ConfirmCallback : public IMessageBoxCallback {
    public:
        static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
        static void operator delete(void* block) { MemoryManager::GetSingleton().Deallocate(block, false); }
        DeleteLibraryMod_ConfirmCallback(Scaleform::GFx::Value& mod) : mod(mod) {}
        Scaleform::GFx::Value mod;
    };

    // src: PC_PDB_2019 (bound name)
    void DeleteModFromLibrary(Scaleform::GFx::Value& arLibraryEntry);
}

// Asks the user to confirm deleting the mod from the library.  src: PC_PDB_2019 0x140b6ae80
void ModManager::DeleteModFromLibrary(Scaleform::GFx::Value& arLibraryEntry)
{
    BSTSingletonSDMBase_pinstanceS_39->CreateYesNoMessage("", "$DeleteLibraryMod_Confirm", new DeleteLibraryMod_ConfirmCallback(arLibraryEntry), kWarning_ModManager, true, false);
}
}   // namespace ns_ModManager_DeleteModFromLibrary
#pragma pop_macro("SF_INLINE")

// @f4 0x140b6b5c0
#pragma push_macro("SF_INLINE")
namespace ns_ModManager_RemoveFromNeedsUpdateCategory {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Instance_cbuffer;
    }

    // MemoryManager::Allocate  src: PC_PDB_2019 (bound name)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    // MemoryManager::Deallocate  // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* instance, unsigned int* state);

    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager MemoryManager_Instance_cbuffer;
    static unsigned int MemoryManager_Instance_uiinitFence;
};

// Scaleform's own inline marker (Kernel/SF_Types.h: __forceinline under MSVC).  src: modding community (Scaleform SDK)
#define SF_INLINE __forceinline

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_UInt = 4,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        unsigned int UIValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool GetElement(void* data, unsigned int index, Value* value) const;
        unsigned int GetArraySize(void* data) const;
        bool RemoveElements(void* data, unsigned int index, int count);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    ~Value()
    {
        if (IsManagedValue()) {
            pObjectInterface->ObjectRelease(this, mValue.pData);
            pObjectInterface = 0;
        }
        Type = VT_Undefined;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsBool() const { return (Type & VTC_TypeMask) == VT_Boolean; }
    bool IsString() const { return (Type & VTC_TypeMask) == VT_String; }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool GetBool() const { return mValue.BValue; }
    SF_INLINE const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    bool GetElement(unsigned int index, Value* value) const
    {
        return pObjectInterface->GetElement(mValue.pData, index, value);
    }
    unsigned int GetArraySize() const { return pObjectInterface->GetArraySize(mValue.pData); }
    bool RemoveElements(unsigned int index, int count = -1)
    {
        return pObjectInterface->RemoveElements(mValue.pData, index, count);
    }
    bool RemoveElement(unsigned int index) { return RemoveElements(index, 1); }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

}  // namespace GFx
}  // namespace Scaleform

// The menu's data categories and its root movie object.  src: reasoned
extern Scaleform::GFx::Value ModManager_ModsCategoryArray;
extern Scaleform::GFx::Value ModManager_ManagerObj;

namespace ModManager {
    void RemoveFromNeedsUpdateCategory(Scaleform::GFx::Value& mod);
}

// Takes the mod out of the "needs update" category's entries and tells the movie the categories changed.
// src: PC_PDB_2019 0x140b6b5c0
void ModManager::RemoveFromNeedsUpdateCategory(Scaleform::GFx::Value& mod)
{
    Scaleform::GFx::Value entries;
    Scaleform::GFx::Value category;
    Scaleform::GFx::Value entry;
    Scaleform::GFx::Value contentId;
    Scaleform::GFx::Value entryContentId;
    ModManager_ModsCategoryArray.GetElement(2, &category);
    category.GetMember("entries", &entries);
    mod.GetMember("contentId", &contentId);
    uint32_t found = (uint32_t)-1;
    uint32_t count = entries.GetArraySize();
    for (uint32_t i = 0; found == (uint32_t)-1 && i < count; ++i) {
        entries.GetElement(i, &entry);
        entry.GetMember("contentId", &entryContentId);
        if (entryContentId.GetString() == contentId.GetString()) {
            found = i;
        }
    }
    if (found != (uint32_t)-1) {
        entries.RemoveElement(found);
    }
    Scaleform::GFx::Value categoryIndex(2u);
    ModManager_ManagerObj.Invoke("onDataCategoryUpdate", 0, &categoryIndex, 1);
}
}   // namespace ns_ModManager_RemoveFromNeedsUpdateCategory
#pragma pop_macro("SF_INLINE")

// @f4 0x140b6b870
namespace ns_ModManager_SetLoadedPlugins {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// src: f4decomp_symbols.json (BSTArrayHeapAllocator::BSTArrayHeapAllocator, BSTArrayHeapAllocator::~BSTArrayHeapAllocator,
// BSTArrayBase::BSTArrayBase, BSTArrayBase::~BSTArrayBase)
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator) throw();
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator) throw();
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
void BSTArrayBase_dtor(BSTArrayBase* base) throw();

// A BSTArray on the heap allocator.  src: f4decomp_symbols.json (PluginsFile::WriteOut)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray()
    {
        BSTArrayHeapAllocator_ctor(this);
        BSTArrayBase_ctor(this);
    }
    ~BSTArray()
    {
        if (this->data) {
            this->Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
};

namespace Scaleform {
namespace GFx {

// A user-interface value: an interface, a type whose bit 6 marks managed data, and the data.
// src: f4decomp_symbols.json (Scaleform::GFx::Value::ObjectInterface)
class Value {
public:
    class ObjectInterface {
    public:
        void ObjectRelease(Value* val, void* pobj);
        unsigned GetArraySize(void* pdata) const;
        bool GetElement(void* pdata, unsigned idx, Value* pval) const;
        bool GetMember(void* pdata, const char* name, Value* pval, bool isdobj) const;
    };

    enum ValueType {
        VT_Array = 9,
        VT_DisplayObject = 10,
        VTC_TypeMask = 0x8f
    };

    Value() : pObjectInterface(nullptr), Type(0) {}
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = 0;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsArray() const { return GetType() == VT_Array; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return ((Type >> 6) & 1) != 0; }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, pData);
        pObjectInterface = nullptr;
    }

    const char* GetString() const { return IsManagedValue() ? *pStringManaged : pString; }
    unsigned GetArraySize() const { return IsArray() ? pObjectInterface->GetArraySize(pData) : 0; }
    bool GetElement(unsigned idx, Value* pval) const { return pObjectInterface->GetElement(pData, idx, pval); }
    bool GetMember(const char* name, Value* pval) const { return pObjectInterface->GetMember(pData, name, pval, IsDisplayObject()); }

    ObjectInterface* pObjectInterface;
    uint32_t Type;
    union {
        void* pData;
        const char* pString;
        const char** pStringManaged;
    };
    uint64_t DataAux;
};

}
}

class TESFile;

// src: f4decomp_symbols.json (TESDataHandler::GetListFile, TESDataHandler::SortAndLoadPluginsFromPluginsFile)
class TESDataHandler {
public:
    TESFile* GetListFile(const char* apName);
    bool SortAndLoadPluginsFromPluginsFile(bool abMergePlugins);
};

// The data handler singleton.
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_17;

// src: f4decomp_symbols.json (PluginsFile members)
namespace PluginsFile {
enum BackupRestoreType {
    BRT_DEFAULT
};

bool WriteOut(const BSTArray<TESFile*, BSTArrayHeapAllocator>& arPlugins);
bool SupportsBackup();
bool Backup(BackupRestoreType aeType);
}

// The menu's list of plugins, each an object with a filename.
extern Scaleform::GFx::Value ModManager_LibraryPluginArray;
// Set once the plugins were written out and loaded again.
extern bool ModManager_ChangedPluginOrder;

namespace ModManager {
void PopulateLibraryPluginList();
void SetLoadedPlugins(bool abRefreshData);
}

// Writes the plugins the menu lists to the plugins file and loads them again.  src: PC_PDB_2019 0x140b6b870
void ModManager::SetLoadedPlugins(bool abRefreshData)
{
    if (abRefreshData) {
        PopulateLibraryPluginList();
    }
    Scaleform::GFx::Value pluginDataEntry;
    Scaleform::GFx::Value pluginNameVal;
    BSTArray<TESFile*, BSTArrayHeapAllocator> modfileA;
    uint32_t count = ModManager_LibraryPluginArray.GetArraySize();
    for (uint32_t i = 0; i < count; ++i) {
        ModManager_LibraryPluginArray.GetElement(i, &pluginDataEntry);
        pluginDataEntry.GetMember("filename", &pluginNameVal);
        TESFile* modfile = BSTSingletonSDMBase_pinstanceS_17->GetListFile(pluginNameVal.GetString());
        if (modfile) {
            Unknown_Functor functor;
            functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
            functor.allocator = &modfileA;
            uint32_t index = modfileA.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), modfileA.capacity, sizeof(TESFile*));
            functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
            if (index != 0xffffffff) {
                new (static_cast<TESFile**>(modfileA.data) + index) TESFile*(modfile);
            }
        }
    }
    PluginsFile::WriteOut(modfileA);
    if (PluginsFile::SupportsBackup()) {
        PluginsFile::Backup(PluginsFile::BRT_DEFAULT);
    }
    BSTSingletonSDMBase_pinstanceS_17->SortAndLoadPluginsFromPluginsFile(true);
    if (!abRefreshData) {
        PopulateLibraryPluginList();
    }
    ModManager_ChangedPluginOrder = true;
}
}   // namespace ns_ModManager_SetLoadedPlugins

// @f4 0x140b6bac0
#pragma push_macro("SF_INLINE")
namespace ns_ModManager_PopulateEULA {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Instance_cbuffer;
    }

    // MemoryManager::Allocate  src: PC_PDB_2019 (bound name)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    // MemoryManager::Deallocate  // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* instance, unsigned int* state);

    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager MemoryManager_Instance_cbuffer;
    static unsigned int MemoryManager_Instance_uiinitFence;
};

// Scaleform's own inline marker (Kernel/SF_Types.h: __forceinline under MSVC).  src: modding community (Scaleform SDK)
#define SF_INLINE __forceinline

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_Int = 3,
        VT_UInt = 4,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        int IValue;
        unsigned int UIValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        virtual ~ObjectInterface();
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool GetElement(void* data, unsigned int index, Value* value) const;
        unsigned int GetArraySize(void* data) const;
        bool RemoveElements(void* data, unsigned int index, int count);
        bool PushBack(void* data, const Value& value);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);

        // The movie the values belong to.  src: modding community (Scaleform SDK: pMovieRoot)
        class Movie* pMovieRoot;
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(int v) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    Value& operator=(const Value& src)
    {
        if (this != &src) {
            if (IsManagedValue()) {
                ReleaseManagedValue();
            }
            Type = src.Type;
            mValue = src.mValue;
            DataAux = src.DataAux;
            if (src.IsManagedValue()) {
                AcquireManagedValue(src);
            }
        }
        return *this;
    }
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsBool() const { return GetType() == VT_Boolean; }
    bool IsString() const { return GetType() == VT_String; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool GetBool() const { return mValue.BValue; }
    SF_INLINE const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    bool GetElement(unsigned int index, Value* value) const
    {
        return pObjectInterface->GetElement(mValue.pData, index, value);
    }
    unsigned int GetArraySize() const { return pObjectInterface->GetArraySize(mValue.pData); }
    bool RemoveElements(unsigned int index, int count = -1)
    {
        return pObjectInterface->RemoveElements(mValue.pData, index, count);
    }
    bool RemoveElement(unsigned int index) { return RemoveElements(index, 1); }
    bool PushBack(const Value& value) { return pObjectInterface->PushBack(mValue.pData, value); }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

// A Scaleform movie.  src: PC_PDB_2019 (class name)
class Movie {
public:
    // Scaleform::GFx::Movie::CreateObject  // src: PC_PDB_2019 0x1420ff480 (the shared symbol map does not bind its
    // decorated name)
    void CreateObject(Value* value, const char* className, const Value* args, unsigned int argCount);
};

}  // namespace GFx
}  // namespace Scaleform

// The game's helpers for Scaleform values.  src: PC_PDB_2019 (namespace name)
namespace UIUtils {
    // src: PC_PDB_2019 (bound name)
    void CreateManagedString(Scaleform::GFx::Movie& movie, Scaleform::GFx::Value* value, const char* string);
}

class DynamicMemoryManagementPol;
// The engine's string.  src: PC_PDB_2019 (class name and layout)
template <class C, int N, class Policy>
class BSStringT {
public:
    const C* GetString() const { return pString ? pString : ""; }
    C* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};
typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

template <class T>
class BSTArrayIterator {
public:
    BSTArrayIterator(T* item) : current(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : current(other.current) {}
    ~BSTArrayIterator() {}
    T& operator*() const { return *current; }
    T* operator->() const { return current; }
    BSTArrayIterator& operator++()
    {
        ++current;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return current != other.current; }
    T* current;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;
    iterator begin()
    {
        T* item = static_cast<T*>(data);
        if (!size) {
            item = 0;
        }
        return iterator(item);
    }
    iterator end()
    {
        T* item;
        if (!size) {
            item = 0;
        } else {
            item = static_cast<T*>(data) + size;
        }
        return iterator(item);
    }
};

namespace BSPlatform {
    // The result of a Bethesda.net request.  src: PC_PDB_2019 (enum name)
    enum BNetResult {};

    // A legal document from Bethesda.net.  src: PC_PDB_2019 (class name); layout src: reasoned (0x40 bytes; the id,
    // title and text the menu reads)
    class BSLegalDocument {
    public:
        int id;               // +00
        BSString title;       // +08
        uint64_t pad18[4];
        const char* text;     // +38
    };

    // The Bethesda.net platform.  src: PC_PDB_2019 (class name)
    class BSBethesdaPlatform {
    public:
        typedef std::function<void (BNetResult, uint64_t, const BSTArray<BSLegalDocument>&)> LegalDocsCallback;
        // src: PC_PDB_2019 (bound name)
        uint64_t GetLegalDocumentsListAsync(bool flag, LegalDocsCallback callback);
    };
}
// The platform singleton.  src: PC_PDB_2019 (BSPlatform::BSBethesdaPlatform* pinstanceS)
extern BSPlatform::BSBethesdaPlatform* BSTSingletonSDMBase_pinstanceS_256;

// The current time in milliseconds.  src: reasoned
extern uint64_t appTimer_uiLastTime;

// The mod manager menu's functions.  src: PC_PDB_2019 (namespace name)
namespace ModManager {
    // What a pending request was for.  src: PC_PDB_2019 (enum name); values src: reasoned
    enum ASYNC_REQUEST_TYPE : unsigned int {
        kGetLegalDocuments = 21,
    };

    // A request waiting for Bethesda.net.  src: PC_PDB_2019 (struct name and layout)
    struct AsyncModRequest {
        static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
        static void operator delete(void* block) { MemoryManager::GetSingleton().Deallocate(block, false); }
        AsyncModRequest(ASYNC_REQUEST_TYPE type, uint64_t handle, const char* contentId = 0)
            : _ID(handle), _Type(type), _Result(0x145), _AffectedContentID(contentId)
        {
        }
        virtual ~AsyncModRequest();
        uint64_t _ID;
        ASYNC_REQUEST_TYPE _Type;
        int _Result;
        const char* _AffectedContentID;
    };

    // The menu's login movie, the legal documents and the EULA state.  src: reasoned
    extern Scaleform::GFx::Value ModManager_LoginObj;
    extern BSTArray<BSPlatform::BSLegalDocument> ModManager_LegalDocsA;
    extern float ModManager_EULATimeStamp;
    extern bool ModManager_bNeedEula;
    extern bool ModManager_bAutoAcceptEula;
    extern bool ModManager_IsDownloadingEULA;

    // src: PC_PDB_2019 (bound names)
    void ShowSpinnerText(const char* text);
    void AddAsyncRequest_NoCreate(AsyncModRequest* apAddRequest);
    void GetLegalDocsCallbackFn(BSPlatform::BNetResult aeResult, uint64_t aRequestID,
                                const BSTArray<BSPlatform::BSLegalDocument>& arDocumentList);
    void DoStandardLogin(bool gotoQuickAccount);
    void EnterEulaScreen();
    void PopulateEULA(bool ignoreSizeZero);
}

// Asks Bethesda.net for the legal documents when the menu has none, otherwise fills the EULA pages with them and
// moves on to the EULA screen (or to the login when the user came from it).  src: PC_PDB_2019 0x140b6bac0
void ModManager::PopulateEULA(bool ignoreSizeZero)
{
    if (!ModManager_LegalDocsA.size && !ignoreSizeZero) {
        ShowSpinnerText("$Loading EULA...");
        uint64_t handle = BSTSingletonSDMBase_pinstanceS_256->GetLegalDocumentsListAsync(true, GetLegalDocsCallbackFn);
        if (handle != (uint64_t)-1) {
            AddAsyncRequest_NoCreate(new AsyncModRequest(kGetLegalDocuments, handle));
        }
        ModManager_IsDownloadingEULA = true;
        ModManager_EULATimeStamp = appTimer_uiLastTime * 0.001f;
        ModManager_bNeedEula = false;
    } else {
        ModManager_EULATimeStamp = 0.0f;
        ModManager_IsDownloadingEULA = false;
        Scaleform::GFx::Value pages;
        ModManager_LoginObj.GetMember("EULAPagesA", &pages);
        pages.RemoveElements(0);
        for (BSTArray<BSPlatform::BSLegalDocument>::iterator it = ModManager_LegalDocsA.begin(), end = ModManager_LegalDocsA.end();
             it != end; ++it) {
            Scaleform::GFx::Value page;
            Scaleform::GFx::Value text;
            ModManager_LoginObj.pObjectInterface->pMovieRoot->CreateObject(&page, 0, 0, 0);
            UIUtils::CreateManagedString(*ModManager_LoginObj.pObjectInterface->pMovieRoot, &text, it->text ? it->text : "");
            page.SetMember("text", text);
            UIUtils::CreateManagedString(*ModManager_LoginObj.pObjectInterface->pMovieRoot, &text, it->title.GetString());
            page.SetMember("title", text);
            page.SetMember("id", Scaleform::GFx::Value(it->id));
            pages.PushBack(page);
        }
        if (ModManager_bAutoAcceptEula) {
            DoStandardLogin(true);
        } else {
            EnterEulaScreen();
        }
    }
}
}   // namespace ns_ModManager_PopulateEULA
#pragma pop_macro("SF_INLINE")

// @f4 0x140b6bf60
#pragma push_macro("SF_INLINE")
namespace ns_ModManager_AcceptLegalDocument {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Instance_cbuffer;
    }

    // MemoryManager::Allocate  src: PC_PDB_2019 (bound name)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    // MemoryManager::Deallocate  // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* instance, unsigned int* state);

    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager MemoryManager_Instance_cbuffer;
    static unsigned int MemoryManager_Instance_uiinitFence;
};

// Scaleform's own inline marker (Kernel/SF_Types.h: __forceinline under MSVC).  src: modding community (Scaleform SDK)
#define SF_INLINE __forceinline


// src: PC_PDB_2019 (bound name)
void* AllocateDefaultAlignedBytes(size_t size);

namespace BSPlatform {
    // The result of a Bethesda.net request.  src: PC_PDB_2019 (enum name)
    enum BNetResult {
        kResultPending = 0x145,
    };

    // The Bethesda.net platform.  src: PC_PDB_2019 (class name)
    class BSBethesdaPlatform {
    public:
        typedef std::function<void (BNetResult, uint64_t)> Callback;
        // src: PC_PDB_2019 (bound name)
        uint64_t AcceptLegalDocumentAsync(int document, Callback callback);
    };
}

// The platform singleton.  src: reasoned
extern BSPlatform::BSBethesdaPlatform* BSTSingletonSDMBase_pinstanceS_256;

// The mod manager menu's functions.  src: PC_PDB_2019 (namespace name)
namespace ModManager {
    // What a pending request was for.  src: PC_PDB_2019 (enum name)
    enum ASYNC_REQUEST_TYPE {
        kAcceptLegalDocument = 0x16,
    };

    // A request waiting for Bethesda.net.  src: PC_PDB_2019 (struct name); layout src: reasoned
    struct AsyncModRequest {
        AsyncModRequest(ASYNC_REQUEST_TYPE type, uint64_t handle, const char* contentId = 0)
            : handle(handle), type(type), result(BSPlatform::kResultPending), contentId(contentId)
        {
        }
        virtual ~AsyncModRequest();
        uint64_t handle;
        ASYNC_REQUEST_TYPE type;
        BSPlatform::BNetResult result;
        const char* contentId;
    };

    // A request that keeps a number for its answer.  src: PC_PDB_2019 (struct name); layout src: reasoned
    struct GetIntRequest : AsyncModRequest {
        static void* operator new(size_t size) { return AllocateDefaultAlignedBytes(size); }
        static void operator delete(void* block);
        GetIntRequest(ASYNC_REQUEST_TYPE type, uint64_t handle) : AsyncModRequest(type, handle) {}
        virtual ~GetIntRequest();
        int value;
    };

    // src: PC_PDB_2019 (bound names)
    void StandardBnetCallbackFn(BSPlatform::BNetResult result, uint64_t handle);
    void AddAsyncRequest_NoCreate(AsyncModRequest* request);
    void AcceptLegalDocument(int aiLegalDocIndex);
}

// Tells Bethesda.net that the user accepted a legal aiLegalDocIndex, keeping the aiLegalDocIndex's id for the answer.
// src: PC_PDB_2019 0x140b6bf60
void ModManager::AcceptLegalDocument(int aiLegalDocIndex)
{
    uint64_t handle = BSTSingletonSDMBase_pinstanceS_256->AcceptLegalDocumentAsync(aiLegalDocIndex, StandardBnetCallbackFn);
    GetIntRequest* request;
    if (handle == (uint64_t)-1) {
        request = 0;
    } else {
        request = new GetIntRequest(kAcceptLegalDocument, handle);
        AddAsyncRequest_NoCreate(request);
    }
    request->value = aiLegalDocIndex;
}
}   // namespace ns_ModManager_AcceptLegalDocument
#pragma pop_macro("SF_INLINE")

// @f4 0x140b6c020
#pragma push_macro("SF_INLINE")
namespace ns_ModManager_CreateQuickAccount {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Instance_cbuffer;
    }

    // MemoryManager::Allocate  src: PC_PDB_2019 (bound name)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    // MemoryManager::Deallocate  // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* instance, unsigned int* state);

    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager MemoryManager_Instance_cbuffer;
    static unsigned int MemoryManager_Instance_uiinitFence;
};

// Scaleform's own inline marker (Kernel/SF_Types.h: __forceinline under MSVC).  src: modding community (Scaleform SDK)
#define SF_INLINE __forceinline

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_UInt = 4,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        unsigned int UIValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool GetElement(void* data, unsigned int index, Value* value) const;
        unsigned int GetArraySize(void* data) const;
        bool RemoveElements(void* data, unsigned int index, int count);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    Value& operator=(const Value& src)
    {
        if (this != &src) {
            if (IsManagedValue()) {
                ReleaseManagedValue();
            }
            Type = src.Type;
            mValue = src.mValue;
            DataAux = src.DataAux;
            if (src.IsManagedValue()) {
                AcquireManagedValue(src);
            }
        }
        return *this;
    }
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsBool() const { return GetType() == VT_Boolean; }
    bool IsString() const { return GetType() == VT_String; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool GetBool() const { return mValue.BValue; }
    SF_INLINE const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    bool GetElement(unsigned int index, Value* value) const
    {
        return pObjectInterface->GetElement(mValue.pData, index, value);
    }
    unsigned int GetArraySize() const { return pObjectInterface->GetArraySize(mValue.pData); }
    bool RemoveElements(unsigned int index, int count = -1)
    {
        return pObjectInterface->RemoveElements(mValue.pData, index, count);
    }
    bool RemoveElement(unsigned int index) { return RemoveElements(index, 1); }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

}  // namespace GFx
}  // namespace Scaleform


// BSTArrayBase::~BSTArrayBase and BSTArrayHeapAllocator::~BSTArrayHeapAllocator  src: PC_PDB_2019 (bound names; not
// declared by BSTArray.h yet)
void BSTArrayBase_dtor(BSTArrayBase* array);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    ~BSTArray()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }

    T& operator[](uint32_t index) { return static_cast<T*>(data)[index]; }
};

class DynamicMemoryManagementPol;

// The engine's string.  src: PC_PDB_2019 (class name)
template <class C, int N, class Policy>
class BSStringT {
public:
    ~BSStringT()
    {
        C* string = data;
        if (string) {
            MemoryManager::GetSingleton().Deallocate(string, false);
            data = 0;
        }
    }

    // src: PC_PDB_2019 (bound name)
    bool Set(const C* string, size_t length);

    C* data;
    uint16_t size;
    uint16_t capacity;
};

namespace BSPlatform {
    // The result of a Bethesda.net request.  src: PC_PDB_2019 (enum name)
    enum BNetResult {};

    // What a new Bethesda.net account is made with.  src: PC_PDB_2019 (class name); layout src: reasoned (the
    // constructor and the inlined destructor)
    class BSBNetAccountInfo {
    public:
        // src: PC_PDB_2019 (bound names)
        BSBNetAccountInfo();
        void AcceptLegalDocument(int document);

        BSStringT<char, -1, DynamicMemoryManagementPol> email;      // +00
        BSStringT<char, -1, DynamicMemoryManagementPol> password;   // +10
        bool newsChecked;                                            // +20
        bool coppaChecked;                                           // +21
        BSTArray<int> acceptedDocuments;                             // +28
    };

    // The Bethesda.net platform.  src: PC_PDB_2019 (class name)
    class BSBethesdaPlatform {
    public:
        typedef std::function<void (BNetResult, uint64_t)> Callback;

        // src: PC_PDB_2019 (bound names)
        BNetResult Logout();
        uint64_t CreateQuickAccountAsync(const BSBNetAccountInfo& info, Callback callback);
    };
}

// The platform singleton.  src: reasoned
extern BSPlatform::BSBethesdaPlatform* BSTSingletonSDMBase_pinstanceS_256;

// The mod manager menu's functions.  src: PC_PDB_2019 (namespace name)
namespace ModManager {
    // What a pending request was for.  src: PC_PDB_2019 (enum name)
    enum ASYNC_REQUEST_TYPE {
        kCreateQuickAccount = 14,
    };

    // A request waiting for Bethesda.net.  src: PC_PDB_2019 (struct name); layout src: reasoned
    struct AsyncModRequest {
        static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
        static void operator delete(void* block) { MemoryManager::GetSingleton().Deallocate(block, false); }
        virtual ~AsyncModRequest();

        uint64_t handle;
        ASYNC_REQUEST_TYPE type;
        uint32_t timeout;
        const char* contentId;
    };

    // A request that keeps a movie value for its answer.  src: PC_PDB_2019 (class name); layout src: reasoned (the
    // value at +0x20)
    struct SavedGFxValueRequest : AsyncModRequest {
        // src: PC_PDB_2019 (bound name)
        SavedGFxValueRequest(ASYNC_REQUEST_TYPE type, uint64_t handle, Scaleform::GFx::Value value, const char* contentId);

        Scaleform::GFx::Value _Value;   // +20
    };

    // A legal document the user must accept.  src: reasoned (0x40 bytes, its id first)
    struct LegalDocument {
        int id;
        uint8_t pad04[0x3c];
    };
    // The legal documents shown on the EULA screen.  src: reasoned
    extern BSTArray<LegalDocument> ModManager_LegalDocsA;

    // src: PC_PDB_2019 (bound names)
    void ShowSpinnerText(const char* text);
    void StandardBnetCallbackFn(BSPlatform::BNetResult result, uint64_t handle);
    void AddAsyncRequest_NoCreate(AsyncModRequest* request);
    void ReturnToLoginAfterFailure(BSPlatform::BNetResult result, ASYNC_REQUEST_TYPE type);

    void CreateQuickAccount(Scaleform::GFx::Value& astrEmailAddress, bool aCoppaChecked, bool aNewsChecked);
}

// Logs out, then asks Bethesda.net for a quick account with the given email and the accepted legal documents; the
// email value is kept for the answer.  src: PC_PDB_2019 0x140b6c020
void ModManager::CreateQuickAccount(Scaleform::GFx::Value& astrEmailAddress, bool aCoppaChecked, bool aNewsChecked)
{
    BSTSingletonSDMBase_pinstanceS_256->Logout();
    ShowSpinnerText("$Creating quick account...");
    BSPlatform::BSBNetAccountInfo info;
    info.email.Set(astrEmailAddress.GetString(), 0);
    info.coppaChecked = aCoppaChecked;
    info.newsChecked = aNewsChecked;
    for (uint32_t i = 0; i < ModManager_LegalDocsA.size; ++i) {
        info.AcceptLegalDocument(ModManager_LegalDocsA[i].id);
    }
    uint64_t handle;
    SavedGFxValueRequest* request =
        (handle = BSTSingletonSDMBase_pinstanceS_256->CreateQuickAccountAsync(info, BSPlatform::BSBethesdaPlatform::Callback(StandardBnetCallbackFn)))
            != (uint64_t)-1
        ? new SavedGFxValueRequest(kCreateQuickAccount, handle, Scaleform::GFx::Value(static_cast<const char*>(0)), 0)
        : 0;
    if (handle != (uint64_t)-1) {
        AddAsyncRequest_NoCreate(request);
    }
    if (request) {
        request->_Value = astrEmailAddress;
    } else {
        ReturnToLoginAfterFailure(static_cast<BSPlatform::BNetResult>(0x142), kCreateQuickAccount);
    }
}
}   // namespace ns_ModManager_CreateQuickAccount
#pragma pop_macro("SF_INLINE")

// @f4 0x140b6c6c0
namespace ns_ModManager_RefreshDownloadedModsInfo {
namespace Scaleform {
namespace GFx {

class Value {
public:
    class ObjectInterface {
    public:
        bool GetElement(void* pdata, unsigned int idx, Value* pval) const;
        bool SetMember(void* pdata, const char* name, const Value& value, bool isdobj);
        void ObjectRelease(Value* val, void* pobj);
    };

    Value() : pObjectInterface(0), Type(0) {}
    Value(bool v) : pObjectInterface(0), Type(2) { mValue.BValue = v; }
    ~Value()
    {
        if (IsManagedValue())
            ReleaseManagedValue();
    }

    bool IsManagedValue() const { return (Type >> 6) & 1; }
    bool IsDisplayObject() const { return (Type & 0x8F) == 0xA; }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }
    void SetUndefined()
    {
        if (IsManagedValue())
            ReleaseManagedValue();
        Type = 0;
    }

    bool GetElement(unsigned int idx, Value* pval) const
    {
        return pObjectInterface->GetElement(mValue.pData, idx, pval);
    }
    bool SetMember(const char* name, const Value& val)
    {
        return pObjectInterface->SetMember(mValue.pData, name, val, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    uint32_t Type;
    union {
        void* pData;
        bool BValue;
    } mValue;
    unsigned __int64 DataAux;
};

}
}

struct FixedLengthMemoryManagementPol;
extern const char string_2[1];

template <class T, unsigned int N, class Pol>
class BSStringT
{
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
    const T* c_str() const { return pString ? pString : string_2; }

    T acBuffer[N];
    T* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

int BSStringT_char_260_FixedLengthMemoryManagementPol_SPrintF(BSStringT<char, 260, FixedLengthMemoryManagementPol>* apString, const char* apFormat, ...);
int BSsprintf_char_u_int64_char(char* apBuffer, unsigned __int64 auiSize, const char* apFormat, ...);

class BSGameDataSystemUtility
{
public:
    static BSGameDataSystemUtility& QInstance();

    char pad[0x44c];
    char acDataPath[0x104];
};

namespace BSSystemFile
{
    enum ErrorCode { kErrorNone = 0 };
}

class BSSystemFile_DeleteFileA_
{
public:
    static BSSystemFile::ErrorCode BSSystemFile_DeleteFileA(const char* apPath);
};

struct BSSystemDirFindData
{
    uint32_t dwFileAttributes;
    char pad04[0x28];
    char cFileName[260];
    char pad130[0x140 - 0x130];
};

class BSSystemDir
{
public:
    BSSystemDir(const char* apPath) { BSSystemDir_ctor(apPath); }
    ~BSSystemDir();
    void BSSystemDir_ctor(const char* apPath);
    BSSystemFile::ErrorCode NextEntry(bool& abIsComplete);

    char pad000[0x110];
    BSSystemDirFindData kFindData;
    char pad250[0x254 - 0x250];
    BSSystemFile::ErrorCode eLastError;
    char pad258[0x260 - 0x258];
};

enum BSContainer_ForEachResult
{
    kStop = 0,
    kContinue = 1
};

template <class F>
__forceinline void ForEachFileInDir(const char* apPath, F&& arFunctor)
{
    BSContainer_ForEachResult eresult = kContinue;
    BSSystemDir dir(apPath);
    if (dir.eLastError == BSSystemFile::kErrorNone)
    {
        bool bisComplete = false;
        while (eresult == kContinue && !bisComplete && dir.eLastError == BSSystemFile::kErrorNone)
        {
            if (dir.NextEntry(bisComplete) == BSSystemFile::kErrorNone && !bisComplete && (dir.kFindData.dwFileAttributes & 0x2a0))
            {
                char acfullPath[260];
                BSsprintf_char_u_int64_char(acfullPath, 0x104, "%s/%s", apPath, dir.kFindData.cFileName);
                eresult = arFunctor(acfullPath);
            }
        }
    }
}

struct ModInfoCollector
{
    BSContainer_ForEachResult lambda_a4f87ba9_operator_call(const char* apPath);
    BSContainer_ForEachResult operator()(const char* apPath) { return lambda_a4f87ba9_operator_call(apPath); }

    ModInfoCollector(char* apstrTemp, bool* apwaitingOnInfo) : pstrTemp(apstrTemp), pwaitingOnInfo(apwaitingOnInfo) {}

    char* pstrTemp;
    bool* pwaitingOnInfo;
};

struct StaleModFileRemover
{
    BSContainer_ForEachResult operator()(const char* apPath)
    {
        const char* pext = strrchr(apPath, '.');
        if (pext && !_stricmp(pext, ".ckm"))
            BSSystemFile_DeleteFileA_::BSSystemFile_DeleteFileA(apPath);
        return kContinue;
    }

    bool bunused;
};

extern const char* sModsDownloadDirectory_uValue_str;
extern const char string_46[5];
extern const char* ModManager_strCKMDownloadFolder;
extern Scaleform::GFx::Value ModManager_ModsCategoryArray;

namespace ModManager
{
// src: PC_PDB_2019 0x140b6c6c0
void RefreshDownloadedModsInfo()
{
    bool waitingOnInfo = false;
    char strTemp[260];
    memset(strTemp, 0, sizeof(strTemp));
    BSStringT<char, 260, FixedLengthMemoryManagementPol> strPath;
    const char* pmodsFolder = sModsDownloadDirectory_uValue_str;
    BSStringT_char_260_FixedLengthMemoryManagementPol_SPrintF(&strPath, string_46, BSGameDataSystemUtility::QInstance().acDataPath, pmodsFolder);

    ForEachFileInDir(strPath.c_str(), ModInfoCollector(strTemp, &waitingOnInfo));
    StaleModFileRemover kRemover;
    StaleModFileRemover* apRemover[1] = { &kRemover };
    *apRemover[0] = StaleModFileRemover();
    ForEachFileInDir(ModManager_strCKMDownloadFolder ? ModManager_strCKMDownloadFolder : string_2, StaleModFileRemover());

    if (!waitingOnInfo)
    {
        Scaleform::GFx::Value entryArray;
        Scaleform::GFx::Value categoryObj;
        ModManager_ModsCategoryArray.GetElement(2, &categoryObj);
        categoryObj.SetMember("loaded", Scaleform::GFx::Value(true));
        categoryObj.SetUndefined();
    }
}
}
}   // namespace ns_ModManager_RefreshDownloadedModsInfo

// @f4 0x140b6c9f0
namespace ns_ModManager_UninstallBlacklistedMods {
namespace Scaleform {
namespace GFx {
class Value;

class ObjectInterface {
public:
  virtual ~ObjectInterface();
};

bool Scaleform_GFx_Value_ObjectInterface_GetMember(ObjectInterface *self, void *data, const char *name,
                   Value *value, bool isDisplayObject) throw();
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(ObjectInterface *self, Value *value, void *data) throw();
class Value {
public:
  enum ValueType {
    VT_Undefined = 0,
    VT_Null = 1,
    VT_Boolean = 2,
    VT_Int = 3,
    VT_UInt = 4,
    VT_Number = 5,
    VT_String = 6,
    VT_DisplayObject = 10,
    VTC_ManagedBit = 0x40,
    VTC_ConvertBit = 0x80,
    VTC_TypeMask = VTC_ConvertBit | 0x0f
  };

  union ValueUnion {
    double NValue;
    bool BValue;
    int IValue;
    uint32_t UValue;
    const char *pString;
    const char **pStringManaged;
    void *pData;
  };

  Value() : pObjectInterface(0), Type(VT_Undefined) {}
  ~Value() {
    if (IsManagedValue())
      ReleaseManagedValue();
    Type = VT_Undefined;
  }

  bool IsManagedValue() const {
    return ((static_cast<uint32_t>(Type) >> 6) & 1) != 0;
  }
  bool IsDisplayObject() const {
    return (Type & VTC_TypeMask) == VT_DisplayObject;
  }
  bool GetBool() const { return mValue.BValue; }
  const char *GetString() const {
    return IsManagedValue() ? *mValue.pStringManaged : mValue.pString;
  }
  unsigned GetType() const { return Type & VTC_TypeMask; }
  void ReleaseManagedValue() {
    Scaleform_GFx_Value_ObjectInterface_ObjectRelease(pObjectInterface, this, mValue.pData);
    pObjectInterface = 0;
  }
  bool GetMember(const char *name, Value *value) const {
    return Scaleform_GFx_Value_ObjectInterface_GetMember(pObjectInterface, mValue.pData, name, value,
                         IsDisplayObject());
  }
  ObjectInterface *pObjectInterface;
  ValueType Type;
  ValueUnion mValue;
  uint64_t DataAux;
};
} // namespace GFx
} // namespace Scaleform

using Scaleform::GFx::Value;
extern bool Scaleform_GFx_Value_ObjectInterface_Invoke(void *, void *, Value *, const char *, const Value *,
                          size_t, bool) throw();
extern unsigned Scaleform_GFx_Value_ObjectInterface_GetArraySize(void *, void *) throw();
extern bool Scaleform_GFx_Value_ObjectInterface_GetElement(void *, void *, unsigned, Value *) throw();
class BSFixedString {
public:
  BSFixedString() throw();
  BSFixedString(const BSFixedString &) throw();
  ~BSFixedString() throw();
  const char *QString() const throw();
  const char *data;
};
class BSSystemFileStorage {
public:
  BSSystemFileStorage(const char *, unsigned, unsigned) throw();
  virtual ~BSSystemFileStorage() throw();
  bool IsGood() const throw();
  char storageState[24];
  char TheFile[16];
  bool ReadSupported, WriteSupported, FileIsGood;
};
extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
struct IteratorBase {
  ~IteratorBase() {}
};
template <class T> struct ArrayIterator : IteratorBase {
  T *current;
  ArrayIterator(T *p) : current(p) {}
  T &operator*() const { return *current; }
  T *operator->() const { return current; }
  void operator++() { ++current; }
  bool operator!=(const ArrayIterator &p) const { return current != p.current; }
};
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  BSScrapArray() {
    heap = 0;
    data = 0;
    capacity = 0;
    BSTArrayBase_ctor(this);
  }
  ~BSScrapArray() {
    if (data) {
      T *p = static_cast<T *>(data);
      if (size) {
        size_t n = size;
        do {
          p->~T();
          ++p;
        } while (--n);
      }
      Deallocate();
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  typedef ArrayIterator<T> Iterator;
  Iterator begin() const {
    T *p = static_cast<T *>(data);
    if (!size)
      p = 0;
    return p;
  }
  Iterator end() const {
    T *p = 0;
    if (size)
      p = static_cast<T *>(data) + size;
    return p;
  }
};
extern const void *BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[], *BSTArrayBase_IAllocatorFunctor_vftable[];
template <class T> struct HeapArray : BSTArrayHeapAllocator, BSTArrayBase {
  typedef ArrayIterator<T> Iterator;
  Iterator begin() const {
    T *p = static_cast<T *>(data);
    if (!size)
      p = 0;
    return p;
  }
  Iterator end() const {
    T *p = size == 0 ? 0 : static_cast<T *>(data) + size;
    return p;
  }
  __forceinline void AddUnique(const T &item) throw() {
    const unsigned count = size;
    unsigned found = ~0u;
    for (unsigned i = 0; i < count && found == ~0u; ++i)
      if (static_cast<T *>(data)[i].data == item.data)
        found = i;
    if (found == ~0u) {
      struct Functor {
        const void **vtable;
        BSTArrayHeapAllocator *allocator;
      } f = {BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable, this};
      unsigned i = AddUninitialized(reinterpret_cast<IAllocatorFunctor &>(f),
                                    capacity, sizeof(T));
      f.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
      if (i != ~0u)
        new (static_cast<T *>(data) + i) T(item);
    }
  }
};
struct BlacklistEntry {
  const char *name;
  unsigned __int64 modId;
};
extern HeapArray<BlacklistEntry> ModManager_BlacklistedModsA;
extern HeapArray<BSFixedString> ModManager_BlacklistedPluginFiles;
extern Value ModManager_BlacklistedMods, ModManager_LibraryPluginArray, ModManager_ManagerObj;
extern void ModManager_UninstallMod_NoUpdate(Value &) throw();
extern void ModManagerPluginUtility_GetManifestFilepath(Value &, BSFixedString &) throw();
extern void ModManagerPluginUtility_GetPluginFilesFromManifest(const BSSystemFileStorage &,
                          BSScrapArray<BSFixedString> &) throw();
class TESFile;
class TESDataHandler {
public:
  TESFile *GetListFile(const char *) throw();
};
extern TESDataHandler *BSTSingletonSDMBase_pinstanceS_17;
extern bool ModManager_CanInstallPlugin(TESFile *) throw();
extern void ModManager_PopulateLibraryPluginList() throw();
extern void ModManager_SetLoadedPlugins(bool) throw();
namespace ModManager {
// src: PC_PDB_2019 0x140b6c9f0
void UninstallBlacklistedMods() {
  bool changed = false;
  for (BlacklistEntry &entry : ModManager_BlacklistedModsA) {
    Value modDataObj, isInstalledVal;
    if (ModManager_BlacklistedMods.GetMember(entry.name ? entry.name : "", &modDataObj)) {
      if (modDataObj.GetMember("installed", &isInstalledVal) &&
          isInstalledVal.GetType() == 2 && isInstalledVal.GetBool()) {
        ModManager_UninstallMod_NoUpdate(modDataObj);
        changed = true;
      }
      BSFixedString strmanifestName;
      ModManagerPluginUtility_GetManifestFilepath(modDataObj, strmanifestName);
      BSSystemFileStorage manifestFile(strmanifestName.QString(), 0, 0);
      if (manifestFile.IsGood()) {
        BSScrapArray<BSFixedString> pluginFiles;
        ModManagerPluginUtility_GetPluginFilesFromManifest(manifestFile, pluginFiles);
        for (const BSFixedString &file : pluginFiles)
          ModManager_BlacklistedPluginFiles.AddUnique(file);
      }
    }
    Value pluginDataEntry, dataModObj, pluginNameVal, installedVal;
    unsigned count = ModManager_LibraryPluginArray.GetType() == 9
                         ? Scaleform_GFx_Value_ObjectInterface_GetArraySize(ModManager_LibraryPluginArray.pObjectInterface,
                                         ModManager_LibraryPluginArray.mValue.pData)
                         : 0;
    for (unsigned i = 0; i < count; ++i) {
      Scaleform_GFx_Value_ObjectInterface_GetElement(ModManager_LibraryPluginArray.pObjectInterface, ModManager_LibraryPluginArray.mValue.pData,
                    i, &pluginDataEntry);
      pluginDataEntry.GetMember("filename", &pluginNameVal);
      pluginDataEntry.GetMember("dataObj", &dataModObj);
      if (dataModObj.GetType() != 0 &&
          !ModManager_CanInstallPlugin(
              BSTSingletonSDMBase_pinstanceS_17->GetListFile(pluginNameVal.GetString())) &&
          dataModObj.GetMember("installed", &installedVal) &&
          installedVal.GetBool()) {
        ModManager_UninstallMod_NoUpdate(dataModObj);
        Scaleform_GFx_Value_ObjectInterface_Invoke(ModManager_ManagerObj.pObjectInterface,
                      ModManager_ManagerObj.mValue.pData, 0, "onDataObjectChange",
                      &dataModObj, 1, ModManager_ManagerObj.IsDisplayObject());
        changed = true;
      }
    }
  }
  if (changed) {
    ModManager_PopulateLibraryPluginList();
    ModManager_SetLoadedPlugins(true);
  }
}
} // namespace ModManager
}   // namespace ns_ModManager_UninstallBlacklistedMods

// @f4 0x140b6d030
namespace ns_ModManager_IsModBlacklisted {
// A position in a BSTArray.  src: PC_PDB_2019 (class name; the game passes it by address, so it has a copy
// constructor)
template <class T>
class BSTArrayIterator {
public:
    BSTArrayIterator(T* item) : current(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : current(other.current) {}
    ~BSTArrayIterator() {}
    T& operator*() const { return *current; }
    BSTArrayIterator& operator++()
    {
        ++current;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return current != other.current; }
    T* current;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;
    iterator begin()
    {
        T* item = static_cast<T*>(data);
        if (!size) {
            item = 0;
        }
        return iterator(item);
    }
    iterator end()
    {
        T* item;
        if (!size) {
            item = 0;
        } else {
            item = static_cast<T*>(data) + size;
        }
        return iterator(item);
    }
};

class DynamicMemoryManagementPol;
// The engine's string.  src: PC_PDB_2019 (class name and layout)
template <class C, int N, class Policy>
class BSStringT {
public:
    const C* c_str() const { return pString ? pString : ""; }
    C* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};
typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

// The mod manager menu's functions.  src: PC_PDB_2019 (namespace name)
namespace ModManager {
    // The content ids of the mods that may not be installed.  src: reasoned
    extern BSTArray<BSString> ModManager_BlacklistedModsA;

    // src: PC_PDB_2019 (bound name)
    bool IsModBlacklisted(const char* strContentId);
}

// Whether the mod's content id is on the blacklist.  src: PC_PDB_2019 0x140b6d030
bool ModManager::IsModBlacklisted(const char* strContentId)
{
    bool found = false;
    for (BSTArray<BSString>::iterator it = ModManager_BlacklistedModsA.begin(), end = ModManager_BlacklistedModsA.end(); it != end; ++it) {
        found = strcmp((*it).c_str(), strContentId) == 0;
        if (found) {
            break;
        }
    }
    return found;
}
}   // namespace ns_ModManager_IsModBlacklisted

// @f4 0x140b6d0c0
namespace ns_ModManager_LoadThumbnail {
namespace Scaleform
{
namespace GFx
{
class Value
{
public:
    class ObjectInterface
    {
    public:
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const throw();
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject) throw();
        void ObjectRelease(Value* value, void* data) throw();
    };

    Value() throw() : interface(0), type(0) {}
    explicit Value(uint32_t number) throw() : interface(0), type(4) { data.uintValue = number; }

    ~Value() throw()
    {
        if (IsManaged()) {
            interface->ObjectRelease(this, data.object);
            interface = 0;
        }
        type = 0;
    }

    bool IsManaged() const throw() { return (type >> 6) & 1; }
    bool IsDisplayObject() const throw() { return (type & 0x8f) == 10; }
    const char* GetString() const throw() { return IsManaged() ? *data.managedString : data.string; }
    uint32_t GetUInt() const throw() { return data.uintValue; }

    bool GetMember(const char* name, Value* value) const throw()
    {
        return interface->GetMember(data.object, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value) throw()
    {
        return interface->SetMember(data.object, name, value, IsDisplayObject());
    }

private:
    ObjectInterface* interface;
    uint32_t type;
    union {
        void* object;
        const char* string;
        const char** managedString;
        uint32_t uintValue;
    } data;
    uint64_t dataAux;
};
}
}

namespace BSPlatform
{
    enum BNetResult
    {
        BNET_NONE = 0x145,
    };
}

// Engine string: heap buffer plus length and capacity.  src: PDB 1.10.155
struct BSStringT
{
    BSStringT() throw() : string(0), length(0), capacity(0) {}

    char* string;       // 0x00
    uint16_t length;    // 0x08
    uint16_t capacity;  // 0x0a
};

void* AllocateDefaultAlignedBytes(size_t size) throw();

namespace ModManager
{
    enum ASYNC_REQUEST_TYPE
    {
        ART_DOWNLOAD_IMAGE = 0x13,
    };

    // src: PDB 1.10.155 (CreationClub::AsyncModRequest layout)
    class AsyncModRequest
    {
    public:
        AsyncModRequest(ASYNC_REQUEST_TYPE type, const char* affectedContentID) throw()
            : id(0), type(type), result(BSPlatform::BNET_NONE), affectedContentID(affectedContentID) {}
        virtual ~AsyncModRequest() throw();

        uint64_t id;                        // 0x08
        ASYNC_REQUEST_TYPE type;            // 0x10
        BSPlatform::BNetResult result;      // 0x14
        const char* affectedContentID;      // 0x18
    };

    class DownloadImageRequest : public AsyncModRequest
    {
    public:
        static void* operator new(size_t size) throw() { return AllocateDefaultAlignedBytes(size); }
        static void operator delete(void* block) throw();

        explicit DownloadImageRequest(const char* contentID) throw()
            : AsyncModRequest(ART_DOWNLOAD_IMAGE, contentID), buffer(0), size(0), reserved(0) {}
        virtual ~DownloadImageRequest() throw();

        BSStringT textureName;      // 0x20
        void* buffer;               // 0x30
        uint32_t size;              // 0x38
        uint32_t reserved;          // 0x3c
    };
}

struct ThumbnailImage
{
    char pad00[0x18];
    uint32_t loadState;     // 0x18
    uint32_t refCount;      // 0x1c
};

typedef std::function<void (BSPlatform::BNetResult, uint64_t)> BNetRequestCallback;

extern void* BSTSingletonSDMBase_pinstanceS_256;

ThumbnailImage* ModManager_GetDownloadedTexture(const char* textureName) throw();
void BSStringT_char_1_DynamicMemoryManagementPol_Set(BSStringT* string, const char* text, uint32_t length) throw();
void* operator_new_array(uint32_t size) throw();
void ModManager_StandardBnetCallbackFn(BSPlatform::BNetResult result, uint64_t id);
uint64_t BSPlatform_BSBethesdaPlatform_DownloadImageAsync(void* platform, const char* url, void* buffer, uint32_t size, BNetRequestCallback callback) throw();
void ModManager_AddAsyncRequest_NoCreate(ModManager::DownloadImageRequest* request) throw();

void ModManager_LoadThumbnail(Scaleform::GFx::Value& entry)
{
    Scaleform::GFx::Value contentId;
    Scaleform::GFx::Value textureName;
    Scaleform::GFx::Value thumbnailURL;
    Scaleform::GFx::Value thumbnailSize;
    if (entry.GetMember("contentId", &contentId) && entry.GetMember("thumbnailURL", &thumbnailURL)
        && entry.GetMember("thumbnailSize", &thumbnailSize))
    {
        ThumbnailImage* image;
        if (entry.GetMember("imageTextureName", &textureName)
            && (image = ModManager_GetDownloadedTexture(textureName.GetString())) != 0)
        {
            ++image->refCount;
            image->loadState = 1;
            entry.SetMember("imageLoadState", Scaleform::GFx::Value(2));
        }
        else
        {
            ModManager::DownloadImageRequest* request = new ModManager::DownloadImageRequest(contentId.GetString());
            BSStringT_char_1_DynamicMemoryManagementPol_Set(&request->textureName, textureName.GetString(), 0);
            request->size = thumbnailSize.GetUInt();
            request->buffer = operator_new_array(thumbnailSize.GetUInt());
            request->id = BSPlatform_BSBethesdaPlatform_DownloadImageAsync(BSTSingletonSDMBase_pinstanceS_256, thumbnailURL.GetString(), request->buffer, thumbnailSize.GetUInt(),
                                        BNetRequestCallback(ModManager_StandardBnetCallbackFn));
            ModManager_AddAsyncRequest_NoCreate(request);
            entry.SetMember("imageLoadState", Scaleform::GFx::Value(1));
        }
    }
}
}   // namespace ns_ModManager_LoadThumbnail

// @f4 0x140b6d420
#pragma push_macro("SF_INLINE")
namespace ns_ModManager_LoadDetailedImage {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Instance_cbuffer;
    }

    // MemoryManager::Allocate  src: PC_PDB_2019 (bound name)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    // MemoryManager::Deallocate  // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* instance, unsigned int* state);

    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager MemoryManager_Instance_cbuffer;
    static unsigned int MemoryManager_Instance_uiinitFence;
};

// Scaleform's own inline marker (Kernel/SF_Types.h: __forceinline under MSVC).  src: modding community (Scaleform SDK)
#define SF_INLINE __forceinline

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_Number = 5,
        VT_UInt = 4,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        unsigned int UIValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool GetElement(void* data, unsigned int index, Value* value) const;
        unsigned int GetArraySize(void* data) const;
        bool RemoveElements(void* data, unsigned int index, int count);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(double v) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    Value& operator=(const Value& src)
    {
        if (this != &src) {
            if (IsManagedValue()) {
                ReleaseManagedValue();
            }
            Type = src.Type;
            mValue = src.mValue;
            DataAux = src.DataAux;
            if (src.IsManagedValue()) {
                AcquireManagedValue(src);
            }
        }
        return *this;
    }
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsBool() const { return GetType() == VT_Boolean; }
    bool IsString() const { return GetType() == VT_String; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool GetBool() const { return mValue.BValue; }
    double GetNumber() const { return mValue.NValue; }
    unsigned int GetUInt() const { return mValue.UIValue; }
    SF_INLINE const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    bool GetElement(unsigned int index, Value* value) const
    {
        return pObjectInterface->GetElement(mValue.pData, index, value);
    }
    unsigned int GetArraySize() const { return pObjectInterface->GetArraySize(mValue.pData); }
    bool RemoveElements(unsigned int index, int count = -1)
    {
        return pObjectInterface->RemoveElements(mValue.pData, index, count);
    }
    bool RemoveElement(unsigned int index) { return RemoveElements(index, 1); }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

}  // namespace GFx
}  // namespace Scaleform

// src: PC_PDB_2019 (bound name)
void* AllocateDefaultAlignedBytes(size_t size);

class DynamicMemoryManagementPol;
// The engine's string.  src: PC_PDB_2019 (class name and layout)
template <class C, int N, class Policy>
class BSStringT {
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
    // src: PC_PDB_2019 (bound name)
    bool Set(const C* string, uint64_t length);
    C* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};
typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

namespace BSPlatform {
    // The result of a Bethesda.net request.  src: PC_PDB_2019 (enum name)
    enum BNetResult {
        kResultPending = 0x145,
    };

    // The Bethesda.net platform.  src: PC_PDB_2019 (class name)
    class BSBethesdaPlatform {
    public:
        // src: PC_PDB_2019 (bound name)
        uint64_t DownloadImageAsync(const char* url, unsigned char* buffer, uint64_t size,
            std::function<void (BNetResult, uint64_t)> callback);
    };
}

// The platform singleton.  src: reasoned
extern BSPlatform::BSBethesdaPlatform* BSTSingletonSDMBase_pinstanceS_256;

// The mod manager menu's functions.  src: PC_PDB_2019 (namespace name)
namespace ModManager {
    // What a pending request was for.  src: PC_PDB_2019 (enum name); value src: reasoned
    enum ASYNC_REQUEST_TYPE : unsigned int {
        kDownloadDetailedImage = 20,
    };

    // A request waiting for Bethesda.net.  src: PC_PDB_2019 (struct name); layout src: PC_PDB_2019
    struct AsyncModRequest {
        static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
        static void operator delete(void* block) { MemoryManager::GetSingleton().Deallocate(block, false); }
        AsyncModRequest(ASYNC_REQUEST_TYPE type, uint64_t handle, const char* contentId)
            : _ID(handle), _Type(type), _Result(BSPlatform::kResultPending), _AffectedContentID(contentId)
        {
        }
        virtual ~AsyncModRequest();
        uint64_t _ID;
        ASYNC_REQUEST_TYPE _Type;
        BSPlatform::BNetResult _Result;
        const char* _AffectedContentID;
    };

    // A request for an image.  src: PC_PDB_2019 (struct name); layout src: reasoned (the inlined constructor)
    struct DownloadImageRequest : AsyncModRequest {
        DownloadImageRequest(ASYNC_REQUEST_TYPE type, const char* contentId)
            : AsyncModRequest(type, 0, contentId), buffer(0), size(0), pad3C(0)
        {
        }
        virtual ~DownloadImageRequest();
        BSString textureName;   // +20
        unsigned char* buffer;  // +30
        unsigned int size;      // +38
        unsigned int pad3C;
    };

    // A texture downloaded for the menu.  src: PC_PDB_2019 (class name and layout)
    class DownloadedTextureData {
    public:
        // How the texture is used.  src: PC_PDB_2019 (enum name); value src: reasoned
        enum USAGE {
            kInUse = 1,
        };
        uint8_t pad00[0x18];
        USAGE _Usage;               // +18
        unsigned int _UserCount;    // +1C
        unsigned int _CurrAge;      // +20
    };

    // src: PC_PDB_2019 (bound names)
    void AddAsyncRequest_NoCreate(AsyncModRequest* request);
    DownloadedTextureData* GetDownloadedTexture(const char* name);
    void StandardBnetCallbackFn(BSPlatform::BNetResult result, uint64_t handle);
    void LoadDetailedImage(Scaleform::GFx::Value& arDataObj, const char* astrContentId);
}

// Shows one of a mod's detail images: reuses the texture when it is already downloaded, otherwise starts the
// download.  src: PC_PDB_2019 0x140b6d420
void ModManager::LoadDetailedImage(Scaleform::GFx::Value& arDataObj, const char* astrContentId)
{
    Scaleform::GFx::Value imageTextureName;
    Scaleform::GFx::Value imageURL;
    Scaleform::GFx::Value imageSize;
    if (arDataObj.GetMember("imageURL", &imageURL) && arDataObj.GetMember("imageSize", &imageSize)) {
        DownloadedTextureData* texture;
        if (arDataObj.GetMember("imageTextureName", &imageTextureName)
            && (texture = GetDownloadedTexture(imageTextureName.GetString())) != 0) {
            ++texture->_UserCount;
            texture->_Usage = DownloadedTextureData::kInUse;
            arDataObj.SetMember("imageLoadState", Scaleform::GFx::Value(2u));
        } else {
            DownloadImageRequest* request = new DownloadImageRequest(kDownloadDetailedImage, astrContentId);
            request->textureName.Set(imageTextureName.GetString(), 0);
            request->size = imageSize.GetUInt();
            request->buffer = new unsigned char[imageSize.GetUInt()];
            request->_ID = BSTSingletonSDMBase_pinstanceS_256->DownloadImageAsync(imageURL.GetString(), request->buffer, request->size,
                StandardBnetCallbackFn);
            AddAsyncRequest_NoCreate(request);
            arDataObj.SetMember("imageLoadState", Scaleform::GFx::Value(1u));
        }
    }
}
}   // namespace ns_ModManager_LoadDetailedImage
#pragma pop_macro("SF_INLINE")

// @f4 0x140b6d750
#pragma push_macro("SF_INLINE")
namespace ns_ModManager_UnregisterImage {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Instance_cbuffer;
    }

    // MemoryManager::Allocate  src: PC_PDB_2019 (bound name)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    // MemoryManager::Deallocate  // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* instance, unsigned int* state);

    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager MemoryManager_Instance_cbuffer;
    static unsigned int MemoryManager_Instance_uiinitFence;
};

// Scaleform's own inline marker (Kernel/SF_Types.h: __forceinline under MSVC).  src: modding community (Scaleform SDK)
#define SF_INLINE __forceinline

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_UInt = 4,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        unsigned int UIValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool GetElement(void* data, unsigned int index, Value* value) const;
        unsigned int GetArraySize(void* data) const;
        bool RemoveElements(void* data, unsigned int index, int count);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    Value& operator=(const Value& src)
    {
        if (this != &src) {
            if (IsManagedValue()) {
                ReleaseManagedValue();
            }
            Type = src.Type;
            mValue = src.mValue;
            DataAux = src.DataAux;
            if (src.IsManagedValue()) {
                AcquireManagedValue(src);
            }
        }
        return *this;
    }
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsBool() const { return GetType() == VT_Boolean; }
    bool IsString() const { return GetType() == VT_String; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool GetBool() const { return mValue.BValue; }
    SF_INLINE const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    bool GetElement(unsigned int index, Value* value) const
    {
        return pObjectInterface->GetElement(mValue.pData, index, value);
    }
    unsigned int GetArraySize() const { return pObjectInterface->GetArraySize(mValue.pData); }
    bool RemoveElements(unsigned int index, int count = -1)
    {
        return pObjectInterface->RemoveElements(mValue.pData, index, count);
    }
    bool RemoveElement(unsigned int index) { return RemoveElements(index, 1); }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

}  // namespace GFx
}  // namespace Scaleform

// The engine's reader-writer lock.  src: PC_PDB_2019 (class name)
class BSReadWriteLock {
public:
    // src: PC_PDB_2019 (bound names)
    void LockForWrite();
    void UnlockWrite();
    uint32_t threadID;
    int lockValue;
};

// A position in a BSTArray.  src: PC_PDB_2019 (class name; the game passes it by address, so it has a copy
// constructor)
template <class T>
class BSTArrayIterator {
public:
    BSTArrayIterator(T* item) : current(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : current(other.current) {}
    ~BSTArrayIterator() {}
    T& operator*() const { return *current; }
    BSTArrayIterator& operator++()
    {
        ++current;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return current != other.current; }
    T* current;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;
    iterator begin()
    {
        T* item = static_cast<T*>(data);
        if (!size) {
            item = 0;
        }
        return iterator(item);
    }
    iterator end()
    {
        T* item;
        if (!size) {
            item = 0;
        } else {
            item = static_cast<T*>(data) + size;
        }
        return iterator(item);
    }
};

namespace BSPlatform {
    // The Bethesda.net platform.  src: PC_PDB_2019 (class name)
    class BSBethesdaPlatform {
    public:
        // src: PC_PDB_2019 (bound name)
        void CancelRequest(uint64_t handle);
    };
}

// The platform singleton.  src: reasoned
extern BSPlatform::BSBethesdaPlatform* BSTSingletonSDMBase_pinstanceS_256;

// The mod manager menu's functions.  src: PC_PDB_2019 (namespace name)
namespace ModManager {
    // What a pending request was for.  src: PC_PDB_2019 (enum name)
    enum ASYNC_REQUEST_TYPE {
        kLoadThumbnail = 0x13,
        kLoadImage = 0x14,
    };

    // A request waiting for Bethesda.net.  src: PC_PDB_2019 (struct name); layout src: reasoned
    struct AsyncModRequest {
        virtual ~AsyncModRequest();
        uint64_t handle;
        ASYNC_REQUEST_TYPE type;
        uint32_t result;
        const char* contentId;
    };

    // A request for an image.  src: reasoned (the state at +0x3c)
    struct ImageRequest : AsyncModRequest {
        uint8_t pad20[0x1c];
        uint32_t state;
    };

    // A texture downloaded for the menu.  src: PC_PDB_2019 (class name); layout src: reasoned
    class DownloadedTextureData {
    public:
        uint8_t pad00[0x18];
        uint32_t state;      // +18
        uint32_t refCount;   // +1C
    };

    // The pending requests and their lock.  src: reasoned
    extern BSTArray<AsyncModRequest*> ModManager_AsyncRequestLog;
    extern BSReadWriteLock ModManager_AsyncLogLock;

    // src: PC_PDB_2019 (bound names)
    DownloadedTextureData* GetDownloadedTexture(const char* name);
    void UnregisterImage(Scaleform::GFx::Value& arDataObj);
}

// Drops one use of an image's texture, and cancels the download of that image if one is waiting.
// src: PC_PDB_2019 0x140b6d750
void ModManager::UnregisterImage(Scaleform::GFx::Value& arDataObj)
{
    Scaleform::GFx::Value textureName;
    arDataObj.GetMember("imageTextureName", &textureName);
    if (textureName.IsString()) {
        DownloadedTextureData* texture = GetDownloadedTexture(textureName.GetString());
        if (texture) {
            if (texture->refCount) {
                --texture->refCount;
            }
            if (texture->refCount == 0) {
                texture->state = 2;
            }
        }
        ModManager_AsyncLogLock.LockForWrite();
        bool found = false;
        for (BSTArray<AsyncModRequest*>::iterator it = ModManager_AsyncRequestLog.begin(); !found && it != ModManager_AsyncRequestLog.end(); ++it) {
            if ((*it)->type == kLoadThumbnail || (*it)->type == kLoadImage) {
                if (!_stricmp((*it)->contentId, textureName.GetString())) {
                    BSTSingletonSDMBase_pinstanceS_256->CancelRequest((*it)->handle);
                    found = true;
                    static_cast<ImageRequest*>(*it)->state = 4;
                }
            }
        }
        ModManager_AsyncLogLock.UnlockWrite();
    }
}
}   // namespace ns_ModManager_UnregisterImage
#pragma pop_macro("SF_INLINE")

// @f4 0x140b6ddf0
#pragma push_macro("SF_INLINE")
namespace ns_ModManager_CloseModManager {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Instance_cbuffer;
    }

    // MemoryManager::Allocate  src: PC_PDB_2019 (bound name)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    // MemoryManager::Deallocate  // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* instance, unsigned int* state);

    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager MemoryManager_Instance_cbuffer;
    static unsigned int MemoryManager_Instance_uiinitFence;
};

// Scaleform's own inline marker (Kernel/SF_Types.h: __forceinline under MSVC).  src: modding community (Scaleform SDK)
#define SF_INLINE __forceinline

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Null = 1,
        VT_Boolean = 2,
        VT_UInt = 4,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        unsigned int UIValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool GetElement(void* data, unsigned int index, Value* value) const;
        unsigned int GetArraySize(void* data) const;
        bool RemoveElements(void* data, unsigned int index, int count);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    Value& operator=(const Value& src)
    {
        if (this != &src) {
            if (IsManagedValue()) {
                ReleaseManagedValue();
            }
            Type = src.Type;
            mValue = src.mValue;
            DataAux = src.DataAux;
            if (src.IsManagedValue()) {
                AcquireManagedValue(src);
            }
        }
        return *this;
    }
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsBool() const { return GetType() == VT_Boolean; }
    bool IsString() const { return GetType() == VT_String; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool GetBool() const { return mValue.BValue; }
    SF_INLINE const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    bool GetElement(unsigned int index, Value* value) const
    {
        return pObjectInterface->GetElement(mValue.pData, index, value);
    }
    unsigned int GetArraySize() const { return pObjectInterface->GetArraySize(mValue.pData); }
    bool RemoveElements(unsigned int index, int count = -1)
    {
        return pObjectInterface->RemoveElements(mValue.pData, index, count);
    }
    bool RemoveElement(unsigned int index) { return RemoveElements(index, 1); }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }

    void SetNull() { ChangeType(VT_Null); }
    void ChangeType(ValueType type)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = type;
    }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

}  // namespace GFx
}  // namespace Scaleform

// The engine's reader-writer lock.  src: PC_PDB_2019 (class name)
class BSReadWriteLock {
public:
    // src: PC_PDB_2019 (bound names)
    void LockForWrite();
    void UnlockWrite();
    uint32_t threadID;
    volatile int lockValue;
};

template <class T>
class BSTArrayIterator {
public:
    BSTArrayIterator(T* item) : current(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : current(other.current) {}
    ~BSTArrayIterator() {}
    T& operator*() const { return *current; }
    BSTArrayIterator& operator++()
    {
        ++current;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return current != other.current; }
    T* current;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;
    iterator begin()
    {
        T* item = static_cast<T*>(data);
        if (!size) {
            item = 0;
        }
        return iterator(item);
    }
    iterator end()
    {
        T* item;
        if (!size) {
            item = 0;
        } else {
            item = static_cast<T*>(data) + size;
        }
        return iterator(item);
    }
    void clear()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
};

namespace BSPlatform {
    // The Bethesda.net service.  src: PC_PDB_2019 (class name)
    class BSBethesdaPlatform {
    public:
        // src: PC_PDB_2019 (bound name)
        void CancelRequest(uint64_t aID);
    };
}
// The Bethesda.net service object.  src: PC_PDB_2019 (BSPlatform::BSBethesdaPlatform* pinstanceS)
extern BSPlatform::BSBethesdaPlatform* BSTSingletonSDMBase_pinstanceS_256;

// The game's input map.  src: PC_PDB_2019 (class name)
class ControlMap {
public:
    // src: PC_PDB_2019 (bound name)
    void SetTextEntryMode(bool enable);
};
// The input map singleton.  src: PC_PDB_2019 (ControlMap* pinstanceS)
extern ControlMap* BSTSingletonSDMBase_pinstanceS_84;

// A receiver of a message box's answer.  src: PC_PDB_2019 (class name)
class IMessageBoxCallback {
public:
    virtual ~IMessageBoxCallback();
};

// How a message box warns.  src: PC_PDB_2019 (enum name)
enum WARNING_TYPES {
    kWarning_ModManager = 0x14,
};

// Shows the game's message boxes.  src: PC_PDB_2019 (class name)
class MessageMenuManager {
public:
    // src: PC_PDB_2019 (bound name)
    void CreateOKMessage(const char* title, const char* body, IMessageBoxCallback* callback, WARNING_TYPES type, bool flag);
};
// The message box singleton.  src: PC_PDB_2019 (MessageMenuManager* pinstanceS)
extern MessageMenuManager* BSTSingletonSDMBase_pinstanceS_39;

// How many frames a released image waits before it is freed.  src: PC_PDB_2019 (setting name)
extern SettingT<INISettingCollection> uNumFramesBeforeImageRelease;

// The mod manager menu's functions.  src: PC_PDB_2019 (namespace name)
namespace ModManager {
    // A request waiting for Bethesda.net.  src: PC_PDB_2019 (struct name and layout)
    struct AsyncModRequest {
        virtual ~AsyncModRequest();
        uint64_t _ID;
    };

    // Resets the game after the mods changed, once the user confirms.  src: PC_PDB_2019 (class name); layout src:
    // reasoned (0x10 bytes)
    class ModsChanged_ConfirmResetCallback : public IMessageBoxCallback {
    public:
        static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
        static void operator delete(void* block) { MemoryManager::GetSingleton().Deallocate(block, false); }
        ModsChanged_ConfirmResetCallback() : answer(0) {}
        int answer;
    };

    // The menu's locks, request lists, movie values and state.  src: reasoned
    extern BSReadWriteLock ModManager_AsyncLogLock;
    extern BSReadWriteLock ModManager_LoadImageLock;
    extern BSTArray<AsyncModRequest*> ModManager_AsyncRequestLog;
    extern BSTArray<AsyncModRequest*> ModManager_PendingRequests;
    extern BSTArray<void*> ModManager_PendingImageLoads;
    extern Scaleform::GFx::Value ModManager_ManagerObj;
    extern Scaleform::GFx::Value ModManager_LoginObj;
    extern Scaleform::GFx::Value ModManager_LibraryPluginArray;
    extern Scaleform::GFx::Value ModManager_ModsCategoryArray;
    extern Scaleform::GFx::Value ModManager_ModsDataMap;
    extern Scaleform::GFx::Value ModManager_BlacklistedMods;
    extern int ModManager_ModDataInitState;
    extern unsigned int ModManager_NumFramesBeforeImageRelease;
    extern unsigned int ModManager_QueuedActions;
    extern bool ModManager_ChangedPluginOrder;

    // src: PC_PDB_2019 (bound name)
    void CloseModManager();
}

// Cancels and frees every request, drops the menu's movie values and, when the plugins changed, asks the user to
// reset the game.  src: PC_PDB_2019 0x140b6ddf0
void ModManager::CloseModManager()
{
    ModManager_AsyncLogLock.LockForWrite();
    ModManager_LoadImageLock.LockForWrite();
    for (BSTArray<AsyncModRequest*>::iterator it = ModManager_AsyncRequestLog.begin(), end = ModManager_AsyncRequestLog.end(); it != end; ++it) {
        BSTSingletonSDMBase_pinstanceS_256->CancelRequest((*it)->_ID);
    }
    for (BSTArray<AsyncModRequest*>::iterator it = ModManager_AsyncRequestLog.begin(), end = ModManager_AsyncRequestLog.end(); it != end; ++it) {
        delete *it;
    }
    ModManager_AsyncRequestLog.clear();
    for (BSTArray<AsyncModRequest*>::iterator it = ModManager_PendingRequests.begin(), end = ModManager_PendingRequests.end(); it != end; ++it) {
        delete *it;
    }
    ModManager_PendingRequests.clear();
    ModManager_PendingImageLoads.clear();
    ModManager_LoadImageLock.UnlockWrite();
    ModManager_AsyncLogLock.UnlockWrite();
    ModManager_LibraryPluginArray.SetNull();
    ModManager_ManagerObj.SetNull();
    ModManager_LoginObj.SetNull();
    ModManager_ModsCategoryArray.SetNull();
    ModManager_ModsDataMap.SetNull();
    ModManager_BlacklistedMods.SetNull();
    BSTSingletonSDMBase_pinstanceS_84->SetTextEntryMode(false);
    ModManager_ModDataInitState = 0;
    ModManager_NumFramesBeforeImageRelease = uNumFramesBeforeImageRelease.uValue.u;
    ModManager_QueuedActions |= 0x10;
    if (ModManager_ChangedPluginOrder) {
        BSTSingletonSDMBase_pinstanceS_39->CreateOKMessage("", "$ChangedMods_ConfirmReset", new ModsChanged_ConfirmResetCallback(),
                                       kWarning_ModManager, false);
        ModManager_ChangedPluginOrder = false;
    }
    ModManager_QueuedActions &= ~4u;
}
}   // namespace ns_ModManager_CloseModManager
#pragma pop_macro("SF_INLINE")

// @f4 0x140b6e220
#pragma push_macro("SF_INLINE")
namespace ns_ModManager_DisableAllMods {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Instance_cbuffer;
    }

    // MemoryManager::Allocate  src: PC_PDB_2019 (bound name)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    // MemoryManager::Deallocate  // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* instance, unsigned int* state);

    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager MemoryManager_Instance_cbuffer;
    static unsigned int MemoryManager_Instance_uiinitFence;
};

// Scaleform's own inline marker (Kernel/SF_Types.h: __forceinline under MSVC).  src: modding community (Scaleform SDK)
#define SF_INLINE __forceinline

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_UInt = 4,
        VT_String = 6,
        VT_Object = 8,
        VT_Array = 9,
        VT_DisplayObject = 10,
        VT_Closure = 11,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        unsigned int UIValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool GetElement(void* data, unsigned int index, Value* value) const;
        unsigned int GetArraySize(void* data) const;
        bool RemoveElements(void* data, unsigned int index, int count);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    Value& operator=(const Value& src)
    {
        if (this != &src) {
            if (IsManagedValue()) {
                ReleaseManagedValue();
            }
            Type = src.Type;
            mValue = src.mValue;
            DataAux = src.DataAux;
            if (src.IsManagedValue()) {
                AcquireManagedValue(src);
            }
        }
        return *this;
    }
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsBool() const { return GetType() == VT_Boolean; }
    bool IsString() const { return GetType() == VT_String; }
    bool IsArray() const { return GetType() == VT_Array; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsObject() const
    {
        return GetType() == VT_Object || GetType() == VT_Array || GetType() == VT_DisplayObject ||
               GetType() == VT_Closure;
    }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool GetBool() const { return mValue.BValue; }
    SF_INLINE const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    bool GetElement(unsigned int index, Value* value) const
    {
        return pObjectInterface->GetElement(mValue.pData, index, value);
    }
    unsigned int GetArraySize() const { return pObjectInterface->GetArraySize(mValue.pData); }
    bool RemoveElements(unsigned int index, int count = -1)
    {
        return pObjectInterface->RemoveElements(mValue.pData, index, count);
    }
    bool RemoveElement(unsigned int index) { return RemoveElements(index, 1); }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

}  // namespace GFx
}  // namespace Scaleform

// A plugin file.  src: PC_PDB_2019 (class name)
class TESFile {
public:
    // src: PC_PDB_2019 (bound name)
    void SetChecked(bool checked);
};
// The game's loaded data.  src: PC_PDB_2019 (class name)
class TESDataHandler {
public:
    // src: PC_PDB_2019 (bound name)
    TESFile* GetListFile(const char* name);
};
// The data handler.  src: PC_PDB_2019 (TESDataHandler* pinstanceS)
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_17;

// The mod manager menu's functions.  src: PC_PDB_2019 (namespace name)
namespace ModManager {
    // The menu's movie root and its library list.  src: reasoned
    extern Scaleform::GFx::Value ModManager_ManagerObj;
    extern Scaleform::GFx::Value ModManager_LibraryPluginArray;

    // src: PC_PDB_2019 (bound names)
    void UninstallMod_NoUpdate(Scaleform::GFx::Value& arModEntry);
    void SetLoadedPlugins(bool refresh);
    void DisableAllMods();
}

// Uninstalls every mod of the library list and unchecks every plain plugin.  src: PC_PDB_2019 0x140b6e220
void ModManager::DisableAllMods()
{
    Scaleform::GFx::Value entry;
    unsigned int count = ModManager_LibraryPluginArray.IsArray() ? ModManager_LibraryPluginArray.GetArraySize() : 0;
    for (unsigned int i = 0; i < count; ++i) {
        Scaleform::GFx::Value dataObj;
        ModManager_LibraryPluginArray.GetElement(i, &entry);
        entry.GetMember("dataObj", &dataObj);
        if (dataObj.IsObject()) {
            UninstallMod_NoUpdate(dataObj);
            ModManager_ManagerObj.Invoke("onDataObjectChange", 0, &dataObj, 1);
        } else {
            Scaleform::GFx::Value filename;
            entry.GetMember("filename", &filename);
            TESFile* file = BSTSingletonSDMBase_pinstanceS_17->GetListFile(filename.GetString());
            if (file) {
                file->SetChecked(false);
            }
            SetLoadedPlugins(true);
        }
    }
    SetLoadedPlugins(true);
}
}   // namespace ns_ModManager_DisableAllMods
#pragma pop_macro("SF_INLINE")

// @f4 0x140b6ec20
#pragma push_macro("SF_INLINE")
namespace ns_ModManager_WaitingOnAsyncTask {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Instance_cbuffer;
    }

    // MemoryManager::Allocate  src: PC_PDB_2019 (bound name)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    // MemoryManager::Deallocate  // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* instance, unsigned int* state);

    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager MemoryManager_Instance_cbuffer;
    static unsigned int MemoryManager_Instance_uiinitFence;
};

// Scaleform's own inline marker (Kernel/SF_Types.h: __forceinline under MSVC).  src: modding community (Scaleform SDK)
#define SF_INLINE __forceinline

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_UInt = 4,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        unsigned int UIValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool GetElement(void* data, unsigned int index, Value* value) const;
        unsigned int GetArraySize(void* data) const;
        bool RemoveElements(void* data, unsigned int index, int count);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    Value& operator=(const Value& src)
    {
        if (this != &src) {
            if (IsManagedValue()) {
                ReleaseManagedValue();
            }
            Type = src.Type;
            mValue = src.mValue;
            DataAux = src.DataAux;
            if (src.IsManagedValue()) {
                AcquireManagedValue(src);
            }
        }
        return *this;
    }
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsBool() const { return GetType() == VT_Boolean; }
    bool IsString() const { return GetType() == VT_String; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool GetBool() const { return mValue.BValue; }
    SF_INLINE const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    bool GetElement(unsigned int index, Value* value) const
    {
        return pObjectInterface->GetElement(mValue.pData, index, value);
    }
    unsigned int GetArraySize() const { return pObjectInterface->GetArraySize(mValue.pData); }
    bool RemoveElements(unsigned int index, int count = -1)
    {
        return pObjectInterface->RemoveElements(mValue.pData, index, count);
    }
    bool RemoveElement(unsigned int index) { return RemoveElements(index, 1); }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

}  // namespace GFx
}  // namespace Scaleform

// The engine's reader-writer lock.  src: PC_PDB_2019 (class name)
class BSReadWriteLock {
public:
    // src: PC_PDB_2019 (bound names)
    void LockForRead();
    void UnlockRead();
    uint32_t threadID;
    int lockValue;
};

// A position in a BSTArray.  src: PC_PDB_2019 (class name; the game passes it by address, so it has a copy
// constructor)
template <class T>
class BSTArrayIterator {
public:
    BSTArrayIterator(T* item) : current(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : current(other.current) {}
    ~BSTArrayIterator() {}
    T& operator*() const { return *current; }
    BSTArrayIterator& operator++()
    {
        ++current;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return current != other.current; }
    T* current;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;
    iterator begin()
    {
        T* item = static_cast<T*>(data);
        if (!size) {
            item = 0;
        }
        return iterator(item);
    }
    iterator end()
    {
        T* item;
        if (!size) {
            item = 0;
        } else {
            item = static_cast<T*>(data) + size;
        }
        return iterator(item);
    }
};

// The mod manager menu's functions.  src: PC_PDB_2019 (namespace name)
namespace ModManager {
    // What a pending request was for.  src: PC_PDB_2019 (enum name)
    enum ASYNC_REQUEST_TYPE {};

    // A request waiting for Bethesda.net.  src: PC_PDB_2019 (struct name); layout src: reasoned
    struct AsyncModRequest {
        virtual ~AsyncModRequest();
        uint64_t handle;
        ASYNC_REQUEST_TYPE type;
        uint32_t result;
        const char* contentId;
    };

    // The pending requests, the requests not sent yet, and their lock.  src: reasoned
    extern BSTArray<AsyncModRequest*> ModManager_AsyncRequestLog;
    extern BSTArray<AsyncModRequest*> ModManager_PendingRequests;
    extern BSReadWriteLock ModManager_AsyncLogLock;

    // src: PC_PDB_2019 (bound name)
    bool WaitingOnAsyncTask(ASYNC_REQUEST_TYPE aType);
}

// Whether a request of the given type is pending or queued.  src: PC_PDB_2019 0x140b6ec20
bool ModManager::WaitingOnAsyncTask(ASYNC_REQUEST_TYPE aType)
{
    ModManager_AsyncLogLock.LockForRead();
    bool found = false;
    for (BSTArray<AsyncModRequest*>::iterator it = ModManager_AsyncRequestLog.begin(); !found && it != ModManager_AsyncRequestLog.end(); ++it) {
        found = *it && (*it)->type == aType;
    }
    for (BSTArray<AsyncModRequest*>::iterator it = ModManager_PendingRequests.begin(); !found && it != ModManager_PendingRequests.end(); ++it) {
        found = *it && (*it)->type == aType;
    }
    ModManager_AsyncLogLock.UnlockRead();
    return found;
}
}   // namespace ns_ModManager_WaitingOnAsyncTask
#pragma pop_macro("SF_INLINE")

// @f4 0x140b6edc0
namespace ns_ModManager_DownloadCallbackFn {
// A string owned by the dictionary entry (only its address is passed on here).
struct BSStringT {
    char* data;
    uint16_t length;
    uint16_t capacity;
};

// One entry of the global name dictionary.  src: ModManager_DownloadCallbackFn
struct DictionaryEntry {
    uint64_t unk00;
    uint64_t key;    // +0x08, the value searched for
    uint32_t unk10;
    int32_t value;   // +0x14, written from the first argument
    uint64_t unk18;
    BSStringT text;  // +0x20, written from the third argument
};

struct BSReadWriteLock {
    BSSpinLock spinLock;
};

extern DictionaryEntry** ModManager_AsyncRequestLog;  // entry table
extern uint32_t ModManager_AsyncRequestLog_iSize;           // entry count
extern BSReadWriteLock ModManager_AsyncLogLock;    // guards the table

void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);  // lock_read
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);  // unlock_read
void BSStringT_char_1_DynamicMemoryManagementPol_Set(BSStringT* text, const char* source, uint32_t length);  // Set

// Holds the read lock for the duration of the lookup.
struct ReadLockScope {
    BSReadWriteLock* lock;

    explicit ReadLockScope(BSReadWriteLock* l) : lock(l) { BSReadWriteLock_LockForRead(l); }
    ~ReadLockScope() { BSReadWriteLock_UnlockRead(lock); }
};

// src: ModManager_DownloadCallbackFn
void ModManager_DownloadCallbackFn(int32_t value, uint64_t key, const char* text) {
    ReadLockScope lock(&ModManager_AsyncLogLock);

    uint32_t index = 0xFFFFFFFF;
    for (uint32_t i = 0; i < ModManager_AsyncRequestLog_iSize && index == 0xFFFFFFFF; ++i) {
        if (ModManager_AsyncRequestLog[i]->key == key)
            index = i;
    }

    if (index != 0xFFFFFFFF) {
        BSStringT_char_1_DynamicMemoryManagementPol_Set(&ModManager_AsyncRequestLog[index]->text, text, 0);
        ModManager_AsyncRequestLog[index]->value = value;
    }
}
}   // namespace ns_ModManager_DownloadCallbackFn

// @f4 0x140b6f2a0
namespace ns_ModManager_ProcessAuthResult {
namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies.  src: modding community (Buffout 4 PDB)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Null = 1,
        VT_Boolean = 2,
        VT_Int = 3,
        VT_UInt = 4,
        VT_Number = 5,
        VT_String = 6,
        VT_StringW = 7,
        VT_Object = 8,
        VT_Array = 9,
        VT_DisplayObject = 10,
        VT_Closure = 11,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F
    };

    // The movie side of a managed value.  src: modding community (Buffout 4 PDB)
    class ObjectInterface {
    public:
        // Scaleform::GFx::Value::ObjectInterface::SetMember  // src: modding community (Buffout 4 PDB)
        bool Scaleform_GFx_Value_ObjectInterface_SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::GetMember  // src: modding community (Buffout 4 PDB)
        bool Scaleform_GFx_Value_ObjectInterface_GetMember(void* data, const char* name, Value* value, bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::Invoke  // src: modding community (Buffout 4 PDB)
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t count,
                           bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::ObjectAddRef  // src: modding community (Buffout 4 PDB)
        void Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: modding community (Buffout 4 PDB)
        void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(Value* value, void* data);
    };

    union ValueUnion {
        int32_t IValue;
        uint32_t UIValue;
        double NValue;
        bool BValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(int32_t v) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = v; }
    Value(uint32_t v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(double v) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }

    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool IsNull() const { return (Type & VTC_TypeMask) == VT_Null; }
    bool IsObject() const
    {
        uint32_t type = Type & VTC_TypeMask;
        return type == VT_Object || type == VT_Array || type == VT_DisplayObject || type == VT_Closure;
    }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    bool GetBool() const { return mValue.BValue; }
    const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    void SetBoolean(bool v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Boolean;
        mValue.BValue = v;
    }

    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(this, mValue.pData);
    }
    void ReleaseManagedValue()
    {
        pObjectInterface->Scaleform_GFx_Value_ObjectInterface_ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->Scaleform_GFx_Value_ObjectInterface_SetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t count)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, count, IsDisplayObject());
    }
    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->Scaleform_GFx_Value_ObjectInterface_GetMember(mValue.pData, name, value, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;  // src: reasoned (copied at +0x18)
};

}  // namespace GFx
}  // namespace Scaleform

// The login movie object.  src: reasoned
extern Scaleform::GFx::Value ModManager_LoginObj;
// The result of the last sign-in (0 when it worked).  src: reasoned
extern int32_t ModManager_AuthResult;

namespace ModManager {
// ModManager::ProcessAuthResult  // src: modding community (Buffout 4 PDB)
bool ProcessAuthResult();

// After a failed sign-in, shows the login screen again with the error; true when the sign-in worked.
bool ProcessAuthResult()
{
    Scaleform::GFx::Value arg("BNET_UNKNOWN_ERROR");
    if (ModManager_AuthResult != 0) {
        ModManager_LoginObj.Invoke("ShowLoginScreen_AfterFailure", 0, &arg, 1);
    }
    return ModManager_AuthResult == 0;
}
}
}   // namespace ns_ModManager_ProcessAuthResult

// @f4 0x140b6f350
#pragma push_macro("SF_INLINE")
namespace ns_ModManager_SteamAuthLoginCallback {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Instance_cbuffer;
    }

    // MemoryManager::Allocate  src: PC_PDB_2019 (bound name)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    // MemoryManager::Deallocate  // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* instance, unsigned int* state);

    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager MemoryManager_Instance_cbuffer;
    static unsigned int MemoryManager_Instance_uiinitFence;
};

// Scaleform's own inline marker (Kernel/SF_Types.h: __forceinline under MSVC).  src: modding community (Scaleform SDK)
#define SF_INLINE __forceinline

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_UInt = 4,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        unsigned int UIValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool GetElement(void* data, unsigned int index, Value* value) const;
        unsigned int GetArraySize(void* data) const;
        bool RemoveElements(void* data, unsigned int index, int count);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    Value& operator=(const Value& src)
    {
        if (this != &src) {
            if (IsManagedValue()) {
                ReleaseManagedValue();
            }
            Type = src.Type;
            mValue = src.mValue;
            DataAux = src.DataAux;
            if (src.IsManagedValue()) {
                AcquireManagedValue(src);
            }
        }
        return *this;
    }
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsBool() const { return GetType() == VT_Boolean; }
    bool IsString() const { return GetType() == VT_String; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool GetBool() const { return mValue.BValue; }
    SF_INLINE const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    bool GetElement(unsigned int index, Value* value) const
    {
        return pObjectInterface->GetElement(mValue.pData, index, value);
    }
    unsigned int GetArraySize() const { return pObjectInterface->GetArraySize(mValue.pData); }
    bool RemoveElements(unsigned int index, int count = -1)
    {
        return pObjectInterface->RemoveElements(mValue.pData, index, count);
    }
    bool RemoveElement(unsigned int index) { return RemoveElements(index, 1); }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

}  // namespace GFx
}  // namespace Scaleform

// The system's platform services (Steam on PC).  src: PC_PDB_2019 (class name)
class BSSystemUtility {
public:
    // BSSystemUtility::QInstance  src: PC_PDB_2019 (bound name)
    static BSSystemUtility& QInstance();
    virtual ~BSSystemUtility();
    // Gives the signed-in user's encrypted app ticket and its size.  src: reasoned (the Steam version stores a buffer
    // and its length)
    virtual void GetEncryptedAppTicket(unsigned char*& ticket, uint64_t& size);
};

namespace BSPlatform {
    // The result of a Bethesda.net request.  src: PC_PDB_2019 (enum name)
    enum BNetResult {
        kResultFailed = 0x142,
        kResultPending = 0x145,
    };

    // The Bethesda.net platform.  src: PC_PDB_2019 (class name)
    class BSBethesdaPlatform {
    public:
        typedef std::function<void (BNetResult, uint64_t)> Callback;
        // src: PC_PDB_2019 (bound name)
        uint64_t LoginSteamAsync(unsigned char* ticket, uint64_t size, Callback callback);
    };
}

// The platform singleton.  src: reasoned
extern BSPlatform::BSBethesdaPlatform* BSTSingletonSDMBase_pinstanceS_256;

// The mod manager menu's functions.  src: PC_PDB_2019 (namespace name)
namespace ModManager {
    // What a pending request was for.  src: PC_PDB_2019 (enum name)
    enum ASYNC_REQUEST_TYPE {
        kLoginSteam = 2,
    };

    // A request waiting for Bethesda.net.  src: PC_PDB_2019 (struct name); layout src: reasoned
    struct AsyncModRequest {
        static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
        static void operator delete(void* block) { MemoryManager::GetSingleton().Deallocate(block, false); }
        AsyncModRequest(ASYNC_REQUEST_TYPE type, uint64_t handle, const char* contentId = 0)
            : handle(handle), type(type), result(BSPlatform::kResultPending), contentId(contentId)
        {
        }
        virtual ~AsyncModRequest();
        uint64_t handle;
        ASYNC_REQUEST_TYPE type;
        BSPlatform::BNetResult result;
        const char* contentId;
    };

    // src: PC_PDB_2019 (bound names)
    void StandardBnetCallbackFn(BSPlatform::BNetResult result, uint64_t handle);
    void AddAsyncRequest_NoCreate(AsyncModRequest* request);
    void ReturnToLoginAfterFailure(BSPlatform::BNetResult result, ASYNC_REQUEST_TYPE type);
    void DoStandardLogin(bool flag);
    void SteamAuthLoginCallback(int result);
}

// Logs in to Bethesda.net with the user's Steam ticket; with no ticket, logs in the standard way.
// src: PC_PDB_2019 0x140b6f350
void ModManager::SteamAuthLoginCallback(int result)
{
    unsigned char* ticket;
    uint64_t ticketSize;
    BSSystemUtility::QInstance().GetEncryptedAppTicket(ticket, ticketSize);
    if (ticket && *ticket) {
        uint64_t handle = BSTSingletonSDMBase_pinstanceS_256->LoginSteamAsync(ticket, ticketSize, StandardBnetCallbackFn);
        if (handle != (uint64_t)-1) {
            AsyncModRequest* request = new AsyncModRequest(kLoginSteam, handle);
            AddAsyncRequest_NoCreate(request);
            if (request) {
                return;
            }
        }
        ReturnToLoginAfterFailure(BSPlatform::kResultFailed, kLoginSteam);
    } else {
        DoStandardLogin(false);
    }
}
}   // namespace ns_ModManager_SteamAuthLoginCallback
#pragma pop_macro("SF_INLINE")

// @f4 0x140b6f470
#pragma push_macro("SF_INLINE")
namespace ns_ModManager_SteamAuthLinkCallback {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Instance_cbuffer;
    }

    // MemoryManager::Allocate  src: PC_PDB_2019 (bound name)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    // MemoryManager::Deallocate  // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* instance, unsigned int* state);

    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager MemoryManager_Instance_cbuffer;
    static unsigned int MemoryManager_Instance_uiinitFence;
};

// Scaleform's own inline marker (Kernel/SF_Types.h: __forceinline under MSVC).  src: modding community (Scaleform SDK)
#define SF_INLINE __forceinline

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_UInt = 4,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        unsigned int UIValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool GetElement(void* data, unsigned int index, Value* value) const;
        unsigned int GetArraySize(void* data) const;
        bool RemoveElements(void* data, unsigned int index, int count);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    Value& operator=(const Value& src)
    {
        if (this != &src) {
            if (IsManagedValue()) {
                ReleaseManagedValue();
            }
            Type = src.Type;
            mValue = src.mValue;
            DataAux = src.DataAux;
            if (src.IsManagedValue()) {
                AcquireManagedValue(src);
            }
        }
        return *this;
    }
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsBool() const { return GetType() == VT_Boolean; }
    bool IsString() const { return GetType() == VT_String; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool GetBool() const { return mValue.BValue; }
    SF_INLINE const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    bool GetElement(unsigned int index, Value* value) const
    {
        return pObjectInterface->GetElement(mValue.pData, index, value);
    }
    unsigned int GetArraySize() const { return pObjectInterface->GetArraySize(mValue.pData); }
    bool RemoveElements(unsigned int index, int count = -1)
    {
        return pObjectInterface->RemoveElements(mValue.pData, index, count);
    }
    bool RemoveElement(unsigned int index) { return RemoveElements(index, 1); }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

}  // namespace GFx
}  // namespace Scaleform

// The system's platform services (Steam on PC).  src: PC_PDB_2019 (class name)
class BSSystemUtility {
public:
    // BSSystemUtility::QInstance  src: PC_PDB_2019 (bound name)
    static BSSystemUtility& QInstance();
    virtual ~BSSystemUtility();
    // Gives the signed-in user's encrypted app ticket and its size.  src: reasoned (the Steam version stores a buffer
    // and its length)
    virtual void GetEncryptedAppTicket(unsigned char*& ticket, uint64_t& size);
};

namespace BSPlatform {
    // The result of a Bethesda.net request.  src: PC_PDB_2019 (enum name)
    enum BNetResult {
        kResultPending = 0x145,
    };

    // The Bethesda.net platform.  src: PC_PDB_2019 (class name)
    class BSBethesdaPlatform {
    public:
        typedef std::function<void (BNetResult, uint64_t)> Callback;
        // src: PC_PDB_2019 (bound name)
        uint64_t LinkSteamAsync(unsigned char* ticket, uint64_t size, Callback callback);
    };
}

// The platform singleton.  src: reasoned
extern BSPlatform::BSBethesdaPlatform* BSTSingletonSDMBase_pinstanceS_256;

// The mod manager menu's functions.  src: PC_PDB_2019 (namespace name)
namespace ModManager {
    // What a pending request was for.  src: PC_PDB_2019 (enum name)
    enum ASYNC_REQUEST_TYPE {
        kLinkSteam = 3,
    };

    // A request waiting for Bethesda.net.  src: PC_PDB_2019 (struct name); layout src: reasoned
    struct AsyncModRequest {
        static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
        static void operator delete(void* block) { MemoryManager::GetSingleton().Deallocate(block, false); }
        AsyncModRequest(ASYNC_REQUEST_TYPE type, uint64_t handle, const char* contentId = 0)
            : handle(handle), type(type), result(BSPlatform::kResultPending), contentId(contentId)
        {
        }
        virtual ~AsyncModRequest();
        uint64_t handle;
        ASYNC_REQUEST_TYPE type;
        BSPlatform::BNetResult result;
        const char* contentId;
    };

    // The menu's movie root and whether it is shown.  src: reasoned
    extern bool ModManager_bLoginNeedsLink;
    extern Scaleform::GFx::Value ModManager_LoginObj;

    // src: PC_PDB_2019 (bound names)
    void StandardBnetCallbackFn(BSPlatform::BNetResult result, uint64_t handle);
    void AddAsyncRequest_NoCreate(AsyncModRequest* request);
    void SteamAuthLinkCallback(int result);
}

// Links the Bethesda.net account to Steam with the user's Steam ticket; with no ticket, shows the login screen with
// an error.  src: PC_PDB_2019 0x140b6f470
void ModManager::SteamAuthLinkCallback(int result)
{
    unsigned char* ticket;
    uint64_t ticketSize;
    BSSystemUtility::QInstance().GetEncryptedAppTicket(ticket, ticketSize);
    if (ticket && *ticket) {
        uint64_t handle = BSTSingletonSDMBase_pinstanceS_256->LinkSteamAsync(ticket, ticketSize, StandardBnetCallbackFn);
        if (handle != (uint64_t)-1) {
            AddAsyncRequest_NoCreate(new AsyncModRequest(kLinkSteam, handle));
        }
    } else if (ModManager_bLoginNeedsLink) {
        Scaleform::GFx::Value args[2];
        args[1] = "FAILED_TO_LINK_TO_STEAM";
        ModManager_LoginObj.Invoke("ShowLoginScreen", 0, args, 2);
    }
}
}   // namespace ns_ModManager_SteamAuthLinkCallback
#pragma pop_macro("SF_INLINE")

// @f4 0x140b6fb70
namespace ns_lambda_9a1c741b_operator_call {
class BSFixedString {
public:
    BSFixedString(const char* name);
    ~BSFixedString();

    const char* data;
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

struct DLCNameFunctor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
extern void BSTArrayBase_ctor(BSTArrayBase* self);
extern void BSTArrayBase_dtor(BSTArrayBase* self);
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* self);

class TESFile {
public:
    bool GetChecked() const;
};

class TESDataHandler {
public:
    TESFile* GetListFile(const char* pname);
    unsigned __int64 GetModFileSize(const char* apPluginName);

    char pad00[0xfb0];
    struct FileNode {
        TESFile* item;
        FileNode* next;
    } fileList;
};

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_17;
extern const char* pBaseESMName;

extern const char* BSstristr_BGSModelMaterialSwap(const char* apString1, const char* apString2);
extern bool BSGameDataSystemUtility_IsDLCMasterOrCCFile(const char* apFilename);
extern bool ModManager_IsPluginBlacklisted(const char* aPluginFileName);
extern bool ModManager_CanInstallPlugin(TESFile* apPluginFile);

namespace Scaleform
{
namespace GFx
{
class Movie;
class Value;

class ObjectInterface
{
public:
    virtual ~ObjectInterface();

    Movie* pMovieRoot;
};

void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(ObjectInterface* self, Value* value, void* data);
bool Scaleform_GFx_Value_ObjectInterface_PushBack(ObjectInterface* self, void* data, const Value& value);
bool Scaleform_GFx_Value_ObjectInterface_SetMember(ObjectInterface* self, void* data, const char* name, const Value& value, bool isDisplayObject);
void Scaleform_GFx_Movie_CreateObject(Movie* movie, Value* value, const char* className, const Value* args, uint32_t argCount);

class Value
{
public:
    enum ValueType
    {
        VT_Undefined = 0,
        VT_Null = 1,
        VT_Boolean = 2,
        VT_Int = 3,
        VT_UInt = 4,
        VT_Number = 5,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0f
    };

    union ValueUnion
    {
        double NValue;
        bool BValue;
        int IValue;
        uint32_t UValue;
        const char* pString;
        void* pData;
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool value) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = value; }
    Value(uint32_t value) : pObjectInterface(0), Type(VT_UInt) { mValue.UValue = value; }
    Value(double value) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = value; }
    ~Value()
    {
        if (IsManagedValue())
            ReleaseManagedValue();
        Type = VT_Undefined;
    }

    bool IsManagedValue() const { return ((static_cast<uint32_t>(Type) >> 6) & 1) != 0; }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    Movie* GetMovie() const { return pObjectInterface->pMovieRoot; }
    void ReleaseManagedValue()
    {
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(pObjectInterface, this, mValue.pData);
        pObjectInterface = 0;
    }
    bool SetMember(const char* name, const Value& value)
    {
        return Scaleform_GFx_Value_ObjectInterface_SetMember(pObjectInterface, mValue.pData, name, value, IsDisplayObject());
    }
    bool PushBack(const Value& value) { return Scaleform_GFx_Value_ObjectInterface_PushBack(pObjectInterface, mValue.pData, value); }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};
}
}

namespace UIUtils
{
void CreateManagedString(Scaleform::GFx::Movie& movie, Scaleform::GFx::Value* value, const char* text);
}
using UIUtils::CreateManagedString;
extern Scaleform::GFx::Value ModManager_LibraryPluginArray;

class DLCNameArray {
public:
    DLCNameArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    ~DLCNameArray() {
        uint32_t n = base.size;
        BSFixedString* items = static_cast<BSFixedString*>(allocator.data);
        if (items) {
            if (n) {
                unsigned __int64 i = n;
                do { items->~BSFixedString(); ++items; } while (--i);
            }
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }
    void Add(const char* name) {
        uint32_t capacity = allocator.capacity;
        DLCNameFunctor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), capacity, 8);
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff)
            new (&static_cast<BSFixedString*>(allocator.data)[index]) BSFixedString(name);
    }
    uint32_t Find(const BSFixedString& value) {
        uint32_t found = 0xffffffff;
        uint32_t n = base.size;
        uint32_t i = 0;
        if (n) {
            BSFixedString* items = static_cast<BSFixedString*>(allocator.data);
            for (; i < n && found == 0xffffffff; ++i, ++items)
                if (items->data == value.data)
                    found = i;
        }
        return found;
    }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// src: PC_PDB_2019 0x140b6fb70
int lambda_9a1c741b_operator_call(void* self, const char* apFilePath)
{
    using Scaleform::GFx::Value;

    const char* apFileName = strrchr(apFilePath, '/') + 1;
    const char* ext = strrchr(apFilePath, '.');
    Value newTextObj;
    Value newTitleObj;
    DLCNameArray unreleasedDLCNames;
    unreleasedDLCNames.Add("DLCNukaWorld.esm");
    unreleasedDLCNames.Add("DLCworkshop02.esm");
    unreleasedDLCNames.Add("DLCworkshop03.esm");
    bool isPlugin = ext && *ext &&
        (_stricmp(ext, ".ESM") == 0 || _stricmp(ext, ".ESP") == 0 || _stricmp(ext, ".ESL") == 0) &&
        !BSstristr_BGSModelMaterialSwap(apFileName, pBaseESMName) && !BSGameDataSystemUtility_IsDLCMasterOrCCFile(apFileName) &&
        unreleasedDLCNames.Find(BSFixedString(apFileName)) == 0xffffffff;
    if (isPlugin) {
        TESFile* file = BSTSingletonSDMBase_pinstanceS_17->GetListFile(apFileName);
        Scaleform_GFx_Movie_CreateObject(ModManager_LibraryPluginArray.GetMovie(), &newTextObj, 0, 0, 0);
        CreateManagedString(*ModManager_LibraryPluginArray.GetMovie(), &newTitleObj, apFileName);
        newTextObj.SetMember("text", newTitleObj);
        newTextObj.SetMember("filename", newTitleObj);
        newTextObj.SetMember("fileSizeDisplay", Value(static_cast<double>(BSTSingletonSDMBase_pinstanceS_17->GetModFileSize(apFileName))));
        if (ModManager_IsPluginBlacklisted(apFileName))
            newTextObj.SetMember("blacklisted", Value(true));
        if (ModManager_CanInstallPlugin(file)) {
            newTextObj.SetMember("checked", Value(file->GetChecked()));
            uint32_t index = 0;
            bool found = false;
            TESDataHandler::FileNode* node = &BSTSingletonSDMBase_pinstanceS_17->fileList;
            while (!found) {
                if (!node) break;
                if (node->item == file)
                    found = true;
                else
                    ++index;
                node = node->next;
            }
            newTextObj.SetMember("sortIndex", Value(index));
        } else {
            newTextObj.SetMember("disabled", Value(true));
            newTextObj.SetMember("checked", Value(false));
        }
        ModManager_LibraryPluginArray.PushBack(newTextObj);
    }
    return 1;
}
}   // namespace ns_lambda_9a1c741b_operator_call

// @f4 0x140b70130
namespace ns_lambda_aab07fd1_operator_call {
namespace Scaleform {
    namespace GFx {
        // src: PC_PDB_2019
        class Value {
        public:
            // src: PC_PDB_2019
            class ObjectInterface {
            public:
                // src: PC_PDB_2019 0x1420a8060
                bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
                // src: PC_PDB_2019 0x1420b9c80
                void ObjectRelease(Value* value, void* data);
            };

            enum {
                kManagedBit = 0x40,
                kTypeMask = 0x8F,
                kDisplayObject = 10
            };

            Value() : objectInterface(0), type(0) {}
            ~Value()
            {
                if (IsManaged()) {
                    objectInterface->ObjectRelease(this, value.data);
                    objectInterface = 0;
                }
                type = 0;
            }

            bool IsManaged() const { return (type & kManagedBit) != 0; }
            bool IsDisplayObject() const { return (type & kTypeMask) == kDisplayObject; }
            bool GetMember(const char* name, Value* member) const
            {
                return objectInterface->GetMember(value.data, name, member, IsDisplayObject());
            }

            ObjectInterface* objectInterface;
            uint32_t type;
            union {
                double number;
                void* data;
            } value;
            uint64_t dataAux;
        };
    }
}

// src: PC_PDB_2019
class BSFixedString {
public:
    // src: PC_PDB_2019 0x141b41e60
    ~BSFixedString();
    // src: PC_PDB_2019 0x141b41fe0
    const char* QString() const;

    void* data;
};

// src: PC_PDB_2019
class ScrapHeap;

// src: PC_PDB_2019
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : heap(0), data(0), capacity(0) {}

    // src: PC_PDB_2019 0x141b114b0
    void Deallocate();

    ScrapHeap* heap;    // 00
    void* data;         // 08
    uint32_t capacity;  // 10
};

BSTArrayBase* BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArrayBase_dtor(BSTArrayBase* base);

// Points at one element of a BSTArray.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator {
public:
    BSTArrayIterator(T* item) : ptr(item) {}
    ~BSTArrayIterator() {}

    T& operator*() const { return *ptr; }
    BSTArrayIterator& operator++()
    {
        ++ptr;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return ptr != other.ptr; }

    T* ptr;
};

// src: PC_PDB_2019
template <class T>
class BSScrapArray {
public:
    BSScrapArray()
    {
        BSTArrayBase_ctor(&base);
    }
    ~BSScrapArray()
    {
        T* items = static_cast<T*>(allocator.data);
        if (items) {
            uint32_t count = base.size;
            for (uint32_t i = 0; i < count; ++i) {
                items[i].~T();
            }
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(base.size == 0 ? 0 : static_cast<T*>(allocator.data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(base.size == 0 ? 0 : static_cast<T*>(allocator.data) + base.size); }

    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18
};

// src: PC_PDB_2019
class BSSystemFile {
public:
    // src: PC_PDB_2019
    enum AccessMode {
        kAccessRead = 0
    };
    // src: PC_PDB_2019
    enum OpenMode {
        kOpenDefault = 0
    };

    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
};

// src: PC_PDB_2019
class BSSystemFileStorage {
public:
    // src: PC_PDB_2019 0x141b62a60
    BSSystemFileStorage(const char* path, BSSystemFile::AccessMode accessMode, BSSystemFile::OpenMode openMode);
    // src: PC_PDB_2019 0x141b62ae0
    virtual ~BSSystemFileStorage();
    // src: PC_PDB_2019 0x141b62b10
    bool IsGood() const;

    uint32_t unk08;     // 08
    uint64_t unk10;     // 10
    uint64_t unk18;     // 18
    BSSystemFile file;  // 20
    uint64_t unk30;     // 30
};

namespace ModManagerPluginUtility {
    // src: PC_PDB_2019 0x140b64670
    void GetPluginFilesFromManifest(const BSSystemFileStorage& storage, BSScrapArray<BSFixedString>& plugins);
}

namespace ModManager {
    // src: PC_PDB_2019 0x140b687d0
    void AddModDataToPluginArray(const char* pluginName, Scaleform::GFx::Value& pluginArray);
}

extern Scaleform::GFx::Value ModManager_ModsDataMap;
extern Scaleform::GFx::Value ModManager_BlacklistedMods;

// The name buffer a manifest scan fills with the mod name of each file it visits.
struct ManifestScan {
    char* modName;  // 00
};

// For a "<dir>/<mod>-<suffix>.manifest" file, finds the mod's plugin array in the menu data and adds the
// manifest's plugin files to it.
uint32_t lambda_aab07fd1_operator_call(ManifestScan* scan, const char* path)
{
    Scaleform::GFx::Value pluginArray;
    const char* fileName = strrchr(path, '/') + 1;
    const char* dash = strrchr(path, '-');
    const char* extension = strrchr(path, '.');
    memset(scan->modName, 0, 260);
    if (dash && extension && !_stricmp(extension, ".manifest")) {
        size_t length = dash - fileName;
        strncpy_s(scan->modName, length + 1, fileName, length);
        if (ModManager_ModsDataMap.GetMember(scan->modName, &pluginArray) ||
            ModManager_BlacklistedMods.GetMember(scan->modName, &pluginArray)) {
            BSSystemFileStorage storage(path, BSSystemFile::kAccessRead, BSSystemFile::kOpenDefault);
            if (storage.IsGood()) {
                BSScrapArray<BSFixedString> plugins;
                ModManagerPluginUtility::GetPluginFilesFromManifest(storage, plugins);
                for (BSFixedString& plugin : plugins) {
                    ModManager::AddModDataToPluginArray(plugin.QString(), pluginArray);
                }
            }
        }
    }
    return 1;
}
}   // namespace ns_lambda_aab07fd1_operator_call

// @f4 0x140b73eb0
#pragma push_macro("SF_INLINE")
namespace ns_ModManager_HandleQueuedActions {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Instance_cbuffer;
    }

    // MemoryManager::Allocate  src: PC_PDB_2019 (bound name)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    // MemoryManager::Deallocate  // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* instance, unsigned int* state);

    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager MemoryManager_Instance_cbuffer;
    static unsigned int MemoryManager_Instance_uiinitFence;
};

// Scaleform's own inline marker (Kernel/SF_Types.h: __forceinline under MSVC).  src: modding community (Scaleform SDK)
#define SF_INLINE __forceinline

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_UInt = 4,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        unsigned int UIValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool GetElement(void* data, unsigned int index, Value* value) const;
        unsigned int GetArraySize(void* data) const;
        bool RemoveElements(void* data, unsigned int index, int count);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    Value& operator=(const Value& src)
    {
        if (this != &src) {
            if (IsManagedValue()) {
                ReleaseManagedValue();
            }
            Type = src.Type;
            mValue = src.mValue;
            DataAux = src.DataAux;
            if (src.IsManagedValue()) {
                AcquireManagedValue(src);
            }
        }
        return *this;
    }
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsBool() const { return GetType() == VT_Boolean; }
    bool IsString() const { return GetType() == VT_String; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool GetBool() const { return mValue.BValue; }
    SF_INLINE const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    bool GetElement(unsigned int index, Value* value) const
    {
        return pObjectInterface->GetElement(mValue.pData, index, value);
    }
    unsigned int GetArraySize() const { return pObjectInterface->GetArraySize(mValue.pData); }
    bool RemoveElements(unsigned int index, int count = -1)
    {
        return pObjectInterface->RemoveElements(mValue.pData, index, count);
    }
    bool RemoveElement(unsigned int index) { return RemoveElements(index, 1); }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

}  // namespace GFx
}  // namespace Scaleform

class DynamicMemoryManagementPol;
// The engine's string.  src: PC_PDB_2019 (class name)
template <class C, int N, class Policy>
class BSStringT {
public:
    const C* c_str() const { return data ? data : ""; }
    C* data;
    uint16_t size;
    uint16_t capacity;
};

// The mod manager menu's functions.  src: PC_PDB_2019 (namespace name)
namespace ModManager {
    // The actions waiting for the menu's next update (bits).  src: reasoned
    enum QUEUED_ACTION {
        kFinishInit = 0,
        kPopulateData = 1,
        kClose = 2,
        kTextEntered = 3,
        kCleanup = 4,
    };

    // The queued actions, the menu's movie roots, the text the user typed and two menu states.  src: reasoned
    extern uint32_t ModManager_QueuedActions;
    extern Scaleform::GFx::Value ModManager_ManagerObj;
    extern Scaleform::GFx::Value ModManager_LoginObj;
    extern BSStringT<char, -1, DynamicMemoryManagementPol> ModManager_strEnteredText;
    extern bool ModManager_DeletingMod;

    // src: PC_PDB_2019 (bound names)
    void FinishInitModManager();
    bool AttemptToCloseManager(Scaleform::GFx::Value& menuObject);
    void PopulateModData();
    void HandleQueuedActions(Scaleform::GFx::Value arMenuObj);
}

// The game's data handler, whether the game waits for its data, and whether the data is loaded.  src: reasoned
extern void* BSTSingletonSDMBase_pinstanceS_17;
extern bool bTESTGameDataWait_uValue_str;
extern bool Main_bGameDataLoaded;

// Runs the actions queued for the menu: finishing its start, closing it, filling it with data, and passing on the
// text typed on the virtual keyboard.  src: PC_PDB_2019 0x140b73eb0
void ModManager::HandleQueuedActions(Scaleform::GFx::Value arMenuObj)
{
    if ((((ModManager_QueuedActions >> kFinishInit) & 1) ? true : false) && !(((ModManager_QueuedActions >> kCleanup) & 1) ? true : false) &&
        BSTSingletonSDMBase_pinstanceS_17 && (!bTESTGameDataWait_uValue_str || Main_bGameDataLoaded)) {
        FinishInitModManager();
    }
    if ((((ModManager_QueuedActions >> kClose) & 1) ? true : false) && Main_bGameDataLoaded && !ModManager_DeletingMod) {
        AttemptToCloseManager(arMenuObj);
    }
    if (((ModManager_QueuedActions >> kPopulateData) & 1) ? true : false) {
        PopulateModData();
    }
    if (((ModManager_QueuedActions >> kTextEntered) & 1) ? true : false) {
        Scaleform::GFx::Value text(ModManager_strEnteredText.c_str());
        ModManager_ManagerObj.Invoke("onVKBTextEntered", 0, &text, 1);
        ModManager_LoginObj.Invoke("onVKBTextEntered", 0, &text, 1);
        ModManager_QueuedActions &= ~(1u << kTextEntered);
    }
}
}   // namespace ns_ModManager_HandleQueuedActions
#pragma pop_macro("SF_INLINE")

// @f4 0x140b745b0
namespace ns_ModManager_DoDeleteAllMods {
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  bool empty() const { return size == 0; }
  T *entries() const { return static_cast<T *>(data); }
  struct iterator {
    T *value;
    iterator(T *p) : value(p) {}
    T &operator*() const { return *value; }
    bool operator!=(const iterator &other) const {
      return value != other.value;
    }
    iterator &operator++() {
      ++value;
      return *this;
    }
  };
  iterator begin() const { return empty() ? 0 : entries(); }
  iterator end() const { return empty() ? 0 : entries() + size; }
  T *erase(T *it) {
    unsigned index = static_cast<unsigned>(it - entries());
    if (size == 1) {
      if (data)
        size = 0;
    } else {
      MoveItems(data, index, index + 1, size - index - 1, sizeof(T));
      --size;
    }
    if (!size)
      return 0;
    return entries() + index;
  }
};

namespace Scaleform {
namespace GFx {

class Value;

class ObjectInterface {
public:
  virtual ~ObjectInterface();
};

bool Scaleform_GFx_Value_ObjectInterface_GetMember(ObjectInterface *self, void *data, const char *name,
                   Value *value, bool isDisplayObject);
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(ObjectInterface *self, Value *value, void *data);
bool Scaleform_GFx_Value_ObjectInterface_SetMember(ObjectInterface *self, void *data, const char *name,
                   const Value &value, bool isDisplayObject);

class Value {
public:
  enum ValueType {
    VT_Undefined = 0,
    VT_Null = 1,
    VT_Boolean = 2,
    VT_Int = 3,
    VT_UInt = 4,
    VT_Number = 5,
    VT_String = 6,
    VT_DisplayObject = 10,
    VTC_ManagedBit = 0x40,
    VTC_ConvertBit = 0x80,
    VTC_TypeMask = VTC_ConvertBit | 0x0f
  };

  union ValueUnion {
    double NValue;
    bool BValue;
    int IValue;
    uint32_t UValue;
    const char *pString;
    const char **pStringManaged;
    void *pData;
  };

  Value() : pObjectInterface(0), Type(VT_Undefined) {}
  Value(double value) : pObjectInterface(0), Type(VT_Number) {
    mValue.NValue = value;
  }
  ~Value() {
    if (IsManagedValue())
      ReleaseManagedValue();
  }

  bool IsManagedValue() const {
    return ((static_cast<uint32_t>(Type) >> 6) & 1) != 0;
  }
  bool IsDisplayObject() const {
    return (Type & VTC_TypeMask) == VT_DisplayObject;
  }

  void ReleaseManagedValue() {
    Scaleform_GFx_Value_ObjectInterface_ObjectRelease(pObjectInterface, this, mValue.pData);
  }
  bool GetMember(const char *name, Value *value) const {
    return Scaleform_GFx_Value_ObjectInterface_GetMember(pObjectInterface, mValue.pData, name, value,
                         IsDisplayObject());
  }
  bool SetMember(const char *name, const Value &value) {
    return Scaleform_GFx_Value_ObjectInterface_SetMember(pObjectInterface, mValue.pData, name, value,
                         IsDisplayObject());
  }

  ObjectInterface *pObjectInterface;
  ValueType Type;
  ValueUnion mValue;
  uint64_t DataAux;
};
} // namespace GFx
} // namespace Scaleform

using Scaleform::GFx::Value;
class BSReadWriteLock;
extern BSReadWriteLock ModManager_AsyncLogLock;
extern void BSReadWriteLock_LockForWrite(BSReadWriteLock *);
extern void BSReadWriteLock_UnlockWrite(BSReadWriteLock *);
extern void *BSTSingletonSDMBase_pinstanceS_256;
extern void BSPlatform_BSBethesdaPlatform_CancelRequest(void *, unsigned __int64);
extern bool BSPlatform_BSBethesdaPlatform_DeleteRequest(void *, unsigned __int64);
extern bool Scaleform_GFx_Value_ObjectInterface_Invoke(void *, void *, Value *, const char *, const Value *,
                          size_t, bool);
extern unsigned Scaleform_GFx_Value_ObjectInterface_GetArraySize(void *, void *);
extern bool Scaleform_GFx_Value_ObjectInterface_GetElement(void *, void *, unsigned, Value *);
extern Value ModManager_ModsDataMap, ModManager_ManagerObj, ModManager_LibraryPluginArray;
struct AsyncModRequest {
  virtual ~AsyncModRequest();
  unsigned __int64 requestId;
  unsigned type, category;
  const char *userData;
};
extern BSTArray<AsyncModRequest *> ModManager_AsyncRequestLog;
extern void ModManager_DoDeleteModFromLibrary(Value &);
namespace ModManager {
// src: PC_PDB_2019 0x140b745b0
void DoDeleteAllMods() {
  BSReadWriteLock_LockForWrite(&ModManager_AsyncLogLock);
  for (auto it = ModManager_AsyncRequestLog.begin(); it != ModManager_AsyncRequestLog.end();) {
    AsyncModRequest *req = *it;
    if (req->type == 11) {
      BSPlatform_BSBethesdaPlatform_CancelRequest(BSTSingletonSDMBase_pinstanceS_256, req->requestId);
      Value dataObj;
      ModManager_ModsDataMap.GetMember(req->userData, &dataObj);
      if ((dataObj.Type & Value::VTC_TypeMask) != Value::VT_Undefined) {
        dataObj.SetMember("downloadProgress", Value(-1.0));
        Scaleform_GFx_Value_ObjectInterface_Invoke(ModManager_ManagerObj.pObjectInterface,
                      ModManager_ManagerObj.mValue.pData, 0, "onDataObjectChange",
                      &dataObj, 1, ModManager_ManagerObj.IsDisplayObject());
      }
      it = ModManager_AsyncRequestLog.erase(it.value);
      BSPlatform_BSBethesdaPlatform_DeleteRequest(BSTSingletonSDMBase_pinstanceS_256, req->requestId);
    } else
      ++it;
  }
  BSReadWriteLock_UnlockWrite(&ModManager_AsyncLogLock);
  Value currLibraryEntry;
  unsigned size = (ModManager_LibraryPluginArray.Type & Value::VTC_TypeMask) == 9
                      ? Scaleform_GFx_Value_ObjectInterface_GetArraySize(ModManager_LibraryPluginArray.pObjectInterface,
                                      ModManager_LibraryPluginArray.mValue.pData)
                      : 0;
  for (unsigned i = 0; i < size;) {
    Scaleform_GFx_Value_ObjectInterface_GetElement(ModManager_LibraryPluginArray.pObjectInterface, ModManager_LibraryPluginArray.mValue.pData, i,
                  &currLibraryEntry);
    ModManager_DoDeleteModFromLibrary(currLibraryEntry);
    unsigned next = Scaleform_GFx_Value_ObjectInterface_GetArraySize(ModManager_LibraryPluginArray.pObjectInterface,
                                  ModManager_LibraryPluginArray.mValue.pData);
    if (next == size)
      ++i;
    size = next;
  }
}
} // namespace ModManager
}   // namespace ns_ModManager_DoDeleteAllMods

// @f4 0x140b750f0
namespace ns_BSTArray_ConstructItems_u_int_u_int_BSPlatform_BSUserContent {
class DynamicMemoryManagementPol;
template <class Char, int Max, class Policy> class BSStringT {
public:
  Char *pString;
  unsigned short sLen, sMaxLen;
  bool Set(const Char *, size_t);
  BSStringT(const BSStringT &s) : pString(0), sLen(0), sMaxLen(0) {
    Set(s.pString ? s.pString : "", 0);
  }
};
typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
  template <class P>
  void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);

public:
  BSTArray(const BSTArray &);
};
namespace BSPlatform {
class BNetImage {
public:
  BSString sImageURL;
  unsigned __int64 uiImageSize;
};
enum BNetPlatform : int;
class BSUserContent {
public:
  enum DLC : int;
  class ReleaseNote;
  bool bIsBrief;
  BSString sTitle;
  BSString sDescription;
  BSString sAuthorName;
  BSString sAuthorId;
  BSString sContentId;
  int iContentId;
  int iEntitlementId;
  bool bIsPublished;
  bool bIsPublic;
  bool bIsWIP;
  BSString sLastUpdated;
  int iProjectId;
  int iBranchId;
  int iVersion;
  unsigned __int64 uiFileSize;
  float fRating;
  int iRatingCount;
  int iViewCount;
  int iLikeCount;
  int iFollowerCount;
  int iTotalDownloadCount;
  int iWeekDownloadCount;
  BNetImage PreviewImage;
  BSTArray<BNetImage> DetailedImages;
  BSTArray<BNetPlatform> Platforms;
  BSTArray<BSString> Categories;
  BSTArray<BSString> RequiredMods;
  BSTArray<DLC> RequiredDLC;
  BSTArray<ReleaseNote> ReleaseNotes;
};
} // namespace BSPlatform
extern void BSTArray_BSPlatform_BNetPlatform_BSTArrayHeapAllocator_ctor(void *, const void *);
extern void BSTArray_BSPlatform_BSUserContent_DLC_BSTArrayHeapAllocator_ctor_BSTArray_BSPlatform_BSUserContent_DLC_BSTArrayHeapAllocator(void *, const void *);
template <>
inline BSTArray<BSPlatform::BNetPlatform>::BSTArray(const BSTArray &other) {
  BSTArray_BSPlatform_BNetPlatform_BSTArrayHeapAllocator_ctor(this, &other);
}
template <>
inline BSTArray<BSPlatform::BSUserContent::DLC>::BSTArray(
    const BSTArray &other) {
  BSTArray_BSPlatform_BSUserContent_DLC_BSTArrayHeapAllocator_ctor_BSTArray_BSPlatform_BSUserContent_DLC_BSTArrayHeapAllocator(this, &other);
}

template <class T, class Allocator>
template <class P>
// src: PC_PDB_2019 0x140b750f0
void BSTArray<T, Allocator>::ConstructItems(unsigned aiStartIndex,
                                            unsigned aiCount, P aP0) {
  T *next = static_cast<T *>(this->data) + aiStartIndex;
  for (unsigned i = 0; i < aiCount; ++i, ++next)
    new (next) T(aP0);
}
template void BSTArray<BSPlatform::BSUserContent>::ConstructItems<
    const BSPlatform::BSUserContent &>(unsigned, unsigned,
                                       const BSPlatform::BSUserContent &);
}   // namespace ns_BSTArray_ConstructItems_u_int_u_int_BSPlatform_BSUserContent

// @f4 0x140b753a0
namespace ns_BSTArray_ConstructItems_u_int_u_int_BSPlatform_BSUserContent_ReleaseNote {
extern bool BSStringT_char_1_DynamicMemoryManagementPol_Set(void *self, char const *apString, unsigned __int64 auiMaxLen);
class DynamicMemoryManagementPol;
template <class Char, int Max, class Policy> class BSStringT {
public:
  Char *pString;
  unsigned short sLen, sMaxLen;
  BSStringT(const BSStringT &s) : pString(0), sLen(0), sMaxLen(0) {
    BSStringT_char_1_DynamicMemoryManagementPol_Set(this, s.pString ? s.pString : "", 0);
  }
};
typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
  template <class P>
  void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);

};
namespace BSPlatform {
class BSUserContent {
public:
    class ReleaseNote {
        BSString first, second, third, fourth, fifth;
        unsigned version;
    };
};
}
typedef BSPlatform::BSUserContent::ReleaseNote Note;
template<> template<>
// src: PC_PDB_2019 0x140b753a0
void BSTArray<Note>::ConstructItems<const Note&>(unsigned aiStartIndex, unsigned aiCount, const Note& aP0) {
    Note* next = static_cast<Note*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) Note(aP0);
}
}   // namespace ns_BSTArray_ConstructItems_u_int_u_int_BSPlatform_BSUserContent_ReleaseNote

// @f4 0x140b77020
namespace ns_ModManager_DeleteLibraryMod_ConfirmCallback_ctor {
// Scaleform GFx::Value as laid out in the game: object interface, type, payload, aux data.
namespace Scaleform { namespace GFx {
class Value
{
public:
    class ObjectInterface;

    enum
    {
        kManagedBit = 0x40
    };

    Value(const Value& other);
    bool IsManaged() const { return (type & kManagedBit) != 0; }

    ObjectInterface* objectInterface;  // 00
    uint32_t type;                     // 08
    union ValueUnion { void* data; double number; } value;  // 10
    uint64_t dataAux;                  // 18
};
} }

void Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(Scaleform::GFx::Value::ObjectInterface* objectInterface, Scaleform::GFx::Value* value, void* data);

inline Scaleform::GFx::Value::Value(const Value& other) :
    objectInterface(0),
    type(other.type),
    value(other.value),
    dataAux(other.dataAux)
{
    if (other.IsManaged()) {
        objectInterface = other.objectInterface;
        Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(objectInterface, this, value.data);
    }
}

class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : refCount(0) {}

    uint32_t refCount;  // 00
};

class IMessageBoxCallback : public BSIntrusiveRefCounted
{
public:
    virtual ~IMessageBoxCallback() {}
    virtual void operator()(uint8_t button) = 0;
};

namespace ModManager {
struct DeleteLibraryMod_ConfirmCallback : public IMessageBoxCallback
{
    DeleteLibraryMod_ConfirmCallback(const Scaleform::GFx::Value& modEntry);
    virtual void operator()(uint8_t button);

    Scaleform::GFx::Value entry;  // 10
};

// src: RTTI (ModManager::DeleteLibraryMod_ConfirmCallback)
DeleteLibraryMod_ConfirmCallback::DeleteLibraryMod_ConfirmCallback(const Scaleform::GFx::Value& modEntry) :
    entry(modEntry)
{
}
}
}   // namespace ns_ModManager_DeleteLibraryMod_ConfirmCallback_ctor

// @f4 0x140b77410
#pragma push_macro("SF_INLINE")
namespace ns_ModManager_SavedGFxValueRequest_ctor {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Instance_cbuffer;
    }

    // MemoryManager::Allocate  src: PC_PDB_2019 (bound name)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    // MemoryManager::Deallocate  // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* instance, unsigned int* state);

    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager MemoryManager_Instance_cbuffer;
    static unsigned int MemoryManager_Instance_uiinitFence;
};

// Scaleform's own inline marker (Kernel/SF_Types.h: __forceinline under MSVC).  src: modding community (Scaleform SDK)
#define SF_INLINE __forceinline

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_UInt = 4,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        unsigned int UIValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool GetElement(void* data, unsigned int index, Value* value) const;
        unsigned int GetArraySize(void* data) const;
        bool RemoveElements(void* data, unsigned int index, int count);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    Value& operator=(const Value& src)
    {
        if (this != &src) {
            if (IsManagedValue()) {
                ReleaseManagedValue();
            }
            Type = src.Type;
            mValue = src.mValue;
            DataAux = src.DataAux;
            if (src.IsManagedValue()) {
                AcquireManagedValue(src);
            }
        }
        return *this;
    }
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsBool() const { return GetType() == VT_Boolean; }
    bool IsString() const { return GetType() == VT_String; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool GetBool() const { return mValue.BValue; }
    SF_INLINE const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    bool GetElement(unsigned int index, Value* value) const
    {
        return pObjectInterface->GetElement(mValue.pData, index, value);
    }
    unsigned int GetArraySize() const { return pObjectInterface->GetArraySize(mValue.pData); }
    bool RemoveElements(unsigned int index, int count = -1)
    {
        return pObjectInterface->RemoveElements(mValue.pData, index, count);
    }
    bool RemoveElement(unsigned int index) { return RemoveElements(index, 1); }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

}  // namespace GFx
}  // namespace Scaleform

namespace BSPlatform {
    // The result of a Bethesda.net request.  src: PC_PDB_2019 (enum name)
    enum BNetResult {
        kResultPending = 0x145,
    };
}

// The mod manager menu's functions.  src: PC_PDB_2019 (namespace name)
namespace ModManager {
    // What a pending request was for.  src: PC_PDB_2019 (enum name)
    enum ASYNC_REQUEST_TYPE {};

    // A request waiting for Bethesda.net.  src: PC_PDB_2019 (struct name); layout src: reasoned
    struct AsyncModRequest {
        AsyncModRequest(ASYNC_REQUEST_TYPE type, uint64_t handle, const char* contentId)
            : handle(handle), type(type), result(BSPlatform::kResultPending), contentId(contentId)
        {
        }
        virtual ~AsyncModRequest();
        uint64_t handle;
        ASYNC_REQUEST_TYPE type;
        BSPlatform::BNetResult result;
        const char* contentId;
    };

    // A request that keeps a movie value for its answer.  src: PC_PDB_2019 (class name); layout src: reasoned
    struct SavedGFxValueRequest : AsyncModRequest {
        // src: PC_PDB_2019 (bound name)
        SavedGFxValueRequest(ASYNC_REQUEST_TYPE aType, uint64_t aID, Scaleform::GFx::Value value, const char* aAffectedContent);
        virtual ~SavedGFxValueRequest();
        Scaleform::GFx::Value _Value;   // +20
    };
}

// Makes the request and keeps a copy of the movie value.  src: PC_PDB_2019 0x140b77410
ModManager::SavedGFxValueRequest::SavedGFxValueRequest(ASYNC_REQUEST_TYPE aType, uint64_t aID, Scaleform::GFx::Value value,
                                                   const char* aAffectedContent)
    : AsyncModRequest(aType, aID, aAffectedContent), _Value(value)
{
}
}   // namespace ns_ModManager_SavedGFxValueRequest_ctor
#pragma pop_macro("SF_INLINE")

// @f4 0x140b78010
namespace ns_ModManager_SavedGFxValueRequest_dtor {
namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies.  src: modding community (Buffout 4 PDB)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VTC_ManagedBit = 0x40
    };

    // The movie side of a managed value.  src: modding community (Buffout 4 PDB)
    class ObjectInterface {
    public:
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: modding community (Buffout 4 PDB)
        void ObjectRelease(Value* value, void* data);
    };

    union ValueUnion {
        int32_t IValue;
        uint32_t UIValue;
        double NValue;
        bool BValue;
        void* pData;
    };

    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
};

}  // namespace GFx
}  // namespace Scaleform

namespace ModManager {
// A request to the mod service that runs in the background.  src: RTTI
class AsyncModRequest {
public:
    virtual ~AsyncModRequest() {}

    uint8_t pad08[0x18];  // src: reasoned (the value starts at +0x20)
};

// A request that keeps a Scaleform value for its answer.  src: RTTI
class SavedGFxValueRequest : public AsyncModRequest {
public:
    virtual ~SavedGFxValueRequest();

    Scaleform::GFx::Value value;  // src: reasoned (+0x20)
};

// src: modding community (Buffout 4 PDB)
SavedGFxValueRequest::~SavedGFxValueRequest()
{
}
}
}   // namespace ns_ModManager_SavedGFxValueRequest_dtor

// @f4 0x140b78490
namespace ns_ModManager_ReportMod_ConfirmCallback_operator_call {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

class ScrapHeap;

// The engine heap and its initialisation state.
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

// MemoryManager::UpdateInitState.  src: f4decomp_symbols.json
void MemoryManager_UpdateInitState(MemoryManager* apManager, int32_t* apState);

// The engine heap, initialised on first use.
inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

// The heap policy of a BSStringT.  src: PC_PDB_2019 DynamicMemoryManagementPol
class DynamicMemoryManagementPol {
public:
    static void Deallocate(void* apMemory) { GetMemoryManager().Deallocate(apMemory, false); }
};

// A string on the heap.  src: PC_PDB_2019 BSStringT (layout), f4decomp_symbols.json (Set)
template <class T, int N, class Pol>
class BSStringT {
public:
    BSStringT(const T* apString) : pString(nullptr), sLen(0), sMaxLen(0) { Set(apString, 0); }
    ~BSStringT()
    {
        if (pString) {
            Pol::Deallocate(pString);
            pString = nullptr;
        }
    }

    bool Set(const T* apString, size_t auiLength);

    T* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 (layout), f4decomp_symbols.json (Deallocate)
class BSScrapArrayAllocator {
public:
    void Deallocate();

    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// BSTArrayBase::BSTArrayBase and BSTArrayBase::~BSTArrayBase.  src: f4decomp_symbols.json
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
void BSTArrayBase_dtor(BSTArrayBase* base) throw();

// A BSTArray on the scrap allocator.  src: PC_PDB_2019 BSScrapArray
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    BSScrapArray()
    {
        pScrapHeap = nullptr;
        pBuffer = nullptr;
        uiAllocSize = 0;
        BSTArrayBase_ctor(this);
    }
    ~BSScrapArray()
    {
        if (pBuffer) {
            T* item = static_cast<T*>(pBuffer);
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                item->~T();
                ++item;
            }
            BSScrapArrayAllocator::Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }

    void Add(const char* apString)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), uiAllocSize, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<T*>(pBuffer) + index) T(apString);
        }
    }
};

namespace Scaleform {
namespace GFx {

// A value shared with the interface.  src: PC_PDB_2019 Scaleform::GFx::Value (layout)
class Value {
public:
    // The interface of a managed value.  src: f4decomp_symbols.json (ObjectAddRef)
    class ObjectInterface {
    public:
        void ObjectAddRef(Value* apValue, void* apObject);
    };

    enum ValueType {
    };

    union ValueUnion {
        void* pData;
    };

    Value(const Value& arSource) : pObjectInterface(nullptr), Type(arSource.Type), mValue(arSource.mValue), DataAux(arSource.DataAux)
    {
        if (arSource.IsManagedValue()) {
            AcquireManagedValue(arSource);
        }
    }

    bool IsManagedValue() const { return ((static_cast<uint32_t>(Type) >> 6) & 1) != 0; }
    void AcquireManagedValue(const Value& arSource)
    {
        pObjectInterface = arSource.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

}  // namespace GFx
}  // namespace Scaleform

// An intrusive reference count.  src: PC_PDB_2019 BSIntrusiveRefCounted
class BSIntrusiveRefCounted {
public:
    BSIntrusiveRefCounted() : uiRefCount(0) {}

    uint32_t uiRefCount;
};

// Receives the button a message box was closed with.  src: PC_PDB_2019 IMessageBoxCallback
class IMessageBoxCallback : public BSIntrusiveRefCounted {
public:
    virtual ~IMessageBoxCallback();
    virtual void operator()(char acButtonPressed) = 0;

    void* operator new(size_t auiSize) { return GetMemoryManager().Allocate(auiSize, 0, false); }
    void operator delete(void* apMemory) { DynamicMemoryManagementPol::Deallocate(apMemory); }
};

// The kinds of message box.  src: f4decomp_symbols.json (Create_VariableButtons)
enum WARNING_TYPES {
    WARNING_TYPE_REPORT_MOD = 0x14
};

// Shows message boxes.  src: f4decomp_symbols.json (Create_VariableButtons)
class MessageMenuManager {
public:
    void Create_VariableButtons(const char* apTitle, const char* apBody, IMessageBoxCallback* apCallback, WARNING_TYPES aeType, const BSScrapArray<BSString>& arButtons, bool abShowWarning, bool abAllowEscape);
};

// The message menu manager singleton.
extern MessageMenuManager* BSTSingletonSDMBase_pinstanceS_39;

// The names of the categories a mod can be reported under; the first is offered last.
extern const char* ModManager_pAbuseCategoryNames[8];

// The empty string.
extern const char string_2[];

class ModManager {
public:
    // Reports a mod under the chosen category.  src: RTTI, PC_PDB_2019 (layout)
    struct ReportMod_CategoryCallback : public IMessageBoxCallback {
        ReportMod_CategoryCallback(const Scaleform::GFx::Value& arReportMod) : reportMod(arReportMod) {}
        virtual ~ReportMod_CategoryCallback();
        virtual void operator()(char acButtonPressed);

        Scaleform::GFx::Value reportMod;
    };

    // Asks whether to report a mod.  src: RTTI, PC_PDB_2019 (layout)
    struct ReportMod_ConfirmCallback : public IMessageBoxCallback {
        virtual ~ReportMod_ConfirmCallback();
        virtual void operator()(char acButtonPressed);

        Scaleform::GFx::Value reportMod;
    };
};

// On confirmation, asks for the category to report the mod under.  src: PC_PDB_2019 0x140b78490
void ModManager::ReportMod_ConfirmCallback::operator()(char acButtonPressed)
{
    if (acButtonPressed == 1) {
        BSScrapArray<BSString> categoryA;
        for (uint32_t i = 1; i < 8; ++i) {
            categoryA.Add(ModManager_pAbuseCategoryNames[i]);
        }
        categoryA.Add(ModManager_pAbuseCategoryNames[0]);
        categoryA.Add("$Cancel");
        BSTSingletonSDMBase_pinstanceS_39->Create_VariableButtons(string_2, "$ReportMod_ChooseCategory", new ReportMod_CategoryCallback(reportMod), WARNING_TYPE_REPORT_MOD, categoryA, true, false);
    }
}
}   // namespace ns_ModManager_ReportMod_ConfirmCallback_operator_call

// @f4 0x140b79820
#pragma push_macro("SF_INLINE")
namespace ns_ModManager_DownloadedTextureData_FreeTexture {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Instance_cbuffer;
    }

    // MemoryManager::Allocate  src: PC_PDB_2019 (bound name)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    // MemoryManager::Deallocate  // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* instance, unsigned int* state);

    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager MemoryManager_Instance_cbuffer;
    static unsigned int MemoryManager_Instance_uiinitFence;
};

// Scaleform's own inline marker (Kernel/SF_Types.h: __forceinline under MSVC).  src: modding community (Scaleform SDK)
#define SF_INLINE __forceinline

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_UInt = 4,
        VT_String = 6,
        VT_Object = 8,
        VT_Array = 9,
        VT_DisplayObject = 10,
        VT_Closure = 11,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        unsigned int UIValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool GetElement(void* data, unsigned int index, Value* value) const;
        unsigned int GetArraySize(void* data) const;
        bool RemoveElements(void* data, unsigned int index, int count);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    Value& operator=(const Value& src)
    {
        if (this != &src) {
            if (IsManagedValue()) {
                ReleaseManagedValue();
            }
            Type = src.Type;
            mValue = src.mValue;
            DataAux = src.DataAux;
            if (src.IsManagedValue()) {
                AcquireManagedValue(src);
            }
        }
        return *this;
    }
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsBool() const { return GetType() == VT_Boolean; }
    bool IsString() const { return GetType() == VT_String; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsObject() const
    {
        return GetType() == VT_Object || GetType() == VT_Array || GetType() == VT_DisplayObject ||
               GetType() == VT_Closure;
    }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool GetBool() const { return mValue.BValue; }
    SF_INLINE const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    bool GetElement(unsigned int index, Value* value) const
    {
        return pObjectInterface->GetElement(mValue.pData, index, value);
    }
    unsigned int GetArraySize() const { return pObjectInterface->GetArraySize(mValue.pData); }
    bool RemoveElements(unsigned int index, int count = -1)
    {
        return pObjectInterface->RemoveElements(mValue.pData, index, count);
    }
    bool RemoveElement(unsigned int index) { return RemoveElements(index, 1); }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }

    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

}  // namespace GFx
}  // namespace Scaleform

// A texture the game gives to Scaleform movies by name.  src: PC_PDB_2019 (class name)
class BSScaleformExternalTexture {
public:
    // src: PC_PDB_2019 (bound names)
    const char* GetTextureName() const;
    void ReleaseTexture();

    uint8_t pad00[0x18];
};

// The mod manager menu's functions.  src: PC_PDB_2019 (namespace name)
namespace ModManager {
    // A texture downloaded for the menu.  src: PC_PDB_2019 (class name and layout)
    class DownloadedTextureData {
    public:
        // How the texture is used.  src: PC_PDB_2019 (enum name); values src: reasoned
        enum USAGE {
            kUnused = 2,
            kFreed = 3,
        };

        // src: PC_PDB_2019 (bound name)
        void FreeTexture();

        BSScaleformExternalTexture _SFTexture;  // +00
        USAGE _Usage;                           // +18
        unsigned int _UserCount;                // +1C
        unsigned int _CurrAge;                  // +20
    };

    // The movie object that holds the images by texture name.  src: reasoned
    extern Scaleform::GFx::Value ModManager_ModsDataMap;
}

// Frees the texture; when it was waiting to be freed, first marks its image in the movie as not loaded.
// src: PC_PDB_2019 0x140b79820
void ModManager::DownloadedTextureData::FreeTexture()
{
    if (_Usage == kUnused) {
        Scaleform::GFx::Value image;
        if (ModManager_ModsDataMap.IsObject() && ModManager_ModsDataMap.GetMember(_SFTexture.GetTextureName(), &image)) {
            image.SetMember("imageLoadState", Scaleform::GFx::Value(0u));
        }
    }
    _Usage = kFreed;
    _UserCount = 0;
    _SFTexture.ReleaseTexture();
}
}   // namespace ns_ModManager_DownloadedTextureData_FreeTexture
#pragma pop_macro("SF_INLINE")

// @f4 0x142a862c0
namespace ns_init_bModShowDownloadInsteadOfInstallLimit {
// src: PC_PDB_2019 0x142a862c0: bModShowDownloadInsteadOfInstallLimit. One definition, two functions: its dynamic initializer 0x142a862c0 and its atexit
// destructor 0x142bcdf30.
SettingT<INISettingCollection> bModShowDownloadInsteadOfInstallLimit("bModShowDownloadInsteadOfInstallLimit:Bethesda.net", false);
}   // namespace ns_init_bModShowDownloadInsteadOfInstallLimit

// @f4 0x142a86320
namespace ns_init_bTESTGameDataWait {
// src: PC_PDB_2019 0x142a86320: bTESTGameDataWait. One definition, two functions: its dynamic initializer 0x142a86320 and its atexit
// destructor 0x142bcdf70.
SettingT<INISettingCollection> bTESTGameDataWait("bTESTGameDataWait:Bethesda.net", true);
}   // namespace ns_init_bTESTGameDataWait

// @f4 0x142a86460
namespace ns_init_sBNetDeveloperUsername {
// src: PC_PDB_2019 0x142a86460: sBNetDeveloperUsername. One definition, two functions: its dynamic initializer 0x142a86460 and its atexit
// destructor 0x142bce030.
SettingT<INISettingCollection> sBNetDeveloperUsername("sDeveloperUsername:Bethesda.net", "");
}   // namespace ns_init_sBNetDeveloperUsername

// @f4 0x142a864c0
namespace ns_init_sModsDownloadDirectory {
// src: PC_PDB_2019 0x142a864c0: sModsDownloadDirectory. One definition, two functions: its dynamic initializer 0x142a864c0 and its atexit
// destructor 0x142bce070.
SettingT<INISettingCollection> sModsDownloadDirectory("sModsDownloadDirectory:Bethesda.net", "Mods");
}   // namespace ns_init_sModsDownloadDirectory

// @f4 0x142a86520
namespace ns_init_sModsInstallDirectory {
// src: PC_PDB_2019 0x142a86520: sModsInstallDirectory. One definition, two functions: its dynamic initializer 0x142a86520 and its atexit
// destructor 0x142bce0b0.
SettingT<INISettingCollection> sModsInstallDirectory("sModsInstallDirectory:Bethesda.net", "");
}   // namespace ns_init_sModsInstallDirectory

// @f4 0x142a865d0
namespace ns_init_uModLimitRefreshFrameCount {
// src: PC_PDB_2019 0x142a865d0: uModLimitRefreshFrameCount. One definition, two functions: its dynamic initializer 0x142a865d0 and its atexit
// destructor 0x142bce2d0.
SettingT<INISettingCollection> uModLimitRefreshFrameCount("uModLimitRefreshFrameCount:Bethesda.net", 30u);
}   // namespace ns_init_uModLimitRefreshFrameCount

// @f4 0x142a86630
namespace ns_init_uNumFramesBeforeImageRelease {
// src: PC_PDB_2019 0x142a86630: uNumFramesBeforeImageRelease. One definition, two functions: its dynamic initializer 0x142a86630 and its atexit
// destructor 0x142bce310.
SettingT<INISettingCollection> uNumFramesBeforeImageRelease("uNumFramesBeforeImageRelease:Bethesda.net", 2u);
}   // namespace ns_init_uNumFramesBeforeImageRelease

// @f4 0x142bcdf30
namespace ns_atexit_bModShowDownloadInsteadOfInstallLimit {
// src: PC_PDB_2019 0x142a862c0: bModShowDownloadInsteadOfInstallLimit. One definition, two functions: its dynamic initializer 0x142a862c0 and its atexit
// destructor 0x142bcdf30.
SettingT<INISettingCollection> bModShowDownloadInsteadOfInstallLimit("bModShowDownloadInsteadOfInstallLimit:Bethesda.net", false);
}   // namespace ns_atexit_bModShowDownloadInsteadOfInstallLimit

// @f4 0x142bcdf70
namespace ns_atexit_bTESTGameDataWait {
// src: PC_PDB_2019 0x142a86320: bTESTGameDataWait. One definition, two functions: its dynamic initializer 0x142a86320 and its atexit
// destructor 0x142bcdf70.
SettingT<INISettingCollection> bTESTGameDataWait("bTESTGameDataWait:Bethesda.net", true);
}   // namespace ns_atexit_bTESTGameDataWait

// @f4 0x142bcdfb0
namespace ns_atexit_fEULATimeOutSeconds {
// src: PC_PDB_2019 0x142a86380: fEULATimeOutSeconds. One definition, two functions: its dynamic initializer 0x142a86380 and its atexit
// destructor 0x142bcdfb0.
SettingT<INISettingCollection> fEULATimeOutSeconds("fEULATimeOutSeconds:Bethesda.net", 30.0f);
}   // namespace ns_atexit_fEULATimeOutSeconds

// @f4 0x142bcdff0
namespace ns_atexit_fModLimitVisibilityThreshold {
// src: PC_PDB_2019 0x142a863f0: fModLimitVisibilityThreshold. One definition, two functions: its dynamic initializer 0x142a863f0 and its atexit
// destructor 0x142bcdff0.
SettingT<INISettingCollection> fModLimitVisibilityThreshold("fModLimitVisibilityThreshold:Bethesda.net", 0.85f);
}   // namespace ns_atexit_fModLimitVisibilityThreshold

// @f4 0x142bce030
namespace ns_atexit_sBNetDeveloperUsername {
// src: PC_PDB_2019 0x142a86460: sBNetDeveloperUsername. One definition, two functions: its dynamic initializer 0x142a86460 and its atexit
// destructor 0x142bce030.
SettingT<INISettingCollection> sBNetDeveloperUsername("sDeveloperUsername:Bethesda.net", "");
}   // namespace ns_atexit_sBNetDeveloperUsername

// @f4 0x142bce070
namespace ns_atexit_sModsDownloadDirectory {
// src: PC_PDB_2019 0x142a864c0: sModsDownloadDirectory. One definition, two functions: its dynamic initializer 0x142a864c0 and its atexit
// destructor 0x142bce070.
SettingT<INISettingCollection> sModsDownloadDirectory("sModsDownloadDirectory:Bethesda.net", "Mods");
}   // namespace ns_atexit_sModsDownloadDirectory

// @f4 0x142bce0b0
namespace ns_atexit_sModsInstallDirectory {
// src: PC_PDB_2019 0x142a86520: sModsInstallDirectory. One definition, two functions: its dynamic initializer 0x142a86520 and its atexit
// destructor 0x142bce0b0.
SettingT<INISettingCollection> sModsInstallDirectory("sModsInstallDirectory:Bethesda.net", "");
}   // namespace ns_atexit_sModsInstallDirectory

// @f4 0x142bce2d0
namespace ns_atexit_uModLimitRefreshFrameCount {
// src: PC_PDB_2019 0x142a865d0: uModLimitRefreshFrameCount. One definition, two functions: its dynamic initializer 0x142a865d0 and its atexit
// destructor 0x142bce2d0.
SettingT<INISettingCollection> uModLimitRefreshFrameCount("uModLimitRefreshFrameCount:Bethesda.net", 30u);
}   // namespace ns_atexit_uModLimitRefreshFrameCount

// @f4 0x142bce310
namespace ns_atexit_uNumFramesBeforeImageRelease {
// src: PC_PDB_2019 0x142a86630: uNumFramesBeforeImageRelease. One definition, two functions: its dynamic initializer 0x142a86630 and its atexit
// destructor 0x142bce310.
SettingT<INISettingCollection> uNumFramesBeforeImageRelease("uNumFramesBeforeImageRelease:Bethesda.net", 2u);
}   // namespace ns_atexit_uNumFramesBeforeImageRelease
