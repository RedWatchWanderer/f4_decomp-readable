// Functions of Havok/behavior/behavior/utils/hkbSceneModifierUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <new>
#include <intrin.h>
#include <windows.h>
#include <Windows.h>
#include <emmintrin.h>
#include <xmmintrin.h>

// @f4 0x1419b7f90
namespace ns_hkbAttachmentSceneModifier_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
};

extern unsigned char hkbAttachmentSceneModifier_vftable[];

Object* hkbAttachmentSceneModifier_ctor(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m10 = 0;
    apArg1->m0 = hkbAttachmentSceneModifier_vftable;
    return apArg1;
}
}   // namespace ns_hkbAttachmentSceneModifier_ctor

// @f4 0x1419b7fc0
namespace ns_hkbAttachmentSceneModifier_modify {
// src: PC_PDB_2019 0x1419b7fc0

template<class T>
class hkArray
{
public:
    int getSize() const
    {
        return m_size;
    }

private:
    T *m_data;       // 0x00
    int m_size;      // 0x08
    int m_capacity;  // 0x0c
};

struct hkbSceneCharacters
{
public:
    int getNumCharacters() const
    {
        return m_characterInfos.getSize();
    }

private:
    __int64 m_characterOutputsKey;    // 0x00
    __int64 m_characterOutputsValue;  // 0x08
    hkArray<void *> m_characterInfos; // 0x10
};

class hkbAttachmentManager
{
public:
    void update(float timestep, hkbSceneCharacters &sceneCharacters, bool bSomething);
};

class hkbAttachmentSceneModifier
{
public:
    virtual void modify(hkbSceneCharacters &sceneCharacters, float timestep);

private:
    __int64 m_unknown08;                       // 0x08
    hkbAttachmentManager *m_attachmentManager; // 0x10
};

void hkbAttachmentSceneModifier::modify(hkbSceneCharacters &sceneCharacters, float timestep)
{
    if (m_attachmentManager && timestep > 0.0f && sceneCharacters.getNumCharacters() > 0)
        return m_attachmentManager->update(timestep, sceneCharacters, false);
}
}   // namespace ns_hkbAttachmentSceneModifier_modify

// @f4 0x1419b7ff0
namespace ns_hkbAttachmentFixupSceneModifier_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
};

extern unsigned char hkbAttachmentFixupSceneModifier_vftable[];

Object* hkbAttachmentFixupSceneModifier_ctor(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m10 = 0;
    apArg1->m0 = hkbAttachmentFixupSceneModifier_vftable;
    return apArg1;
}
}   // namespace ns_hkbAttachmentFixupSceneModifier_ctor

// @f4 0x1419b8020
namespace ns_hkbAttachmentFixupSceneModifier_modify {
// src: PC_PDB_2019 0x1419b8020

template<class T>
class hkArray
{
public:
    int getSize() const
    {
        return m_size;
    }

private:
    T *m_data;       // 0x00
    int m_size;      // 0x08
    int m_capacity;  // 0x0c
};

struct hkbSceneCharacters
{
public:
    int getNumCharacters() const
    {
        return m_characterInfos.getSize();
    }

private:
    __int64 m_characterOutputsKey;    // 0x00
    __int64 m_characterOutputsValue;  // 0x08
    hkArray<void *> m_characterInfos; // 0x10
};

class hkbAttachmentManager
{
public:
    void update(float timestep, hkbSceneCharacters &sceneCharacters, bool bSomething);
};

class hkbAttachmentFixupSceneModifier
{
public:
    virtual void modify(hkbSceneCharacters &sceneCharacters, float timestep);

private:
    __int64 m_unknown08;                       // 0x08
    hkbAttachmentManager *m_attachmentManager; // 0x10
};

void hkbAttachmentFixupSceneModifier::modify(hkbSceneCharacters &sceneCharacters, float timestep)
{
    if (m_attachmentManager && timestep > 0.0f && sceneCharacters.getNumCharacters() > 0)
        return m_attachmentManager->update(timestep, sceneCharacters, true);
}
}   // namespace ns_hkbAttachmentFixupSceneModifier_modify

// @f4 0x1419b8050
namespace ns_hkbRagdollSceneModifier_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
};

extern unsigned char hkbRagdollSceneModifier_vftable[];

