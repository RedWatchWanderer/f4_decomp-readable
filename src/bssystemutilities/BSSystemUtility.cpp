// Functions of bssystemutilities/BSSystemUtility in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include "MemoryManager.h"
#include "BSFixedString.h"
#include "BSTArray.h"

// @f4 0x14292c470
namespace ns_BSSystemUtility_dtor {
struct CallbackVtbl
{
    void* copied[4];
    void (*DeleteThis)(void* impl, bool local);
};

struct StoredCallback
{
    unsigned char opaque[0x18];
    void* _Impl;
};

// src: RTTI (class name)
class BSSystemUtility
{
public:
    virtual ~BSSystemUtility();

    char pad08[0xc0 - 0x8];
    StoredCallback callback;      // 0xc0
};

BSSystemUtility::~BSSystemUtility()
{
    StoredCallback* cb = &callback;
    void* impl = cb->_Impl;
    if (impl != nullptr)
    {
        CallbackVtbl* vtbl = *(CallbackVtbl**)impl;
        bool local = (impl != (void*)cb);
        vtbl->DeleteThis(impl, local);
        cb->_Impl = nullptr;
    }
    impl = cb->_Impl;
    if (impl != nullptr)
    {
        CallbackVtbl* vtbl = *(CallbackVtbl**)impl;
        bool local = (impl != (void*)cb);
        vtbl->DeleteThis(impl, local);
        cb->_Impl = nullptr;
    }
}
}   // namespace ns_BSSystemUtility_dtor

// @f4 0x14292c4d0
namespace ns_BSSystemUtility_Initialize {
struct BSSysInfoSystemUtility;
struct BSGameDataSystemUtility;
struct BSCacheDriveSystemUtility;

struct BSDiscBootSystemUtility {
    virtual ~BSDiscBootSystemUtility();
    virtual void Initialize(const char* defaultTitleID, unsigned int defaultParentalLevel, bool allowDiscEjectChange);
};

struct BSSaveDataSystemUtility {
    virtual ~BSSaveDataSystemUtility();
    virtual void Initialize();
};

struct BSSystemUtilitiesStrings {
    virtual ~BSSystemUtilitiesStrings();
    virtual void Initialize();
};

BSSysInfoSystemUtility& BSSysInfoSystemUtility_QInstance();
BSGameDataSystemUtility& BSGameDataSystemUtility_QInstance();
BSDiscBootSystemUtility& BSDiscBootSystemUtility_QInstance();
BSSaveDataSystemUtility& BSSaveDataSystemUtility_QInstance();
BSSystemUtilitiesStrings& BSSystemUtilitiesStrings_QInstance();
BSCacheDriveSystemUtility& BSCacheDriveSystemUtility_QInstance();
void BSSysInfoSystemUtility_Initialize(BSSysInfoSystemUtility*);
void BSGameDataSystemUtility_Initialize(BSGameDataSystemUtility*);
void BSCacheDriveSystemUtility_Initialize(BSCacheDriveSystemUtility*, bool);

struct BSSystemUtility {
    virtual ~BSSystemUtility();
    virtual void Update();
    virtual void Shutdown();
    virtual void InitializePlatform(const char* title, const char* defaultTitleID,
        unsigned int defaultParentalLevel, bool allowDiscEjectChange, bool clearCacheDrive);
    void Destroy();
    void Initialize(const char*, const char*, unsigned int, bool, bool, const void*, const void*);

