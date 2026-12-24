// Functions of shared/havok/HavokStream in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include "hkPlanarPrelude.h"
#include <stdlib.h>
#include <stdint.h>
#include "Setting.h"
#include <windows.h>
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x140635090
namespace ns_HavokError_KillArray {
// src: PC_PDB_2019 0x140635090

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern uint32_t hkMemoryRouter_s_memoryRouter;

class hkMemoryAllocator {
};

class hkMemoryRouter {
public:
    uint8_t pad00[0x58];
    hkMemoryAllocator* m_heap;

    static void easyFree(hkMemoryAllocator& a, void* p);
};

struct hkContainerHeapAllocator {
};

template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray {
public:
    T* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;

    int32_t getSize() const {
        return m_size;
    }

    T& operator[](int32_t i) {
        return m_data[i];
    }
};

class HavokError {
public:
    struct hkFileLine {
        char* pFile;
        int64_t iLine;
    };

protected:
    void KillArray(hkArray<hkFileLine, hkContainerHeapAllocator>& arArray);
};

void HavokError::KillArray(hkArray<hkFileLine, hkContainerHeapAllocator>& arArray) {
    for (int32_t i = 0; i < arArray.getSize(); ++i) {
        hkFileLine item = arArray[i];
        hkMemoryRouter* pRouter = reinterpret_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        hkMemoryRouter::easyFree(*pRouter->m_heap, item.pFile);
    }
}
}   // namespace ns_HavokError_KillArray