Object* hkbRagdollSceneModifier_ctor(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m10 = 0;
    apArg1->m0 = hkbRagdollSceneModifier_vftable;
    return apArg1;
}
}   // namespace ns_hkbRagdollSceneModifier_ctor

// @f4 0x1419b8080
namespace ns_hkbRagdollSceneModifier_modify {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;
struct Object9;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8;
    uint8_t pad10[0x8];
    void* m18;
};

struct Object2
{
    void* m0;
    int m8;
    uint8_t padc[0x4];
    unsigned char m10;
};

struct Object3
{
    uint8_t pad0[0x10];
    Object7* m10;
};

struct Object4
{
    uint8_t pad0[0x10];
    void* m10;
    int m18;
    uint8_t pad1c[0x4];
    unsigned char m20;
};

struct Object5
{
    Object6* m0;
    void* m8;
    void* m10;
};

struct Object6
{
    uint8_t pad0[0x40];
    void* m40;
};

struct Object7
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
    virtual void* vf10(float);
};

struct Object8
{
    Object9* m0;
    void* m8;
    void* m10;
};

struct Object9
{
    uint8_t pad0[0x40];
    void* m40;
};

extern int hkMonitorStream_m_instance;
extern unsigned char str_TthkbRagdollSceneModifier_modify[];
extern unsigned char str_Et[];
extern void* imp_TlsGetValue[];
void* hkbRagdollDriver_driveToPose(void*, float, void*, void*);
void* hkbRagdollDriver_postPhysics(void*, void*, float, void*);

void hkbRagdollSceneModifier_modify(Object3* apArg1, Object4* apArg2, float apArg3)
{
    Object* result = ((Object* (*)(int))imp_TlsGetValue[0])(hkMonitorStream_m_instance);
    if ((void*)result->m8 < (void*)result->m18)
    {
        Object2* value2 = result->m8;
        result->m8->m0 = str_TthkbRagdollSceneModifier_modify;
        value2->m8 = (int)__rdtsc();
        result->m8 = (Object2*)&value2->m10;
    }
    if (apArg1->m10 != 0)
    {
        int value7 = 0;
        int value8 = 0;
        if (apArg2->m18 > 0)
        {
            __int64 cur = 0;
            do
            {
                Object5* sub = (Object5*)(*(void**)((uint8_t*)apArg2->m10 + cur));
                if (sub->m0->m40 != 0)
                {
                    hkbRagdollDriver_driveToPose(sub->m0->m40, apArg3, sub->m10, sub->m8);
                }
                cur = cur + 8;
                value8 = value8 + 1;
            } while (value8 < apArg2->m18);
            value7 = value8;
        }
        if (apArg2->m20 == 0)
        {
            if (apArg3 > 0.0f)
            {
                apArg1->m10->vf10(apArg3);
            }
        }
        int value13 = 0;
        if (apArg2->m18 > 0)
        {
            int cur3 = 0;
            do
            {
                Object8* sub2 = (Object8*)(*(void**)((uint8_t*)apArg2->m10 + (cur3 * 8)));
                if (sub2->m0->m40 != 0)
                {
                    hkbRagdollDriver_postPhysics(sub2->m0->m40, sub2->m10, 0.0f, sub2->m8);
                }
                cur3 = cur3 + 1;
            } while (cur3 < apArg2->m18);
            value13 = cur3;
        }
    }
    if ((void*)result->m8 < (void*)result->m18)
    {
        Object2* value15 = result->m8;
        result->m8->m0 = str_Et;
        value15->m8 = (int)__rdtsc();
        result->m8 = (Object2*)&value15->m10;
    }
}
}   // namespace ns_hkbRagdollSceneModifier_modify

// @f4 0x1419b81f0
namespace ns_hkbCharacterControllerSceneModifier_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    unsigned char m18; // +0x18
};

extern unsigned char hkbCharacterControllerSceneModifier_vftable[];

Object* hkbCharacterControllerSceneModifier_ctor(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m10 = 0;
    apArg1->m0 = hkbCharacterControllerSceneModifier_vftable;
    apArg1->m18 = 0;
    return apArg1;
}
}   // namespace ns_hkbCharacterControllerSceneModifier_ctor

// @f4 0x1419b8220
namespace ns_hkbCharacterControllerSceneModifier_modify {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;
struct Object9;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8;
    uint8_t pad10[0x8];
    void* m18;
};

