// Functions of game/ai/NonMorphFaceManagement in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSoundHandle.h"
#include <new>
#include "enums/BSFaceGenAnimationUtils_UpdateFromLipResult.h"

// @f4 0x1409c4630  game/ai/NonMorphFaceManagement.cpp:248
namespace ns_NonMorphFaceManagement_Update {
namespace BSStringPool { class Entry; }

class BSFixedString
{
public:
    BSFixedString() {}
    BSFixedString(const BSFixedString&);
    ~BSFixedString() throw();
    BSStringPool::Entry* pData;
};


class LipSynchAnim
{
public:
    unsigned frameCount;
    int uiUnknown04;
    unsigned channelCount;
};

namespace LipSynchAnimDB { struct DBTraits; }
namespace BSResource
{
    class Stream;
    struct FileID { unsigned file, extension; };
    struct ID : FileID { unsigned uiDir; };
    struct EntryBase
    {
        ID id;
        volatile unsigned control;
        Stream* stream;
    };
    template<class T, class Args> class Entry : public EntryBase
    {
    public:
        Entry* next;
        T resource;
    };
    template<class Traits> class EntryDB;
    template<class Traits, class DB> struct EntryDBTraits { struct CArgs; };
    template<class T, class DB> class RHandleType
    {
    public:
        T* entry;
    };
}
typedef BSResource::EntryDB<LipSynchAnimDB::DBTraits> LipDB;
typedef BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, LipDB>::CArgs LipArgs;
typedef BSResource::RHandleType<BSResource::Entry<LipSynchAnim*, LipArgs>, LipDB> LipHandle;

namespace FaceEmotionalIdles
{
    struct InstanceData
    {
        InstanceData();
        ~InstanceData() throw();
        unsigned uiInstanceHandle;
    };
}

namespace BSFaceGenAnimationUtils
{
    struct UpdateChannelsFromLipFile
    {
        UpdateChannelsFromLipFile(const LipHandle&, BSSoundHandle, float*, unsigned, float);
        const LipHandle& hLip;
        BSSoundHandle hSound;
        float* pSpeechChannelData;
        float* pEmotionalData;
        unsigned uiNumChannels;
        float fCurrentTime;
        float fBlendInTime;
        float fBlendOutTime;
        unsigned eSex;
    };
    enum UpdateFromLipResult { kUpdated = 0 };
    UpdateFromLipResult UpdateChannelsFromLip(UpdateChannelsFromLipFile&, float,
        const FaceEmotionalIdles::InstanceData&);
}

namespace AnimationSystemUtils
{
    template<class T> struct SetGraphVariableFunctor
    {
        SetGraphVariableFunctor() {}
        SetGraphVariableFunctor(const BSFixedString& variableName, const T& variableValue)
            : VariableName(variableName), Variable(variableValue), bSuccessful(true) {}
        BSFixedString VariableName;
        T Variable;
        bool bSuccessful;
    };
}

class BSAnimationGraphManager
{
public:
    template<class F> void ForEachAnimationGraph(F&);
};

namespace
{
    struct EachGraphMgrFunctor
    {
        AnimationSystemUtils::SetGraphVariableFunctor<float>& setFunctor;
    };

    struct SetStorage
    {
        void* p;
        unsigned char bytes[sizeof(AnimationSystemUtils::SetGraphVariableFunctor<float>) - sizeof(void*)];
        ~SetStorage() throw() {}
    };

    struct NMFM_InternalInstanceData
    {
        NMFM_InternalInstanceData* next;
        BSAnimationGraphManager* manager;
        float* channels;
        BSFixedString* names;
        LipHandle lip;
        BSSoundHandle sound;
        unsigned channelCount;
        float time;
    };
}

extern NMFM_InternalInstanceData* pUpdateList;
void BSAnimationGraphManager_ForEachSubGraphManager_EachGraphMgrFunctor(BSAnimationGraphManager*, EachGraphMgrFunctor&);

namespace NonMorphFaceManagement
{

    // src: PC_PDB_2019 0x1409c4630
    void Update(float afDeltaTime)
    {
        using namespace BSFaceGenAnimationUtils;
        NMFM_InternalInstanceData* data = pUpdateList;
        for (; data; data = data->next)
        {
            if (!data->lip.entry)
                continue;
            unsigned state = data->lip.entry->control & 0x70000000;
            if (state != 0x30000000 && state != 0x40000000)
                continue;
            if (data->lip.entry->resource->channelCount != data->channelCount)
                continue;

            UpdateChannelsFromLipFile update(data->lip, data->sound, data->channels,
                data->channelCount, data->time);
            FaceEmotionalIdles::InstanceData unusedEmotional;
            bool bchanged = UpdateChannelsFromLip(update, afDeltaTime, unusedEmotional) == ::BSFaceGenAnimationUtils::ChannelsChanged;
            if (!bchanged)
            {
                for (unsigned i = 0; i < data->channelCount; ++i)
                {
                    if (data->channels[i] != 0.0f)
                    {
                        i = data->channelCount;
                        memset(data->channels, 0, data->channelCount * sizeof(float));
                        bchanged = true;
                    }
                }
            }
            if (bchanged)
            {
                const unsigned uicount = data->channelCount;
                if (uicount)
                {
                    SetStorage storage;
                    AnimationSystemUtils::SetGraphVariableFunctor<float>& setFunctor = *reinterpret_cast<AnimationSystemUtils::SetGraphVariableFunctor<float>*>(&storage);
                    EachGraphMgrFunctor f = { setFunctor };
                    for (unsigned i = 0; i < uicount; ++i)
                    {
                        new (&setFunctor) AnimationSystemUtils::SetGraphVariableFunctor<float>(data->names[i], data->channels[i]);
                        data->manager->ForEachAnimationGraph(setFunctor);
                        BSAnimationGraphManager_ForEachSubGraphManager_EachGraphMgrFunctor(data->manager, f);
                        setFunctor.VariableName.~BSFixedString();
                    }
                }
            }
        }
    }
}
}   // namespace ns_NonMorphFaceManagement_Update