// @f4 0x140635100
namespace ns_BSTSingletonSDM_KillSDM_HavokStream {
struct ProcessState
{
    virtual ~ProcessState();
};

extern ProcessState* BSTSingletonSDMBase_pinstanceS_66;

void BSTSingletonSDM_KillSDM_HavokStream()
{
    if (BSTSingletonSDMBase_pinstanceS_66)
    {
        BSTSingletonSDMBase_pinstanceS_66->~ProcessState();
        BSTSingletonSDMBase_pinstanceS_66 = 0;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_HavokStream

// @f4 0x140635130
namespace ns_BSTSingletonSDMBase_KillSDM_HavokStream {
// RagdollFurnitureModifier: the singleton object (destroyed through its virtual destructor).
class RagdollFurnitureModifier {
public:
    virtual ~RagdollFurnitureModifier();
};

extern RagdollFurnitureModifier* BSTSingletonSDMBase_pinstanceS_66_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<RagdollFurnitureModifier,BSTSingletonSDMOpStaticBuffer<RagdollFurnitureModifier>>>
struct RagdollFurnitureModifierSingleton {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void RagdollFurnitureModifierSingleton::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_66_global) {
        BSTSingletonSDMBase_pinstanceS_66_global->~RagdollFurnitureModifier();
        BSTSingletonSDMBase_pinstanceS_66_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_HavokStream

// @f4 0x1406352c0
namespace ns_hkArrayBase_HavokError_hkFileLine_clearAndDeallocate {
struct SixteenByteElementBuffer
{
    void* data;
    unsigned int size;
    int capacityAndFlags;
};

struct BufferMemoryAllocator
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void FreeBlock(void* data, unsigned int bytes);
};

// src: reasoned name; clears a buffer and frees owned storage containing sixteen-byte elements.
void ClearAndFreeSixteenByteElementBuffer(
    SixteenByteElementBuffer* buffer, BufferMemoryAllocator* allocator)
{
    buffer->size = 0;
    if (buffer->capacityAndFlags >= 0) {
        unsigned int capacity = buffer->capacityAndFlags & 0x3fffffff;
        allocator->FreeBlock(buffer->data, capacity * 16);
    }
    buffer->data = 0;
    buffer->capacityAndFlags = static_cast<int>(0x80000000u);
}
}   // namespace ns_hkArrayBase_HavokError_hkFileLine_clearAndDeallocate

// @f4 0x140635380
namespace ns_HavokError_assertMessage {
// Reports a Havok assertion through the engine's assert channel, naming the source file without its directory.

// src: PC_PDB_2019 0x1400431d0
int FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);

namespace BSCoreMessage {
    // src: PC_PDB_2019 0x141b15de0
    void Assert(const char* file, unsigned int line, const char* format, ...);
}

// src: PC_PDB_2019 (class name)
class HavokError {
public:
    // src: PC_PDB_2019 0x140635380
    virtual void assertMessage(const char* what, int id, const char* description, const char* file, int line);
};

// src: PC_PDB_2019 0x140635380
void HavokError::assertMessage(const char* what, int id, const char* description, const char* file, int line)
{
    char message[1024] = "";
    if (what) {
        strcpy_s(message, sizeof(message), what);
    }
    char idText[1024] = "";
    FormatTextBuffer(idText, sizeof(idText), " ID: 0x%X Message: ", id);
    strcat_s(message, sizeof(message), idText);
    if (description) {
        strcat_s(message, sizeof(message), description);
    }

    const char* fileName = 0;
    if (file) {
        const char* separator = strrchr(file, '\\');
        fileName = (separator && separator[1] != '\0') ? separator + 1 : 0;
    }
    BSCoreMessage::Assert(fileName ? fileName : file, line, message);
}
}   // namespace ns_HavokError_assertMessage

// @f4 0x140635490
namespace ns_hknpModifier_cacheDeactivatedCallback {
class hknpSimulationThreadContext;
class hknpModifierSharedData;
struct hknpCdBodyBase;
struct hknpCollisionCache;

class hknpModifier
{
public:
    virtual void cacheReactivatedCallback(hknpSimulationThreadContext const& tl,
                                          hknpModifierSharedData const& sharedData,
                                          hknpCdBodyBase const& cdBodyA,
                                          hknpCdBodyBase const& cdBodyB,
                                          hknpCollisionCache const* cdCache);
};

// src: PC_PDB_2019 0x140635490
void hknpModifier::cacheReactivatedCallback(hknpSimulationThreadContext const& tl,
                                            hknpModifierSharedData const& sharedData,
                                            hknpCdBodyBase const& cdBodyA,
                                            hknpCdBodyBase const& cdBodyB,
                                            hknpCollisionCache const* cdCache)
{
}
}   // namespace ns_hknpModifier_cacheDeactivatedCallback

// @f4 0x1406354a0
namespace ns_hknpModifier_cacheReactivatedCallback {
class hknpSimulationThreadContext;
class hknpModifierSharedData;
class hknpCdBodyBase;
class hknpCollisionCache;

class hknpModifier {
public:
    virtual void cacheReactivatedCallback(
        hknpSimulationThreadContext const& tl,
        hknpModifierSharedData const& sharedData,
        hknpCdBodyBase const& cdBodyA,
        hknpCdBodyBase const& cdBodyB,
        hknpCollisionCache const* cdCache);
};

// src: PC_PDB_2019 0x1406354a0
void hknpModifier::cacheReactivatedCallback(
    hknpSimulationThreadContext const& tl,
    hknpModifierSharedData const& sharedData,
    hknpCdBodyBase const& cdBodyA,
    hknpCdBodyBase const& cdBodyB,
    hknpCollisionCache const* cdCache)
{
}
}   // namespace ns_hknpModifier_cacheReactivatedCallback

// @f4 0x1406354b0
namespace ns_hkArrayBase_HavokError_hkFileLine_clear {
// hkArrayBase_HavokError_hkFileLine_clear: sets the 32-bit value at +0x08 to zero.
// src: reasoned (name unknown)
struct Object {
    uint64_t unk00;  // 00
    uint32_t value;  // 08

    void hkArrayBase_HavokError_hkFileLine_clear();
};

void Object::hkArrayBase_HavokError_hkFileLine_clear()
{
    value = 0;
}
}   // namespace ns_hkArrayBase_HavokError_hkFileLine_clear

// @f4 0x1406354c0
namespace ns_hkPointerMap_int_int_hkContainerHeapAllocator_clear {
void hkMapBase_clear_hkMap();

void hkPointerMap_int_int_hkContainerHeapAllocator_clear(void)
{
    hkMapBase_clear_hkMap();
    return;
}
}   // namespace ns_hkPointerMap_int_int_hkContainerHeapAllocator_clear

// @f4 0x1406354d0
namespace ns_hkArray_clearAndDeallocate_HavokStream {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_clearAndDeallocate_HavokStream(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 16);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_clearAndDeallocate_HavokStream

// @f4 0x140635530
namespace ns_HavokError_disableReport {
extern "C" unsigned __int64 hkString_strDup_char(const char* apString);

class HavokError : public hkReferencedObject
{
public:
    struct hkFileLine
    {
        unsigned __int64 fileHash;
        int line;
    };

    hkArray<hkFileLine, hkContainerHeapAllocator> m_disabledReports;

    virtual void disableReport(const char* apFile, int aiLine);
};

// src: PC_PDB_2019 0x140635530
void HavokError::disableReport(const char* apFile, int aiLine)
{
    char pfile[128];
    char pext[32];
    _splitpath_s(apFile, 0, 0, 0, 0, pfile, sizeof(pfile), pext, sizeof(pext));
    strcat_s(pfile, sizeof(pfile), pext);

    hkFileLine ap;
    ap.fileHash = hkString_strDup_char(pfile);
    ap.line = aiLine;
    m_disabledReports.pushBack(ap);
}
}   // namespace ns_HavokError_disableReport

// @f4 0x140635610
namespace ns_HavokError_enableAll {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

void hkMapBase_clear_hkMap(void*);

void HavokError_enableAll(Object* apArg1)
{
    hkMapBase_clear_hkMap(&apArg1->m20);
}
}   // namespace ns_HavokError_enableAll

// @f4 0x140635620
namespace ns_HavokError_enableReport {
class HavokError : public hkError // src: PC_PDB_2019 0x140635620
{
public:
	struct hkFileLine
	{
		const char* m_file;
		int m_line;
	};

	virtual void disableReport(const char* apFile, int aiLine);
	virtual void enableReport(const char* apFile, int aiLine);

	hkArray<hkFileLine, hkContainerHeapAllocator> m_disabledReports;
	hkPointerMap<int, int, hkContainerHeapAllocator> m_disabledAssertIds;
};

// src: PC_PDB_2019 0x140635620
void HavokError::enableReport(const char* apFile, int aiLine)
{
	char pfile[128];
	char pext[32];
	_splitpath_s(apFile, 0, 0, 0, 0, pfile, sizeof(pfile), pext, sizeof(pext));
	strcat_s(pfile, sizeof(pfile), pext);

	for (int i = 0; i < m_disabledReports.getSize(); ++i)
	{
		hkFileLine entry = m_disabledReports[i];
		if (hkString::strCasecmp(pfile, entry.m_file) == 0 && aiLine == entry.m_line)
		{
			hkMemoryRouter::easyFree(hkMemoryRouter::getInstance().heap(), const_cast<char*>(entry.m_file));
			m_disabledReports.removeAt(i);
			break;
		}
	}
}
}   // namespace ns_HavokError_enableReport

// @f4 0x140635760
namespace ns_HavokError_errorMessage {
// src: RTTI .?AVHavokError@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class HavokError {
public:
    virtual void errorMessage();  // vtable slot 15
    virtual void warningMessage();  // vtable slot 16
    virtual void programFlowMessage();  // vtable slot 17
    virtual void showString();  // vtable slot 18
};

// Does nothing in this class.
void HavokError::errorMessage()
{
}
}   // namespace ns_HavokError_errorMessage

// @f4 0x140635770
namespace ns_hkStreamWriter_flush {
// hkStreamWriter is a Havok stream sink; flush forces pending bytes out.
class hkStreamWriter {
public:
    virtual void flush();
};

// src: PC_PDB_2019 0x140635770
void hkStreamWriter::flush() {}
}   // namespace ns_hkStreamWriter_flush

// @f4 0x140635780
namespace ns_hkArrayBase_HavokError_hkFileLine_getCapacity {
struct Object {
    uint8_t pad0[0xc];
    uint32_t field;
};

uint32_t hkArrayBase_HavokError_hkFileLine_getCapacity(Object* obj)
{
    return obj->field & 0x3fffffff;
}
}   // namespace ns_hkArrayBase_HavokError_hkFileLine_getCapacity

// @f4 0x140635790
namespace ns_RagdollFurnitureModifier_getEnabledFunctions {
// src: RTTI .?AVRagdollFurnitureModifier@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class RagdollFurnitureModifier {
public:
    virtual uint32_t getEnabledFunctions();  // vtable slot 1
};

// Returns the constant 2 for this class.
uint32_t RagdollFurnitureModifier::getEnabledFunctions()
{
    return 2;
}
}   // namespace ns_RagdollFurnitureModifier_getEnabledFunctions

// @f4 0x1406357a0
namespace ns_hkError_getMinimumMessageLevel {
// src: PC_PDB_2019 0x1406357a0

class hkError {
public:
    enum Message {
        MESSAGE_NONE = 0
    };

    virtual Message getMinimumMessageLevel();
};

hkError::Message hkError::getMinimumMessageLevel()
{
    return MESSAGE_NONE;
}
}   // namespace ns_hkError_getMinimumMessageLevel

// @f4 0x1406357b0
namespace ns_hkArrayBase_HavokError_hkFileLine_getSize {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint8_t unknown0[8];
    int value;
};

// Reads the value through argument 1.
int hkArrayBase_HavokError_hkFileLine_getSize(Owner* p) { return p->value; }
}   // namespace ns_hkArrayBase_HavokError_hkFileLine_getSize

// @f4 0x1406357c0
namespace ns_hkPointerMap_int_int_hkContainerHeapAllocator_getWithDefault {
void hkMapBase_getWithDefault_u_int64_u_int64(unsigned __int64, unsigned __int64, unsigned __int64);

void hkPointerMap_int_int_hkContainerHeapAllocator_getWithDefault(unsigned __int64 auiArg0, unsigned int auiArg1, unsigned int auiArg2)
{
	hkMapBase_getWithDefault_u_int64_u_int64(auiArg0, (int)((unsigned int)auiArg1), (int)((unsigned int)auiArg2));
}
}   // namespace ns_hkPointerMap_int_int_hkContainerHeapAllocator_getWithDefault

// @f4 0x1406357d0
namespace ns_HavokError_hkGetFileBaseName {
uint64_t hkString_strRchr(uint64_t, int32_t);

extern unsigned char string_422[];

void HavokError_hkGetFileBaseName(uint64_t arg1, uint64_t arg2)
{
    uint64_t loopValue1 = arg2;
    uint64_t loopValue2 = static_cast<uint64_t>(0);
    for (;;) {
        const int8_t value321 = *reinterpret_cast<const int8_t*>(loopValue2 + reinterpret_cast<uintptr_t>(string_422));
        const uint64_t callResult391 = hkString_strRchr(loopValue1, static_cast<int32_t>(value321));
        loopValue1 = callResult391;
        if (!(loopValue1 == 0)) {
            loopValue1 = (loopValue1 + 1);
        }
        loopValue2 = (loopValue2 + 1);
        if (!(static_cast<int64_t>(loopValue2) < static_cast<int64_t>(2))) {
            break;
        }
    }
}
}   // namespace ns_HavokError_hkGetFileBaseName

// @f4 0x140635860
namespace ns_HavokError_isEnabled {
uint64_t hkMapBase_getWithDefault_u_int64_u_int64(uint64_t, int64_t, uint32_t);

uint64_t HavokError_isEnabled(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t callResult1 = hkMapBase_getWithDefault_u_int64_u_int64((arg1 + 0x20), static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(arg3))), 0);
    *reinterpret_cast<uint8_t*>(arg2) = static_cast<uint8_t>(static_cast<uint32_t>(callResult1) == 0);
    return arg2;
}
}   // namespace ns_HavokError_isEnabled