    char titleName[128];
    const void* networkId;
    const void* networkSignature;
};

// src: PC_PDB_2019 0x14292c4d0
void BSSystemUtility::Initialize(const char* title, const char* defaultTitleID,
    unsigned int defaultParentalLevel, bool allowDiscEjectChange, bool clearCacheDrive,
    const void* titleNetworkId, const void* titleNetworkSignature)
{
    Destroy();
    if (title) {
        size_t length = strlen(title);
        const size_t maxLength = sizeof(titleName) - 1;
        length = length > maxLength ? maxLength : length;
        strncpy_s(titleName, length + 1, title, length);
    }

    networkId = titleNetworkId;
    networkSignature = titleNetworkSignature;
    BSSysInfoSystemUtility_Initialize(&BSSysInfoSystemUtility_QInstance());
    BSGameDataSystemUtility_Initialize(&BSGameDataSystemUtility_QInstance());
    BSDiscBootSystemUtility_QInstance().Initialize(defaultTitleID, defaultParentalLevel, allowDiscEjectChange);
    BSSaveDataSystemUtility_QInstance().Initialize();
    BSSystemUtilitiesStrings_QInstance().Initialize();
    BSCacheDriveSystemUtility_Initialize(&BSCacheDriveSystemUtility_QInstance(), clearCacheDrive);
    InitializePlatform(title, defaultTitleID, defaultParentalLevel, allowDiscEjectChange,
        clearCacheDrive);
}
}   // namespace ns_BSSystemUtility_Initialize

// @f4 0x14292c5f0
namespace ns_BSSystemUtility_Destroy {
class Resettable
{
public:
    virtual void v0();
    virtual void v1();
    virtual void Reset();       // 0x10
};

struct Manager;
struct Pool;

Manager* BSSysInfoSystemUtility_QInstance() throw();
void BSSysInfoSystemUtility_Destroy(Manager* manager) throw();
Resettable* BSDiscBootSystemUtility_QInstance() throw();
Resettable* BSSaveDataSystemUtility_QInstance() throw();
Resettable* BSSystemUtilitiesStrings_QInstance() throw();
Pool* BSGameDataSystemUtility_QInstance() throw();
void BSGameDataSystemUtility_Destroy(Pool* pool) throw();
Pool* BSCacheDriveSystemUtility_QInstance() throw();
void BSCacheDriveSystemUtility_Destroy(Pool* pool) throw();

class Owner
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Clear();       // 0x20
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void Finish(uint32_t flag);     // 0x98

    void BSSystemUtility_Destroy();

    uint8_t block[0x80];            // 0x08
    char pad88[0x98 - 0x88];
    uint64_t v98;                   // 0x98
    uint64_t va0;                   // 0xa0
    char padA8[0xb8 - 0xa8];
    uint32_t vb8;                   // 0xb8
    uint8_t vbc;                    // 0xbc
    char padBd[0xe0 - 0xbd];
    uint32_t ve0;                   // 0xe0
    uint8_t ve4;                    // 0xe4
};

void Owner::BSSystemUtility_Destroy()
{
    ve4 = 0;
    BSSysInfoSystemUtility_Destroy(BSSysInfoSystemUtility_QInstance());
    BSDiscBootSystemUtility_QInstance()->Reset();
    BSSaveDataSystemUtility_QInstance()->Reset();
    BSSystemUtilitiesStrings_QInstance()->Reset();
    BSGameDataSystemUtility_Destroy(BSGameDataSystemUtility_QInstance());
    BSCacheDriveSystemUtility_Destroy(BSCacheDriveSystemUtility_QInstance());
    memset(block, 0, sizeof(block));
    vbc = 0;
    vb8 = 0;
    v98 = 0;
    va0 = 0;
    Clear();
    ve0 = 0;
    Finish(0);
}
}   // namespace ns_BSSystemUtility_Destroy

// @f4 0x14292c6c0
namespace ns_BSSystemUtility_Update {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
};


void BSSystemUtility_Update(__int64 self)
{
    (*(__int64*)((char*)((__int64)(self))));
    ((vc0*)((__int64)(self)))->s5();
    return;
}
}   // namespace ns_BSSystemUtility_Update

// @f4 0x14292c6d0
namespace ns_BSSystemUtility_GetUserSignedIn {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
};


void BSSystemUtility_GetUserSignedIn(__int64 self)
{
    (*(__int64*)((char*)((__int64)(self))));
    ((vc0*)((__int64)(self)))->s6();
    return;
}
}   // namespace ns_BSSystemUtility_GetUserSignedIn

// @f4 0x14292c6e0
namespace ns_BSSystemUtility_GetUserNameA {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
};


void BSSystemUtility_GetUserNameA(__int64 self)
{
    (*(__int64*)((char*)((__int64)(self))));
    ((vc0*)((__int64)(self)))->s7();
    return;
}
}   // namespace ns_BSSystemUtility_GetUserNameA

