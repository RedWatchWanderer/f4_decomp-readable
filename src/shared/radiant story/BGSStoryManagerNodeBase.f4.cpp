// Functions of shared/radiant story/BGSStoryManagerNodeBase in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1407f1e10  shared/radiant story/BGSStoryManagerNodeBase.cpp:60
class TESFile {
public:
    bool NextChunk();
    char header[0x2b8];
    unsigned m_actualChunkSize;
};

struct BGSStoryManagerNodeBase {
    void** vtable;
    char baseData[0x20];
    uint64_t pParent;
    uint64_t pPrevSibling;
    unsigned iMaxQuests;
    unsigned iFlags;
    void* Conditions;

    void LoadBounds(TESFile* file)
    {
        typedef void (*Fn)(BGSStoryManagerNodeBase*, TESFile*);
        reinterpret_cast<Fn>(vtable[43])(this, file);
    }

    void SetEditorID(const char* id)
    {
        typedef void (*Fn)(BGSStoryManagerNodeBase*, const char*);
        reinterpret_cast<Fn>(vtable[59])(this, id);
    }

    void LoadPattern(TESFile* file)
    {
        typedef void (*Fn)(BGSStoryManagerNodeBase*, TESFile*);
        reinterpret_cast<Fn>(vtable[45])(this, file);
    }

    void* FindTemplate()
    {
        typedef void* (*Fn)(BGSStoryManagerNodeBase*);
        return reinterpret_cast<Fn>(vtable[68])(this);
    }
};

extern __declspec(thread) unsigned etMemContextS;
extern "C" void TESForm_LoadForm(BGSStoryManagerNodeBase*, TESFile*);
extern "C" int TESFile_GetTESChunk(TESFile*);
extern "C" void TESFile_GetChunkData_uint(TESFile*, void*, unsigned);
extern "C" void TESForm_LoadVMData(BGSStoryManagerNodeBase*, TESFile*);
extern "C" void TESForm_LoadSoundTagComponent(BGSStoryManagerNodeBase*, TESFile*);
extern "C" void TESCondition_LoadCompact(void*, TESFile*);
extern "C" void BGSMod_Template_Items_Load(void*, TESFile*);
extern "C" void MemoryManager_AutoScrapBuffer_ctor_uint64(char**, unsigned, unsigned);
extern "C" void MemoryManager_AutoScrapBuffer_dtor(char**);

struct EditorIDBuffer {
    char* pPtr;

    explicit EditorIDBuffer(unsigned count) throw()
    {
        MemoryManager_AutoScrapBuffer_ctor_uint64(&pPtr, count, 8);
    }

    ~EditorIDBuffer() throw()
    {
        MemoryManager_AutoScrapBuffer_dtor(&pPtr);
    }
};

struct ScopedMemoryCategory {
    unsigned previous;

    explicit ScopedMemoryCategory(unsigned value) throw() : previous(etMemContextS)
    {
        etMemContextS = value;
    }

    ~ScopedMemoryCategory() throw()
    {
        etMemContextS = previous;
    }
};

// src: The subrecord tags and TESFile operations identify the form chunk loader.
bool LoadFormChunks(BGSStoryManagerNodeBase* form, TESFile* apFile)
{
    TESForm_LoadForm(form, apFile);
    int chunkid = TESFile_GetTESChunk(apFile);
    if (chunkid != 0) {
        do {
            switch (chunkid) {
            case 'DNBO':
                form->LoadBounds(apFile);
                break;
            case 'DIDE': {
                ScopedMemoryCategory scope(0x62);
                EditorIDBuffer buffer(apFile->m_actualChunkSize);
                const char* const value = buffer.pPtr;
                TESFile_GetChunkData_uint(apFile, buffer.pPtr, apFile->m_actualChunkSize);
                form->SetEditorID(value);
                break;
            }
            case 'DAMV':
                TESForm_LoadVMData(form, apFile);
                break;
            case 'CTIC':
                TESCondition_LoadCompact(&form->Conditions, apFile);
                break;
            case 'MAND':
                TESFile_GetChunkData_uint(apFile, &form->iFlags, sizeof(form->iFlags));
                break;
            case 'MANP': {
                unsigned id = 0;
                TESFile_GetChunkData_uint(apFile, &id, sizeof(id));
                form->pParent = id;
                break;
            }
            case 'MANS': {
                unsigned id = 0;
                TESFile_GetChunkData_uint(apFile, &id, sizeof(id));
                form->pPrevSibling = id;
                break;
            }
            case 'MANX':
                TESFile_GetChunkData_uint(apFile, &form->iMaxQuests, sizeof(form->iMaxQuests));
                break;
            case 'LMBO':
            case 'ETBO':
            case 'TLBO': {
                void* ptemplate = form->FindTemplate();
                if (ptemplate != nullptr)
                    BGSMod_Template_Items_Load(ptemplate, apFile);
                break;
            }
            case 'PCTS':
                TESForm_LoadSoundTagComponent(form, apFile);
                break;
            case 'NRTP':
                form->LoadPattern(apFile);
                break;
            case 'MANH':
            case 'MANE':
            case 'MANM':
            case 'MANQ':
                return true;
            }
        } while (apFile->NextChunk() && (chunkid = TESFile_GetTESChunk(apFile)) != 0);
        return true;
    }
    return true;
}