// @f4 0x140635890
namespace ns_HavokError_isReportEnabled {
struct FileEntry
{
    const char* name;
    uint64_t id;
};

struct FileFilter
{
    char filterState[0x10];
    FileEntry* entries;
    int32_t count;

    bool HavokError_isReportEnabled(const char* path, uint32_t id) const;
};

int hkString_strCasecmp(const char* left, const char* right);

bool FileFilter::HavokError_isReportEnabled(const char* path, uint32_t id) const
{
    if (count)
    {
        char extension[32];
        char fileName[128];
        _splitpath_s(path, 0, 0, 0, 0, fileName, sizeof(fileName), extension, sizeof(extension));
        strcat_s(fileName, sizeof(fileName), extension);

        for (int32_t index = 0; index < count; ++index)
        {
            FileEntry entry = entries[index];
            if (hkString_strCasecmp(fileName, entry.name) == 0 && id == static_cast<uint32_t>(entry.id))
                return false;
        }
    }
    return true;
}
}   // namespace ns_HavokError_isReportEnabled

// @f4 0x140635970
namespace ns_hkStreamReader_isSeekTellSupported {
// src: PC_PDB_2019 0x140635970
extern "C" int hkStreamReader_isSeekTellSupported()
{
    return 0;
}
}   // namespace ns_hkStreamReader_isSeekTellSupported