struct Object2
{
    void* m0;
    int m8;
    uint8_t padc[0x4];
    unsigned char m10;
};

struct Object3
{
    uint8_t pad0[0x10];
    Object7* m10;
    unsigned char m18;
};

struct Object4
{
    uint8_t pad0[0x10];
    void* m10;
    int m18;
    uint8_t pad1c[0x4];
    unsigned char m20;
};

struct Object5
{
    Object6* m0;
    void* m8;
    void* m10;
};

struct Object6
{
    uint8_t pad0[0x50];
    void* m50;
};

struct Object7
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
    virtual void* vf10(float);
};

struct Object8
{
    Object9* m0;
    void* m8;
    void* m10;
};

struct Object9
{
    uint8_t pad0[0x50];
    void* m50;
};

extern int hkMonitorStream_m_instance;
extern unsigned char str_Et[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(int);

void hkbCharacterControllerDriver_drive(void*, float, void*, void*);
void hkbCharacterControllerDriver_postPhysics(void*, float, void*, void*);
unsigned char hkbCharacterControllerDriver_isIntegratedWithPhysics(void*);

void hkbCharacterControllerSceneModifier_modify(Object3* apArg1, Object4* apArg2, float apArg3)
{
    Object* tls;
    Object2* entry;
    int count;
    int i;
    unsigned char integrated;
    int j;
    Object5* driverData;
    Object8* postData;

    tls = (Object*)TlsGetValue(hkMonitorStream_m_instance);
    if ((void*)tls->m8 < (void*)tls->m18)
    {
        entry = tls->m8;
        (&entry->m0)[0] = "TthkbCharacterControllerSceneModifier::modify";
        (&entry->m8)[0] = (int)__rdtsc();
        tls->m8 = (Object2*)((uint8_t*)entry + 0x10);
    }

    if (apArg1->m10 != 0 && apArg3 > 0.0f)
    {
        count = apArg2->m18;
        integrated = 0;
        i = 0;
        if (count > 0)
        {
            do
            {
                driverData = (Object5*)((void**)apArg2->m10)[i];
                void* hoist0 = driverData->m0->m50;
                if (hoist0 != 0)
                {
                    hkbCharacterControllerDriver_drive(hoist0, apArg3, driverData->m10, driverData->m8);
                    integrated = integrated | hkbCharacterControllerDriver_isIntegratedWithPhysics(hoist0);
                }
                i = i + 1;
            } while (i < count);
        }

        if (integrated != 0 || apArg1->m18 == 0)
        {
            apArg1->m10->vf10(apArg3);
            apArg2->m20 = 1;
        }

        j = 0;
        if (count > 0)
        {
            do
            {
                postData = (Object8*)((void**)apArg2->m10)[j];
                if (postData->m0->m50 != 0)
                {
                    hkbCharacterControllerDriver_postPhysics(postData->m0->m50, apArg3, postData->m10, postData->m8);
                }
                j = j + 1;
            } while (j < count);
        }
    }

    if ((void*)tls->m8 < (void*)tls->m18)
    {
        entry = tls->m8;
        (&entry->m0)[0] = str_Et;
        (&entry->m8)[0] = (int)__rdtsc();
        tls->m8 = (Object2*)((uint8_t*)entry + 0x10);
    }
}
}   // namespace ns_hkbCharacterControllerSceneModifier_modify

// @f4 0x1419b83b0
namespace ns_hkbFootIkSceneModifier_modify {
extern "C" unsigned long hkMonitorStream_m_instance;

class hkMonitorStream {
public:
    static hkMonitorStream& getInstance()
    {
        return *static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
    }