// @f4 0x14292c6f0
namespace ns_BSSystemUtility_GetUserIcon {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
};


void BSSystemUtility_GetUserIcon(__int64 self)
{
    (*(__int64*)((char*)((__int64)(self))));
    ((vc0*)((__int64)(self)))->s8();
    return;
}
}   // namespace ns_BSSystemUtility_GetUserIcon

// @f4 0x14292c700
namespace ns_BSSystemUtility_AuthenticateUser {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
};


void BSSystemUtility_AuthenticateUser(Object* apArg1)
{
    apArg1->vf22();
}
}   // namespace ns_BSSystemUtility_AuthenticateUser

// @f4 0x14292c710
namespace ns_BSSystemUtility_DisplaySelectUserDialog {
// src: PC_PDB_2019 0x14292c710
class BSSystemUtility
{
public:
    void DisplayNoUserWarningDialog();

private:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();

    // src: reasoned from the warning dialog wrapper
    virtual void DisplayNoUserWarningDialogImpl();
};

// src: PC_PDB_2019 0x14292c710
void BSSystemUtility::DisplayNoUserWarningDialog()
{
    DisplayNoUserWarningDialogImpl();
}
}   // namespace ns_BSSystemUtility_DisplaySelectUserDialog

// @f4 0x14292c720
namespace ns_BSSystemUtility_DisplaySelectUserDialogAsync {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
};


void BSSystemUtility_DisplaySelectUserDialogAsync(__int64 self)
{
    (*(__int64*)((char*)((__int64)(self))));
    ((vc0*)((__int64)(self)))->s11();
    return;
}
}   // namespace ns_BSSystemUtility_DisplaySelectUserDialogAsync

// @f4 0x14292c730
namespace ns_BSSystemUtility_DisplayNoUserWarningDialog {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
};


void BSSystemUtility_DisplayNoUserWarningDialog(__int64 self)
{
    (*(__int64*)((char*)((__int64)(self))));
    ((vc0*)((__int64)(self)))->s10();
    return;
}
}   // namespace ns_BSSystemUtility_DisplayNoUserWarningDialog

// @f4 0x14292c740
namespace ns_BSSystemUtility_DisplayMarketplaceDialog {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
};


void BSSystemUtility_DisplayMarketplaceDialog(__int64 self)
{
    (*(__int64*)((char*)((__int64)(self))));
    ((vc0*)((__int64)(self)))->s12();
    return;
}
}   // namespace ns_BSSystemUtility_DisplayMarketplaceDialog

// @f4 0x14292c750
namespace ns_BSSystemUtility_GetAdditionalContentIsOwned {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
};


void BSSystemUtility_GetAdditionalContentIsOwned(__int64 self)
{
    (*(__int64*)((char*)((__int64)(self))));
    ((vc0*)((__int64)(self)))->s13();
    return;
}
}   // namespace ns_BSSystemUtility_GetAdditionalContentIsOwned

// @f4 0x14292c760
namespace ns_BSSystemUtility_GetAdditionalContentIsAvailable {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
};


void BSSystemUtility_GetAdditionalContentIsAvailable(__int64 self)
{
    (*(__int64*)((char*)((__int64)(self))));
    ((vc0*)((__int64)(self)))->s15();
    return;
}
}   // namespace ns_BSSystemUtility_GetAdditionalContentIsAvailable

// @f4 0x14292c770
namespace ns_BSSystemUtility_GetAdditionalContentIsInstalled {
// src: PC_PDB_2019 0x14292c770
class BSSystemUtility
{
public:
    bool GetAdditionalContentIsInstalled(unsigned int aDLCIndex) const;

private:
    // src: reasoned from virtual dispatch order. Earlier slots are unidentified.
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual bool GetAdditionalContentIsInstalledImpl(unsigned int aDLCIndex) const;
};

// src: PC_PDB_2019 0x14292c770
bool BSSystemUtility::GetAdditionalContentIsInstalled(unsigned int aDLCIndex) const
{
    return GetAdditionalContentIsInstalledImpl(aDLCIndex);
}
}   // namespace ns_BSSystemUtility_GetAdditionalContentIsInstalled