// @f4 0x140635980
namespace ns_hknpModifier_manifoldCreatedCallback {
class hknpSimulationThreadContext;
class hknpModifierSharedData;
struct hknpCdBody;

class hknpModifier
{
public:
    struct ManifoldCreatedCallbackInput;
    virtual void manifoldCreatedCallback(hknpSimulationThreadContext const& tl,
                                         hknpModifierSharedData const& sharedData,
                                         hknpCdBody const& cdBodyA,
                                         hknpCdBody const& cdBodyB,
                                         ManifoldCreatedCallbackInput* __restrict input);
};

// src: PC_PDB_2019 0x140635980
void hknpModifier::manifoldCreatedCallback(hknpSimulationThreadContext const& tl,
                                           hknpModifierSharedData const& sharedData,
                                           hknpCdBody const& cdBodyA,
                                           hknpCdBody const& cdBodyB,
                                           ManifoldCreatedCallbackInput* __restrict input)
{
}
}   // namespace ns_hknpModifier_manifoldCreatedCallback

// @f4 0x140635990
namespace ns_hknpModifier_manifoldDestroyedCallback {
// Minimal declarations of the types named in the callback signature.
class hknpSimulationThreadContext;
class hknpModifierSharedData;
struct hknpCdBody;
struct hknpManifold;

class hknpModifier
{
public:
    // src: PC_PDB_2019 0x140635990
    virtual void manifoldDestroyedCallback(hknpSimulationThreadContext const& tl,
                                         hknpModifierSharedData const& sharedData,
                                         hknpCdBody const& cdBodyA,
                                         hknpCdBody const& cdBodyB,
                                         hknpManifold* __restrict manifold);
};

// Virtual function slot 4; the default implementation has no work to do.
void hknpModifier::manifoldDestroyedCallback(hknpSimulationThreadContext const& tl,
                                           hknpModifierSharedData const& sharedData,
                                           hknpCdBody const& cdBodyA,
                                           hknpCdBody const& cdBodyB,
                                           hknpManifold* __restrict manifold)
{
}
}   // namespace ns_hknpModifier_manifoldDestroyedCallback

