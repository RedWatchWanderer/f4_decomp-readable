// Functions of shared/tesforms/gameplay/BGSMusicType in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include "MemoryManager.h"

// @f4 0x1404bc3b0  shared/formcomponents/TESForm.h:210

class TESForm;
class BSIMusicType;
class BSFixedString;
extern void TESForm_ctor(TESForm*);
extern void BSIMusicType_ctor(BSIMusicType*);
extern void BSFixedString_ctor(BSFixedString*);

class TESFileArray;
class __declspec(novtable) TESForm {
public:
    TESForm() { TESForm_ctor(this); }
    virtual ~TESForm();
    TESFileArray* SourceFiles;
    unsigned iFormFlags;
    unsigned iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

struct TrackArray : BSTArrayHeapAllocator, BSTArrayBase {};

class __declspec(novtable) BSIMusicType {
public:
    BSIMusicType() { BSIMusicType_ctor(this); }
    virtual void DoUpdate() = 0;
    unsigned uiFlags;
    signed char ucPriority;
    unsigned short usDucksOtherMusicBy;
    float fFadeTime;
    unsigned uiCurrentTrackIndex;
    TrackArray TrackHistoryA;
    TrackArray TracksA;
    int eTypeStatus;
};

class BSFixedString {
public:
    BSFixedString() { BSFixedString_ctor(this); }
    const char* pData;
};

class BGSMusicType : public TESForm, public BSIMusicType {
public:
    BGSMusicType() { cFormType = 113; }
    virtual ~BGSMusicType();
    virtual void DoUpdate();
    static void* operator new(size_t size) throw() {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }
    BSFixedString formEditorID;
};
template<class Form, int ID> class ConcreteFormFactory {
public:
    virtual TESForm* Create();
    const char* pName;
};

template<>
// src: PC_PDB_2019 0x1404bc3b0
TESForm* ConcreteFormFactory<BGSMusicType, 113>::Create()
{
    return new BGSMusicType;
}