// @f4 0x14292c780
namespace ns_BSSystemUtility_GetAdditionalContentIsDownloaded {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
};


void BSSystemUtility_GetAdditionalContentIsDownloaded(Object* apArg1)
{
    apArg1->vf16();
}
}   // namespace ns_BSSystemUtility_GetAdditionalContentIsDownloaded

// @f4 0x14292c790
namespace ns_BSSystemUtility_DeleteAdditionalContent {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
};


void BSSystemUtility_DeleteAdditionalContent(Object* apArg1)
{
    apArg1->vf17();
}
}   // namespace ns_BSSystemUtility_DeleteAdditionalContent

// @f4 0x14292c7a0
namespace ns_BSSystemUtility_GetAdditionalContentDataPrefix {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
};


void BSSystemUtility_GetAdditionalContentDataPrefix(Object* apArg1)
{
    apArg1->vf18();
}
}   // namespace ns_BSSystemUtility_GetAdditionalContentDataPrefix

// @f4 0x14292c7b0
namespace ns_BSSystemUtility_SetUserFromController {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
};


void BSSystemUtility_SetUserFromController(Object* apArg1)
{
    apArg1->vf20();
}
}   // namespace ns_BSSystemUtility_SetUserFromController

// @f4 0x14292c7c0
namespace ns_BSSystemUtility_ResumeDeferredSignOut {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
};


void BSSystemUtility_ResumeDeferredSignOut(Object* apArg1)
{
    apArg1->vf21();
}
}   // namespace ns_BSSystemUtility_ResumeDeferredSignOut

// @f4 0x14292c7d0
namespace ns_BSSystemUtility_SetLostFocus {
// The object whose mode changes.  src: reasoned name
struct ModeOwner {
    uint8_t m_pad00[0xa0];
    void (*m_callback)(uint32_t mode);  // +0xa0
    uint8_t m_padA8[0x14];
    uint8_t m_modeBC;                   // +0xbc
};

// Notifies the owner when the mode changes, then records the new mode.
// src: reasoned name
void SetMode(ModeOwner* self, uint8_t mode)
{
    if (mode != self->m_modeBC && self->m_callback != 0)
        self->m_callback(mode);

    self->m_modeBC = mode;
}
}   // namespace ns_BSSystemUtility_SetLostFocus

// @f4 0x14292c830
namespace ns_BSSystemUtility_RequireMinimumProcessorResources {
class Object {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void SetActive(bool active);  // slot 19
    char pad08[0xd8];
    int32_t users;  // E0
};

// Adds or removes a user and reports whether any are left (slot 19).
void BSSystemUtility_RequireMinimumProcessorResources(Object* object, bool add)
{
    object->users += add ? 1 : -1;
    object->SetActive(object->users > 0);
}
}   // namespace ns_BSSystemUtility_RequireMinimumProcessorResources

// @f4 0x14292c860
namespace ns_BSSystemUtility_ctor {
uint64_t memset_2(uint64_t, uint32_t, uint32_t);

extern unsigned char BSSystemUtility_vftable[];

uint64_t BSSystemUtility_ctor(uint64_t self)
{
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(BSSystemUtility_vftable);
    *reinterpret_cast<uint64_t*>((self + 8) + 0x80) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>((self + 8) + 0x88) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>((self + 8) + 0x90) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>((self + 8) + 0x98) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>((self + 8) + 0xa8) = 0;
    *reinterpret_cast<uint8_t*>((self + 8) + 0xac) = static_cast<uint8_t>(0);
    *reinterpret_cast<uint32_t*>((self + 8) + 0xb0) = 0;
    *reinterpret_cast<uint16_t*>((self + 8) + 0xb4) = static_cast<uint16_t>(0);
    *reinterpret_cast<uint64_t*>((self + 8) + 0xd0) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>((self + 8) + 0xd8) = 0;
    *reinterpret_cast<uint16_t*>((self + 8) + 0xdc) = static_cast<uint16_t>(0);
    memset_2((self + 8), 0, 0x80);
    return self;
}
}   // namespace ns_BSSystemUtility_ctor