// @f4 0x1406359a0
namespace ns_hknpModifier_manifoldProcessCallback {
class hknpSimulationThreadContext;
class hknpModifierSharedData;
struct hknpCdBody;
struct hknpManifold;

class hknpModifier
{
public:
    virtual void manifoldProcessCallback(hknpSimulationThreadContext const& tl,
                                         hknpModifierSharedData const& sharedData,
                                         hknpCdBody const& cdBodyA,
                                         hknpCdBody const& cdBodyB,
                                         hknpManifold* __restrict manifold);
};

// src: PC_PDB_2019 0x1406359a0
void hknpModifier::manifoldProcessCallback(hknpSimulationThreadContext const& tl,
                                           hknpModifierSharedData const& sharedData,
                                           hknpCdBody const& cdBodyA,
                                           hknpCdBody const& cdBodyB,
                                           hknpManifold* __restrict manifold)
{
}
}   // namespace ns_hknpModifier_manifoldProcessCallback

// @f4 0x1406359b0
namespace ns_HavokError_message {
// src: PC_PDB_2019 0x1437182c0
extern SettingT<INISettingCollection> bDisableHavokAsserts;

// src: PC_PDB_2019 0x1406359b0
class HavokError : public hkError
{
public:
    virtual int message(Message aMessage, int aiId, const char* apDescription,
                        const char* apFile, int aiLine);

    // src: PC_PDB_2019
    virtual void disableReport(const char* file, int line);
    virtual void enableReport(const char* file, int line);
    virtual void assertMessage(const char* label, int id, const char* description,
                               const char* file, int line);
    // src: reasoned name from the severity of the message it receives
    virtual void errorMessage(const char* label, int id, const char* description,
                              const char* file, int line);
    // src: PC_PDB_2019
    virtual void warningMessage(const char* label, int id, const char* description,
                                const char* file, int line);
    virtual void programFlowMessage(const char* label, int id, const char* description,
                                    const char* file, int line);

protected:
    // src: PC_PDB_2019 0x140635890
    bool isReportEnabled(const char* file, int line);
};

// src: PC_PDB_2019 0x1406359b0
int HavokError::message(Message aMessage, int aiId, const char* apDescription,
                        const char* apFile, int aiLine)
{
    int ret = 1;
    if (aiId == -1) {
        if (!isReportEnabled(apFile, aiLine))
            ret = 0;
    } else {
        if (!isEnabled(aiId))
            ret = 0;
        else if (aMessage == MESSAGE_ASSERT && bDisableHavokAsserts.uValue.b)
            ret = 0;
    }

    if (ret) {
        switch (aMessage) {
        case MESSAGE_REPORT:
            programFlowMessage("Report", aiId, apDescription, apFile, aiLine);
            break;
        case MESSAGE_WARNING:
            warningMessage("Warning", aiId, apDescription, apFile, aiLine);
            break;
        case MESSAGE_ASSERT:
        case MESSAGE_ERROR:
            assertMessage("Assert", aiId, apDescription, apFile, aiLine);
            break;
        default:
            errorMessage("Error", aiId, apDescription, apFile, aiLine);
            break;
        }
    }

    return ret;
}
}   // namespace ns_HavokError_message

// @f4 0x140635aa0
namespace ns_hkFileSystem_mkdir {
enum hkFileSystemResult {
    HKFS_OK = 0,
    HKFS_FAIL = 1,
    HKFS_UNSUPPORTED = 2
};

class hkFileSystem {
public:
    virtual ~hkFileSystem();
    virtual hkFileSystemResult mkdir(char const* path);
};

// src: PC_PDB_2019 0x140635aa0
hkFileSystemResult hkFileSystem::mkdir(char const* path) {
    return HKFS_UNSUPPORTED;
}
}   // namespace ns_hkFileSystem_mkdir

// @f4 0x140635ab0
namespace ns_hknpModifier_modifyMotionGravity {
class hknpSimulationThreadContext;
struct hknpMotionId
{
    unsigned int m_id;   // 0x00
};
class hkVector4f;

class hknpModifier
{
public:
    virtual void modifyMotionGravity(hknpSimulationThreadContext const& tl,
                                     hknpMotionId motionId,
                                     hkVector4f& gravity);
};

// src: PC_PDB_2019 0x140635ab0
void hknpModifier::modifyMotionGravity(hknpSimulationThreadContext const& tl,
                                       hknpMotionId motionId,
                                       hkVector4f& gravity)
{
}
}   // namespace ns_hknpModifier_modifyMotionGravity

// @f4 0x140635ac0
namespace ns_HavokStreambufFactory_openWriter {
class DispatchInterface_21 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};
uint64_t HavokFileStreambufWriter_ctor(uint64_t, uint64_t);

extern uint32_t hkMemoryRouter_s_memoryRouter;