    void addTimerCommand(const char* name)
    {
        if (m_end < m_capacityMinusCommandSize) {
            TimerCommand* command = reinterpret_cast<TimerCommand*>(m_end);
            command->m_name = name;
            command->m_time = static_cast<hkUint32>(__rdtsc());
            m_end = reinterpret_cast<char*>(command + 1);
        }
    }

private:
    struct TimerCommand {
        const char* m_name;
        hkUint32 m_time;
        hkUint32 m_time1;
    };

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinusCommandSize;
};

class hkbContext;
class hkbGeneratorOutput;
class hkbRagdollDriver;
class hkbRagdollInterface;
class hkbCharacterControllerDriver;
class hkbHandIkDriver;
class hkbDockingDriver;
class hkbCharacterSetup;
class hkbBehaviorGraph;
class hkbProjectData;
class hkbAnimationBindingSet;
class hkbSpatialQueryInterface;

class hkbFootIkDriver {
public:
    void doFootIk(const hkbContext& context, float timestep, float gainOverride, hkbGeneratorOutput& output);
};

class hkbWorld : public hkReferencedObject {
public:
    hkUint8 m_worldState[0x118];
    float m_footIkGainOverride;
};

class hkbCharacter : public hkReferencedObject {
public:
    hkbFootIkDriver* getFootIkDriver() const { return m_footIkDriver; }
    hkbWorld* getWorld() const { return m_world; }

private:
    hkArray<hkbCharacter*> m_nearbyCharacters;
    hkUlong m_userData;
    hkInt16 m_currentLod;
    hkInt16 m_numTracksInLod;
    hkbGeneratorOutput* m_generatorOutput;
    hkStringPtr m_name;
    hkRefPtr<hkbRagdollDriver> m_ragdollDriver;
    hkRefPtr<hkbRagdollInterface> m_ragdollInterface;
    hkRefPtr<hkbCharacterControllerDriver> m_characterControllerDriver;
    hkRefPtr<hkbFootIkDriver> m_footIkDriver;
    hkRefPtr<hkbHandIkDriver> m_handIkDriver;
    hkRefPtr<hkbDockingDriver> m_dockingDriver;
    hkRefPtr<hkReferencedObject> m_aiControlDriver;
    hkRefPtr<hkbCharacterSetup> m_setup;
    hkRefPtr<hkbBehaviorGraph> m_behaviorGraph;
    hkRefPtr<hkbProjectData> m_projectData;
    hkRefPtr<hkbAnimationBindingSet> m_animationBindingSet;
    hkbSpatialQueryInterface* m_spatialQueryInterface;
    hkbWorld* m_world;
};

struct hkbSceneCharacters {
    struct SceneCharacterInfo {
        hkbCharacter* m_character;
        hkbGeneratorOutput* m_generatorOutput;
        hkbContext* m_context;
    };

    hkPointerMap<hkbCharacter*, hkbGeneratorOutput*, hkContainerHeapAllocator> m_characterOutputs;
    hkArray<SceneCharacterInfo*> m_characterInfos;
    bool m_isPhysicsUpdated;
};

class hkbFootIkSceneModifier {
public:
    virtual void modify(hkbSceneCharacters& sceneCharacters, float timestep);
};

// src: PC_PDB_2019 0x1419b83b0
void hkbFootIkSceneModifier::modify(hkbSceneCharacters& sceneCharacters, float timestep)
{
    hkMonitorStream& stream = hkMonitorStream::getInstance();
    stream.addTimerCommand("TthkbFootIkSceneModifier::modify");

    for (int i = 0; i < sceneCharacters.m_characterInfos.getSize(); ++i) {
        const hkbSceneCharacters::SceneCharacterInfo& info = *sceneCharacters.m_characterInfos[i];
        hkbFootIkDriver* driver = info.m_character->getFootIkDriver();
        if (driver) {
            const hkbWorld* world = info.m_character->getWorld();
            const float gainOverride = world ? world->m_footIkGainOverride : -1.0f;
            driver->doFootIk(*info.m_context, timestep, gainOverride, *info.m_generatorOutput);
        }
    }

    stream.addTimerCommand("Et");
}
}   // namespace ns_hkbFootIkSceneModifier_modify

// @f4 0x1419b84c0
namespace ns_hkbHandIkSceneModifier_modify {
extern "C" unsigned long hkMonitorStream_m_instance;

class hkMonitorStream {
public:
    struct TimerCommand {
        const char* m_name;
        hkUint32 m_time;
        hkUint32 m_time1;

        void setTime() { m_time = static_cast<hkUint32>(__rdtsc()); }
    };

    static hkMonitorStream& getInstance() { return *static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance)); }

    void addTimerCommand(const char* name)
    {
        if (m_end < m_capacityMinusCommandSize) {
            TimerCommand* command = reinterpret_cast<TimerCommand*>(m_end);
            command->m_name = name;
            command->setTime();
            m_end = reinterpret_cast<char*>(command + 1);
        }
    }