// @f4 0x14292c8f0
namespace ns_BSSystemUtility_scalar_deleting_dtor {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0xb8];
    unsigned char mc0; // +0xc0
};

struct Object2
{
    uint8_t pad0[0x18];
    Object3* m18; // +0x18
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void* vf4(bool);
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char BSSystemUtility_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, Object*, int);
void* MemoryManager_UpdateInitState(void*, void*);

Object* BSSystemUtility_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = BSSystemUtility_vftable;
    Object2* sub = (Object2*)&apArg1->mc0;
    if (sub->m18 != 0)
    {
        sub->m18->vf4(((void*)sub->m18 != (void*)sub));
        sub->m18 = 0;
    }
    if (sub->m18 != 0)
    {
        sub->m18->vf4(((void*)sub->m18 != (void*)sub));
        sub->m18 = 0;
    }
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
}   // namespace ns_BSSystemUtility_scalar_deleting_dtor

// @f4 0x14292c9a0
namespace ns_BSSystemUtility_DoAuthenticateUser {
class BSSystemUtility;

void BSSystemUtility_DoAuthenticateUser(BSSystemUtility*)
{
}
}   // namespace ns_BSSystemUtility_DoAuthenticateUser

// @f4 0x14292c9b0
namespace ns_BSSystemUtility_DoDestroy {
class BSSystemUtility;

void BSSystemUtility_DoDestroy(BSSystemUtility*)
{
}
}   // namespace ns_BSSystemUtility_DoDestroy

// @f4 0x14292c9c0
namespace ns_BSSystemUtility_DoDisplayMarketplaceDialog {
class BSSystemUtility;

void BSSystemUtility_DoDisplayMarketplaceDialog(BSSystemUtility*)
{
}
}   // namespace ns_BSSystemUtility_DoDisplayMarketplaceDialog

// @f4 0x14292c9d0
namespace ns_BSSystemUtility_DoGetAdditionalContentIsAvailable {
class BSSystemUtility;

bool BSSystemUtility_DoGetAdditionalContentIsAvailable(const BSSystemUtility*)
{
    return false;
}
}   // namespace ns_BSSystemUtility_DoGetAdditionalContentIsAvailable

// @f4 0x14292c9e0
namespace ns_BSSystemUtility_DoGetAdditionalContentIsDownloaded {
class BSSystemUtility;

bool BSSystemUtility_DoGetAdditionalContentIsDownloaded(const BSSystemUtility*)
{
    return false;
}
}   // namespace ns_BSSystemUtility_DoGetAdditionalContentIsDownloaded

// @f4 0x14292c9f0
namespace ns_BSSystemUtility_DoGetAdditionalContentIsInstalled {
class BSSystemUtility;

bool BSSystemUtility_DoGetAdditionalContentIsInstalled(const BSSystemUtility*)
{
    return false;
}
}   // namespace ns_BSSystemUtility_DoGetAdditionalContentIsInstalled

// @f4 0x14292ca00
namespace ns_BSSystemUtility_DoGetAdditionalContentIsOwned {
class BSSystemUtility;

bool BSSystemUtility_DoGetAdditionalContentIsOwned(const BSSystemUtility*)
{
    return false;
}
}   // namespace ns_BSSystemUtility_DoGetAdditionalContentIsOwned

// @f4 0x14292ca10
namespace ns_BSSystemUtility_DoInitialize {
class BSSystemUtility;

void BSSystemUtility_DoInitialize(BSSystemUtility*)
{
}
}   // namespace ns_BSSystemUtility_DoInitialize

// @f4 0x14292ca20
namespace ns_BSSystemUtility_DoUpdate {
class BSSystemUtility;

void BSSystemUtility_DoUpdate(BSSystemUtility*)
{
}
}   // namespace ns_BSSystemUtility_DoUpdate

// @f4 0x14292ca30
namespace ns_BSSystemUtility_GetAuthenticationInfo {
class BSSystemUtility;

void BSSystemUtility_GetAuthenticationInfo(BSSystemUtility*)
{
}
}   // namespace ns_BSSystemUtility_GetAuthenticationInfo
