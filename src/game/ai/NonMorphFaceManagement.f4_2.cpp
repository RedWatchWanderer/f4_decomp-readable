// Functions of game/ai/NonMorphFaceManagement in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include <new>
#include <string.h>
#include "BSFixedString.h"

// @f4 0x1409c4b90
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
namespace ns_InitializeInternalHandleData {
class LipSynchAnim;

#define BSFIXEDSTRING_SPECIAL_MEMBERS

class BSSoundHandle
{
public:
    BSSoundHandle() : iSoundID(0xffffffff), bAssumeSuccess(false), eState(0) {}

    unsigned int iSoundID;
    bool bAssumeSuccess;
    unsigned char eState;
};

class BSAnimationGraphManager;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

template <class T, template <class> class Policy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer();
    T* pPtr;
};
namespace LipSynchAnimDB
{
    struct DBTraits;
}

namespace BSResource
{
    template <class T>
    class EntryDB;

    template <class T, class TDB>
    struct EntryDBTraits
    {
        struct CArgs;
    };

    template <class T, class TArgs>
    class Entry;

    template <class TEntry, class TEntryDB>
    class RHandleType
    {
    public:
        RHandleType() : pEntry(0) {}
        RHandleType(TEntry* apEntry) : pEntry(apEntry) {}
        ~RHandleType();

        TEntry* pEntry;
    };
}

typedef BSResource::Entry<LipSynchAnim*, BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits> >::CArgs> LipEntry;
typedef BSResource::RHandleType<LipEntry, BSResource::EntryDB<LipSynchAnimDB::DBTraits> > LipHandle;

namespace
{
    struct NMFM_InternalInstanceData
    {
        NMFM_InternalInstanceData(unsigned int auiNumChannels)
            : pNext(0), spGraphManager(), pChannelData(0), pChannelNames(0), hAnim(), hSound(), uiNumChannels(auiNumChannels)
        {
            pChannelData = reinterpret_cast<float*>(this + 1);
            memset(pChannelData, 0, uiNumChannels * sizeof(float));
            pChannelNames = reinterpret_cast<BSFixedString*>(pChannelData + uiNumChannels);
            for (unsigned int i = 0; i < uiNumChannels; ++i)
                new (&pChannelNames[i]) BSFixedString();
        }
        ~NMFM_InternalInstanceData();

        NMFM_InternalInstanceData* pNext;
        BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> spGraphManager;
        float* pChannelData;
        BSFixedString* pChannelNames;
        LipHandle hAnim;
        BSSoundHandle hSound;
        unsigned int uiNumChannels;
        float fLipTime;
    };
}

extern NMFM_InternalInstanceData* pFreeList_2;
extern unsigned char InternalStore[32][128];

namespace
{

    void InitializeInternalHandleData()
    {
        for (unsigned int i = 0; i < 32; ++i)
        {
            NMFM_InternalInstanceData* pData = new (InternalStore[i]) NMFM_InternalInstanceData(6);
            memset(pData->pChannelData, 0, pData->uiNumChannels * sizeof(float));
            if (i < 31)
                pData->pNext = reinterpret_cast<NMFM_InternalInstanceData*>(InternalStore[i + 1]);
        }
        pFreeList_2 = reinterpret_cast<NMFM_InternalInstanceData*>(InternalStore);
    }
}
}   // namespace ns_InitializeInternalHandleData
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