private:
    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinusCommandSize;
};

class hkbCharacter;
class hkbContext;
class hkbGeneratorOutput;
class hkbRagdollDriver;
class hkbRagdollInterface;
class hkbCharacterControllerDriver;
class hkbFootIkDriver;

typedef hkPointerMap<hkbCharacter*, hkbGeneratorOutput*, hkContainerHeapAllocator> CharacterOutputMap;

class hkbHandIkDriver {
public:
    void doHandIk(const hkbContext& context, hkbGeneratorOutput& output, const CharacterOutputMap& characterOutputs,
                  float deltaTime, bool fixup);
};

class hkbCharacter : public hkReferencedObject {
public:
    hkbHandIkDriver* getHandIkDriver() const { return m_handIkDriver; }

private:
    hkArray<hkbCharacter*> m_nearbyCharacters;
    hkUlong m_userData;
    hkInt16 m_currentLod;
    hkInt16 m_numTracksInLod;
    hkbGeneratorOutput* m_generatorOutput;
    hkStringPtr m_name;
    hkRefPtr<hkbRagdollDriver> m_ragdollDriver;
    hkRefPtr<hkbRagdollInterface> m_ragdollInterface;
    hkRefPtr<hkbCharacterControllerDriver> m_characterControllerDriver;
    hkRefPtr<hkbFootIkDriver> m_footIkDriver;
    hkRefPtr<hkbHandIkDriver> m_handIkDriver;
};

struct hkbSceneCharacters {
    struct SceneCharacterInfo {
        hkbCharacter* m_character;
        hkbGeneratorOutput* m_generatorOutput;
        hkbContext* m_context;
    };

    CharacterOutputMap m_characterToOutput;
    hkArray<SceneCharacterInfo*> m_characters;
};

class hkbHandIkSceneModifier {
public:
    virtual void modify(hkbSceneCharacters& sceneCharacters, float deltaTime);
};

// src: PC_PDB_2019 0x1419b84c0
void hkbHandIkSceneModifier::modify(hkbSceneCharacters& sceneCharacters, float deltaTime)
{
    hkMonitorStream& stream = hkMonitorStream::getInstance();
    stream.addTimerCommand("TthkbHandIkSceneModifier::modify");

    for (int i = 0; i < sceneCharacters.m_characters.getSize(); ++i) {
        const hkbSceneCharacters::SceneCharacterInfo& info = *sceneCharacters.m_characters[i];
        hkbHandIkDriver* driver = info.m_character->getHandIkDriver();
        if (driver)
            driver->doHandIk(*info.m_context, *info.m_generatorOutput, sceneCharacters.m_characterToOutput, deltaTime,
                             false);
    }

    stream.addTimerCommand("Et");
}
}   // namespace ns_hkbHandIkSceneModifier_modify

// @f4 0x1419b85b0
namespace ns_hkbHandIkFixupSceneModifier_modify {
struct MonitorEvent {
    const char* name;
    uint32_t timestamp;
};

struct MonitorStream {
    MonitorEvent* begin;
    MonitorEvent* head;
    MonitorEvent* limit;
    MonitorEvent* end;