uint64_t HavokStreambufFactory_openWriter(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = hkMemoryRouter_s_memoryRouter;
    const uint64_t callResult1 = reinterpret_cast<uintptr_t>(TlsGetValue(static_cast<DWORD>(value1)));
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(callResult1 + 0x58);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface_21*>(value3)->Invoke(0x20);
    if (!(callResult2 == 0)) {
        return HavokFileStreambufWriter_ctor(callResult2, arg2);
    }
    return callResult2;
}
}   // namespace ns_HavokStreambufFactory_openWriter

// @f4 0x140635b00
namespace ns_hknpModifier_postCompositeQueryAabb {
// src: PC_PDB_2019 0x140635b00

class hknpSimulationThreadContext;
class hknpModifierSharedData;
struct hknpAabbQuery;
struct hknpShapeQueryInfo;

class hknpModifier
{
public:
    virtual int postCompositeQueryAabb(
        hknpSimulationThreadContext const& tl,
        hknpModifierSharedData const& sharedData,
        hknpAabbQuery const& aabbQuery,
        hknpShapeQueryInfo const& queryShapeInfo,
        hknpShapeQueryInfo const& targetShapeInfo,
        unsigned int* keys,
        int numKeys,
        int maxNumKeys);
};

int hknpModifier::postCompositeQueryAabb(
    hknpSimulationThreadContext const& tl,
    hknpModifierSharedData const& sharedData,
    hknpAabbQuery const& aabbQuery,
    hknpShapeQueryInfo const& queryShapeInfo,
    hknpShapeQueryInfo const& targetShapeInfo,
    unsigned int* keys,
    int numKeys,
    int maxNumKeys)
{
    return numKeys;
}
}   // namespace ns_hknpModifier_postCompositeQueryAabb

// @f4 0x140635b10
namespace ns_hknpModifier_postConstraintExport {
class hknpSimulationThreadContext;
struct hknpSolverInfo;
struct hknpCdBodyBase;
struct hknpManifoldCollisionCache;
struct hknpStreamContactJacobian;

class hknpModifier
{
public:
    virtual void postContactJacobianReused(hknpSimulationThreadContext const& tl,
                                           hknpSolverInfo const& solverInfo,
                                           hknpCdBodyBase const& cdBodyA,
                                           hknpCdBodyBase const& cdBodyB,
                                           hknpManifoldCollisionCache* cache,
                                           hknpStreamContactJacobian* jac);
};

// src: PC_PDB_2019 0x140635b10
void hknpModifier::postContactJacobianReused(hknpSimulationThreadContext const& tl,
                                             hknpSolverInfo const& solverInfo,
                                             hknpCdBodyBase const& cdBodyA,
                                             hknpCdBodyBase const& cdBodyB,
                                             hknpManifoldCollisionCache* cache,
                                             hknpStreamContactJacobian* jac)
{
}
}   // namespace ns_hknpModifier_postConstraintExport

// @f4 0x140635b20
namespace ns_hknpModifier_postContactImpulseClipped {
class hknpSimulationThreadContext;

class hknpModifier
{
public:
    struct ContactSolverCallbackInput;
    virtual void postContactImpulseClipped(hknpSimulationThreadContext const& tl,
                                           ContactSolverCallbackInput const& input,
                                           float const& sumContactImpulseUnclipped,
                                           float const& sumContactImpulseClipped);
};

// src: PC_PDB_2019 0x140635b20
void hknpModifier::postContactImpulseClipped(hknpSimulationThreadContext const& tl,
                                             ContactSolverCallbackInput const& input,
                                             float const& sumContactImpulseUnclipped,
                                             float const& sumContactImpulseClipped)
{
}
}   // namespace ns_hknpModifier_postContactImpulseClipped

// @f4 0x140635b30
namespace ns_hknpModifier_postContactJacobianReused {
class hknpSimulationThreadContext;
class hkVector4f;

class hknpModifier
{
public:
    struct ContactSolverCallbackInput;
    virtual void postContactSolve(hknpSimulationThreadContext const& tl,
                                  ContactSolverCallbackInput const& input,
                                  hkVector4f const& contactImpulses,
                                  float frictionFactor);
};

// src: PC_PDB_2019 0x140635b30
void hknpModifier::postContactSolve(hknpSimulationThreadContext const& tl,
                                    ContactSolverCallbackInput const& input,
                                    hkVector4f const& contactImpulses,
                                    float frictionFactor)
{
}
}   // namespace ns_hknpModifier_postContactJacobianReused