    void Record(const char* name) {
        MonitorEvent* entry = head;
        if (entry < end) {
            entry->name = name;
            entry->timestamp = static_cast<uint32_t>(__rdtsc());
            head = entry + 1;
        }
    }
};

extern uint32_t hkMonitorStream_m_instance;
extern const char str_Et[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);

class hkbContext;
class hkbGeneratorOutput;
class hkbCharacter;
template <class K, class V, class A> class hkPointerMap;
struct hkContainerHeapAllocator;
typedef hkPointerMap<hkbCharacter*, hkbGeneratorOutput*, hkContainerHeapAllocator> hkbCharacterOutputMap;

class hkbHandIkDriver
{
public:
    void doHandIk(const hkbContext& context, hkbGeneratorOutput& output, const hkbCharacterOutputMap& map, float timestep, bool b);
};

class hkbCharacter
{
public:
    char pad00[0x60];
    hkbHandIkDriver* m_handIkDriver;
};

struct SceneCharacterInfo
{
    hkbCharacter* m_character;
    hkbGeneratorOutput* m_output;
    hkbContext* m_context;
};

struct hkbSceneCharacters
{
    char m_characterOutputs[16];
    SceneCharacterInfo** m_data;
    int m_size;
    int m_capacity;
    bool m_isPhysicsUpdated;
};

class hkbSceneModifier
{
public:
    virtual ~hkbSceneModifier();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void modify(hkbSceneCharacters& sceneCharacters, float timestep);
};

class hkbHandIkFixupSceneModifier : public hkbSceneModifier
{
public:
    virtual void modify(hkbSceneCharacters& sceneCharacters, float timestep);
};

// src: PC_PDB_2019 0x1419b85b0
void hkbHandIkFixupSceneModifier::modify(hkbSceneCharacters& sceneCharacters, float timestep)
{
    MonitorStream* stream = static_cast<MonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
    {
        MonitorEvent* entry = stream->head;
        if (entry < stream->end) {
            entry->name = "TthkbHandIkFixupSceneModifier::modify";
            uint32_t t = static_cast<uint32_t>(__rdtsc());
            entry->timestamp = t;
            stream->head = entry + 1;
        }
    }
    for (int i = 0; i < sceneCharacters.m_size; ++i)
    {
        SceneCharacterInfo* info = sceneCharacters.m_data[i];
        hkbHandIkDriver* driver = info->m_character->m_handIkDriver;
        if (driver)
            driver->doHandIk(*info->m_context, *info->m_output, *(const hkbCharacterOutputMap*)&sceneCharacters, timestep, true);
    }
    stream->Record(str_Et);
}
}   // namespace ns_hkbHandIkFixupSceneModifier_modify

// @f4 0x1419b86a0
namespace ns_hkbDockingSceneModifier_modify {
// src: PC_PDB_2019 0x1419b86a0 (Havok/Behavior/Behavior/Utils/hkbSceneModifierUtils.cpp)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

// src: Havok (HK_THREAD_LOCAL on Windows: a TLS slot read with TlsGetValue)
template <class T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(__int64)TlsGetValue(m_slotID); }

    unsigned long m_slotID;
};

class hkMonitorStream;
// hkMonitorStream__m_instance
extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream_m_instance;

// src: Havok (hkMonitorStream)
class hkMonitorStream
{
public:
    struct Command
    {
        const char* m_commandAndMonitor;
    };

    struct TimerCommand : public Command
    {
        void setTime() { m_time0 = (unsigned int)__rdtsc(); }

        unsigned int m_time0;
    };

    static hkMonitorStream& getInstance() { return *hkMonitorStream_m_instance.getData(); }

    char* getEnd() { return m_end; }
    void setEnd(char* ptr) { m_end = ptr; }
    bool memoryAvailable() const { return m_end < m_capacityMinus16; }

    // HK_TIMER_BEGIN / HK_TIMER_END
    void timerCommand(const char* commandAndName)
    {
        if (memoryAvailable())
        {
            TimerCommand* h = reinterpret_cast<TimerCommand*>(getEnd());
            h->m_commandAndMonitor = commandAndName;
            h->setTime();
            setEnd(reinterpret_cast<char*>(h + 1));
        }
    }

    char* m_start;              // 00
    char* m_end;                // 08
    char* m_capacity;           // 10
    char* m_capacityMinus16;    // 18
};

// src: Havok (hkArray<T>)
template <class T>
class hkArray
{
public:
    int getSize() const { return m_size; }
    T& operator[](int i) { return m_data[i]; }

    T* m_data;                  // 00
    int m_size;                 // 08
    int m_capacityAndFlags;     // 0C
};

class hkbContext;
class hkbGeneratorOutput;

// src: PC_PDB_2019 (hkbDockingDriver)
class hkbDockingDriver
{
public:
    void dock(const hkbContext& context, hkbGeneratorOutput& output);
};

// src: PC_PDB_2019 (hkbCharacter, reduced to its docking driver at +0x68)
class hkbCharacter
{
public:
    hkbDockingDriver* getDockingDriver() const
    {
        return *reinterpret_cast<hkbDockingDriver* const*>(reinterpret_cast<const char*>(this) + 0x68);
    }
};

// src: PC_PDB_2019 (hkbSceneCharacters)
struct hkbSceneCharacters
{
    struct SceneCharacterInfo
    {
        hkbCharacter* m_character;           // 00
        hkbGeneratorOutput* m_output;        // 08
        hkbContext* m_context;               // 10
    };

    struct PointerMap
    {
        void* m_elem;
        int m_numElems;
        int m_hashMod;
    };

    PointerMap m_characterOutputs;                   // 00
    hkArray<SceneCharacterInfo*> m_characterInfos;   // 10
    bool m_isPhysicsUpdated;                         // 20
};

// src: PC_PDB_2019 (hkbSceneModifier)
class hkbSceneModifier
{
public:
    virtual ~hkbSceneModifier();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void modify(hkbSceneCharacters& sceneCharacters, float timestep) = 0;
};

class hkbDockingSceneModifier : public hkbSceneModifier
{
public:
    virtual void modify(hkbSceneCharacters& sceneCharacters, float timestep);
};

void hkbDockingSceneModifier::modify(hkbSceneCharacters& sceneCharacters, float timestep)
{
    hkMonitorStream& mStream = hkMonitorStream::getInstance();
    mStream.timerCommand("TthkbDockingSceneModifier::modify");

    for (int i = 0; i < sceneCharacters.m_characterInfos.getSize(); i++)
    {
        hkbSceneCharacters::SceneCharacterInfo* info = sceneCharacters.m_characterInfos[i];
        hkbDockingDriver* dockingDriver = info->m_character->getDockingDriver();
        if (dockingDriver)
            dockingDriver->dock(*info->m_context, *info->m_output);
    }

    mStream.timerCommand("Et");
}
}   // namespace ns_hkbDockingSceneModifier_modify

// @f4 0x1419b8770
namespace ns_hkbSceneModifierUtils_applySceneModifiers {
struct hkbSceneCharacters;
class hkbSceneModifier {
public:
    virtual ~hkbSceneModifier();
    virtual void v08(); virtual void v10(); virtual void v18();
    virtual void modify(hkbSceneCharacters& sceneCharacters, float timestep);
};
class hkbSceneModifierUtils {
public:
    static void applySceneModifiers(hkbSceneCharacters& sceneCharacters, hkbSceneModifier** sceneModifiers, int numSceneModifiers, float timestep);
};

// src: PC_PDB_2019 0x1419b8770
void hkbSceneModifierUtils::applySceneModifiers(hkbSceneCharacters& sceneCharacters, hkbSceneModifier** sceneModifiers, int numSceneModifiers, float timestep) {
    for (int i = 0; i < numSceneModifiers; i++) {
        if (sceneModifiers[i])
            sceneModifiers[i]->modify(sceneCharacters, timestep);
    }
}
}   // namespace ns_hkbSceneModifierUtils_applySceneModifiers

// @f4 0x1419b8810
namespace ns_hkbAttachmentFixupSceneModifier_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkbAttachmentFixupSceneModifier_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkbAttachmentFixupSceneModifier_operator_delete

// @f4 0x1419b8860
namespace ns_hkbAttachmentSceneModifier_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkbAttachmentSceneModifier_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkbAttachmentSceneModifier_operator_delete

// @f4 0x1419b88b0
namespace ns_hkbCharacterControllerSceneModifier_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkbCharacterControllerSceneModifier_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkbCharacterControllerSceneModifier_operator_delete

// @f4 0x1419b8900
namespace ns_hkbRagdollSceneModifier_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkbRagdollSceneModifier_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkbRagdollSceneModifier_operator_delete

// @f4 0x1419b8950
namespace ns_hkbAttachmentFixupSceneModifier_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target(hkObj* self, uint32_t flags) {
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x18 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbAttachmentFixupSceneModifier_scalar_deleting_dtor

// @f4 0x1419b89b0
namespace ns_hkbAttachmentSceneModifier_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target(hkObj* self, uint32_t flags) {
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x18 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbAttachmentSceneModifier_scalar_deleting_dtor

// @f4 0x1419b8a10
namespace ns_hkbCharacterControllerSceneModifier_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target(hkObj* self, uint32_t flags) {
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x20 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbCharacterControllerSceneModifier_scalar_deleting_dtor

// @f4 0x1419b8a70
namespace ns_hkbRagdollSceneModifier_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkBaseObject_vftable;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target(hkObj* self, uint32_t flags) {
    self->vtbl = &hkBaseObject_vftable;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x18 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbRagdollSceneModifier_scalar_deleting_dtor