// @f4 0x140635b40
namespace ns_hknpModifier_postContactJacobianSetup {
class hknpSimulationThreadContext;
struct hknpSolverInfo;
struct hknpCdBodyBase;
struct hknpManifoldCollisionCache;
struct hknpManifold;
struct hknpContactJacobian;

class hknpModifier
{
public:
    virtual void postContactJacobianSetup(hknpSimulationThreadContext const& tl,
                                          hknpSolverInfo const& solverInfo,
                                          hknpCdBodyBase const& cdBodyA,
                                          hknpCdBodyBase const& cdBodyB,
                                          hknpManifoldCollisionCache const* cache,
                                          hknpManifold const* manifold,
                                          hknpContactJacobian* jacobian,
                                          int mxJacIdx);
};

// src: PC_PDB_2019 0x140635b40
void hknpModifier::postContactJacobianSetup(hknpSimulationThreadContext const& tl,
                                            hknpSolverInfo const& solverInfo,
                                            hknpCdBodyBase const& cdBodyA,
                                            hknpCdBodyBase const& cdBodyB,
                                            hknpManifoldCollisionCache const* cache,
                                            hknpManifold const* manifold,
                                            hknpContactJacobian* jacobian,
                                            int mxJacIdx)
{
}
}   // namespace ns_hknpModifier_postContactJacobianSetup

// @f4 0x140635b50
namespace ns_hknpModifier_postContactSolve {
class HavokError {
public:
    virtual void programFlowMessage(char const* apWhat, int, char const* apDescription, char const* apFile, int aiLine);
};

// src: PC_PDB_2019 0x140635b50
void HavokError::programFlowMessage(char const* apWhat, int, char const* apDescription, char const* apFile, int aiLine) {}
}   // namespace ns_hknpModifier_postContactSolve

// @f4 0x140635b60
namespace ns_HavokError_programFlowMessage {
// src: RTTI .?AVHavokError@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class HavokError {
public:
    virtual void errorMessage();  // vtable slot 15
    virtual void warningMessage();  // vtable slot 16
    virtual void programFlowMessage();  // vtable slot 17
    virtual void showString();  // vtable slot 18
};

// Does nothing in this class.
void HavokError::programFlowMessage()
{
}
}   // namespace ns_HavokError_programFlowMessage

// @f4 0x140635b70
namespace ns_hkArray_HavokError_hkFileLine_hkContainerHeapAllocator_pushBack {
struct Entry
{
    uint8_t data[0x10];
};

struct Array
{
    Entry* entries;
    int32_t count;
    int32_t capacity;
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];

void hkArrayUtil_reserveMore(void* source, Array* array, int entrySize);

void hkArray_HavokError_hkFileLine_hkContainerHeapAllocator_pushBack(Array* array, const Entry* source)
{
    if (array->count == (array->capacity & 0x3fffffff))
        hkArrayUtil_reserveMore(hkContainerHeapAllocator_s_alloc, array, sizeof(Entry));
    Entry* entry = array->entries + array->count;
    if (entry)
        *entry = *source;
    ++array->count;
}
}   // namespace ns_hkArray_HavokError_hkFileLine_hkContainerHeapAllocator_pushBack

// @f4 0x140635bd0
namespace ns_hkPointerMap_int_int_hkContainerHeapAllocator_remove {
void hkMapBase_remove_u_int64(unsigned __int64, unsigned __int64, unsigned __int64);

unsigned __int64 hkPointerMap_int_int_hkContainerHeapAllocator_remove(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned int auiArg2)
{
	hkMapBase_remove_u_int64(auiArg0, auiArg1, (int)((unsigned int)auiArg2));
	return auiArg1;
}
}   // namespace ns_hkPointerMap_int_int_hkContainerHeapAllocator_remove

// @f4 0x140635bf0
namespace ns_hkFileSystem_remove {
struct Obj
{
    int hkFileSystem_remove();
};

int Obj::hkFileSystem_remove()
{
    return 2;
}
}   // namespace ns_hkFileSystem_remove

// @f4 0x140635c50
namespace ns_hkSingleton_hkError_replaceInstance {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();

protected:
    virtual void deleteThisReferencedObject() const;

public:
    uint16_t GetMemorySize() const { return m_memSize; }

    void removeReference() const
    {
        if (GetMemorySize() != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                RefCountWord word;
                word.raw = static_cast<uint32_t>(oldValue);
                word.bits.count = word.bits.count - 1;
                newValue = static_cast<long>(word.raw);
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount), newValue, oldValue) != oldValue);
            if (static_cast<uint16_t>(newValue) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    // Lower half: reference count; upper half: allocation size (0 for objects that are not heap allocated).
    union RefCountWord {
        uint32_t raw;
        struct {
            uint32_t count : 16;
            uint32_t size : 16;
        } bits;
    };

    union {
        mutable uint32_t m_memSizeAndRefCount;  // 08
        struct {
            uint16_t m_refCount;  // 08
            uint16_t m_memSize;   // 0A
        };
    };
};

class hkError : public hkReferencedObject {
};

// hkSingleton<hkError>::s_instance
extern hkError* hkSingleton_hkError_s_instance;

template <class T>
class hkSingleton {
public:
    static void replaceInstance(T* p);
};

// src: PC_PDB_2019 0x140635c50
template <>
void hkSingleton<hkError>::replaceInstance(hkError* p)
{
    if (hkSingleton_hkError_s_instance) {
        hkSingleton_hkError_s_instance->removeReference();
    }
    hkSingleton_hkError_s_instance = p;
}
}   // namespace ns_hkSingleton_hkError_replaceInstance

// @f4 0x140635cb0
namespace ns_hkSingleton_hkFileSystem_replaceInstance {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void v1();
    virtual void v2();
    virtual void deleteThisReferencedObject() const;   // 18
    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long lOld, lNew;
            do {
                lOld = m_refCountWord;
                lNew = (((lOld - 1) ^ lOld) & 0xffff) ^ lOld;
            } while (_InterlockedCompareExchange(&m_refCountWord, lNew, lOld) != lOld);
            if (static_cast<uint16_t>(lNew) == 0)
                deleteThisReferencedObject();
        }
    }
    union {
        mutable volatile long m_refCountWord;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };
};

template <class T>
class hkRefPtr {
public:
    ~hkRefPtr() {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }
    T* m_pntr;
};

class hkFileSystem : public hkReferencedObject {};
extern hkFileSystem* hkSingleton_hkFileSystem_s_instance;   // hkSingleton<hkFileSystem>::s_instance
template <class T>
class hkSingleton {
public:
    static void replaceInstance(T* t);
};

// src: PC_PDB_2019 0x140635cb0
template <>
void hkSingleton<hkFileSystem>::replaceInstance(hkFileSystem* t) {
    if (hkSingleton_hkFileSystem_s_instance)
        hkSingleton_hkFileSystem_s_instance->removeReference();
    hkSingleton_hkFileSystem_s_instance = t;
}
}   // namespace ns_hkSingleton_hkFileSystem_replaceInstance

// @f4 0x140635d20
namespace ns_hkError_sectionBegin {
// src: PC_PDB_2019 (hkError), 16 bytes
class hkError {
public:
    virtual void sectionEnd();
};

// Nothing to close.
// src: PC_PDB_2019 0x140635d20
void hkError::sectionEnd()
{
}
}   // namespace ns_hkError_sectionBegin

// @f4 0x140635d30
namespace ns_hkError_sectionEnd {
// src: PC_PDB_2019 (hkError), 16 bytes
class hkError {
public:
    virtual void sectionEnd();
};

// Nothing to close.
// src: PC_PDB_2019 0x140635d30
void hkError::sectionEnd()
{
}
}   // namespace ns_hkError_sectionEnd

// @f4 0x140635d40
namespace ns_HavokError_setEnabled {
struct Object;
struct Local20;

struct Member20_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x20];
	Member20_Object k20;
};

struct Local20
{
	char pad00[0x8];
};

extern char hkContainerHeapAllocator_s_alloc[];
void hkMapBase_remove_u_int64(void*, void*, unsigned __int64);
void hkMapBase_insert_hkMemoryAllocator_u_int64_u_int64(void*, void*, unsigned __int64, unsigned int);

void HavokError_setEnabled(Object* apThis, unsigned int auiArg1, unsigned char auiArg2)
{
	Local20 kLocal20;
	if ((unsigned char)auiArg2)
	{
	hkMapBase_remove_u_int64(&apThis->k20, &kLocal20, (int)((unsigned int)auiArg1));
	return;
	}
	hkMapBase_insert_hkMemoryAllocator_u_int64_u_int64(&apThis->k20, hkContainerHeapAllocator_s_alloc, (int)((unsigned int)auiArg1), 1);
}
}   // namespace ns_HavokError_setEnabled

// @f4 0x140635d80
namespace ns_hkError_setMinimumMessageLevel {
// src: PC_PDB_2019 (HavokError), 48 bytes
class HavokError {
public:
    virtual void warningMessage(const char* apWhat, int, const char* apDescription,
                                const char* apFile, int aiLine);
};

// Nothing to report through the error handler.
// src: PC_PDB_2019 0x140635d80
void HavokError::warningMessage(const char* apWhat, int, const char* apDescription,
                                const char* apFile, int aiLine)
{
}
}   // namespace ns_hkError_setMinimumMessageLevel

// @f4 0x140635d90
namespace ns_HavokError_showString {
// src: RTTI .?AVHavokError@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class HavokError {
public:
    virtual void errorMessage();  // vtable slot 15
    virtual void warningMessage();  // vtable slot 16
    virtual void programFlowMessage();  // vtable slot 17
    virtual void showString();  // vtable slot 18
};

// Does nothing in this class.
void HavokError::showString()
{
}
}   // namespace ns_HavokError_showString

// @f4 0x140635da0
namespace ns_HavokError_warningMessage {
// src: RTTI .?AVHavokError@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class HavokError {
public:
    virtual void errorMessage();  // vtable slot 15
    virtual void warningMessage();  // vtable slot 16
    virtual void programFlowMessage();  // vtable slot 17
    virtual void showString();  // vtable slot 18
};

// Does nothing in this class.
void HavokError::warningMessage()
{
}
}   // namespace ns_HavokError_warningMessage
