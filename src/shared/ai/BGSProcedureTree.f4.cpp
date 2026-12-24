// Functions of shared/ai/BGSProcedureTree in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x140706730
namespace ns_BGSProcedureTreeOneChildExecState_LoadGame {
class BGSLoadGameBuffer;
class IProcedureTreeExecState;

void BSFixedString_ctor_void(void* apString) throw();

void BSFixedString_dtor(void* apString) throw();

void BGSLoadGameBuffer_LoadStringA_BSFixedString(void* apBuffer, void* apString) throw();

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(unsigned int& arHash, unsigned __int64 auiData, unsigned int auiSeed) throw();

class BSFixedString
{
public:
    BSFixedString() { BSFixedString_ctor_void(this); }
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* m_pData;
};

class IProcedureTreeExecState
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer, void* apCustomData) throw();
};

struct IBSTCreator
{
    virtual void Unk00();
    virtual IProcedureTreeExecState* Create() const throw();
};

struct FactoryEntry
{
    BSFixedString key;
    IBSTCreator* value;
    FactoryEntry* next;
};

class BSTFactoryManager
{
public:
    const FactoryEntry* FindEntry(const BSFixedString& arKey) const
    {
        unsigned int uiHash;
        BSCRC32_GenerateCRC_u_int_u_int64_u_int(uiHash, (unsigned __int64)arKey.m_pData, 0);
        const FactoryEntry* pEntry = 0;
        if (m_pTable)
        {
            pEntry = &m_pTable[uiHash & (m_uiCapacity - 1)];
            if (pEntry)
            {
                if (pEntry->next)
                {
                    do
                    {
                        if (pEntry->key.m_pData == arKey.m_pData)
                            return pEntry;
                        pEntry = pEntry->next;
                    }
                    while (pEntry && pEntry != m_pSentinel);
                    pEntry = 0;
                }
                else
                {
                    pEntry = 0;
                }
            }
        }
        return pEntry;
    }

    void* m_pUnk00;
    unsigned int m_uiUnk08;
    unsigned int m_uiCapacity;
    void* m_pUnk10;
    FactoryEntry* m_pSentinel;
    char m_Entries[0x1800];
    FactoryEntry* m_pTable;
};

BSTFactoryManager& BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM() throw();

struct ChildInfo
{
    unsigned int iIndex;
    uint8_t pad4[0x4];
    IProcedureTreeExecState* pExecState;

    void BGSProcedureTreeOneChildExecState_LoadGame(BGSLoadGameBuffer* apLoadGameBuffer, void* apCustomData);
};

void ChildInfo::BGSProcedureTreeOneChildExecState_LoadGame(BGSLoadGameBuffer* apLoadGameBuffer, void* apCustomData)
{
    BSFixedString string;
    BGSLoadGameBuffer_LoadStringA_BSFixedString(apLoadGameBuffer, &string);
    IProcedureTreeExecState* pState = 0;
    const FactoryEntry* pEntry = BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM().FindEntry(string);
    if (pEntry)
    {
        IBSTCreator* pCreator = pEntry->value;
        if (pCreator)
            pState = pCreator->Create();
    }
    pExecState = pState;
    if (pState)
        pState->LoadGame(apLoadGameBuffer, apCustomData);
}
}   // namespace ns_BGSProcedureTreeOneChildExecState_LoadGame

// @f4 0x140707660
namespace ns_BGSProcedureTreeSimultaneousExecState_ChildInfo_LoadGame {
// addr: 0x140707660
// src: public symbol name, PC_PDB_2019 0x140707660
// BGSProcedureTreeSimultaneousExecState::ChildInfo::LoadGame

class BGSLoadGameBuffer_140707660;
class IProcedureTreeExecState_140707660;

// BSFixedString::BSFixedString
void BSFixedString_ctor_void(void* apString) throw();
// BSFixedString::~BSFixedString
void BSFixedString_dtor(void* apString) throw();
// BGSLoadGameBuffer::LoadDataEndian
void BGSLoadGameBuffer_LoadDataEndian(BGSLoadGameBuffer_140707660* apBuffer, void* apData, unsigned int auiSize, unsigned int auiElementSize) throw();
// Reads a string from the save buffer.
void BGSLoadGameBuffer_LoadStringA_BSFixedString(BGSLoadGameBuffer_140707660* apBuffer, void* apString) throw();
// BSCRC32::GenerateCRC
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(unsigned int& arHash, unsigned __int64 auiData, unsigned int auiSeed) throw();

class BSFixedString_140707660
{
public:
    BSFixedString_140707660() { BSFixedString_ctor_void(this); }
    ~BSFixedString_140707660() { BSFixedString_dtor(this); }

    const char* m_pData;
};

class IProcedureTreeExecState_140707660
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void LoadGame(BGSLoadGameBuffer_140707660* apLoadGameBuffer, void* apCustomData) throw();
};

struct IBSTCreator_140707660
{
    virtual void Unk00();
    virtual IProcedureTreeExecState_140707660* Create() const throw();
};

struct FactoryEntry
{
    BSFixedString_140707660 key;
    IBSTCreator_140707660* value;
    FactoryEntry* next;
};

class BSTFactoryManager_140707660
{
public:
    const FactoryEntry* FindEntry(const BSFixedString_140707660& arKey) const
    {
        unsigned int uiHash;
        BSCRC32_GenerateCRC_u_int_u_int64_u_int(uiHash, (unsigned __int64)arKey.m_pData, 0);
        const FactoryEntry* pEntry = 0;
        if (m_pTable)
        {
            pEntry = &m_pTable[uiHash & (m_uiCapacity - 1)];
            if (pEntry)
            {
                if (pEntry->next)
                {
                    do
                    {
                        if (pEntry->key.m_pData == arKey.m_pData)
                            return pEntry;
                        pEntry = pEntry->next;
                    }
                    while (pEntry && pEntry != m_pSentinel);
                    pEntry = 0;
                }
                else
                {
                    pEntry = 0;
                }
            }
        }
        return pEntry;
    }

    void* m_pUnk00;                         // +0x00
    unsigned int m_uiUnk08;                 // +0x08
    unsigned int m_uiCapacity;              // +0x0c
    void* m_pUnk10;                         // +0x10
    FactoryEntry* m_pSentinel;    // +0x18
    char m_Entries[0x1800];                 // +0x20
    FactoryEntry* m_pTable;       // +0x1820
};

// BSTSingletonImplicit<BSTFactoryManager<BSFixedString,IBSTCreator<IProcedureTreeExecState>,256,BSTSingletonImplicit>>::QInstance
BSTFactoryManager_140707660& BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM() throw();

struct ChildInfo_140707660
{
    unsigned int iIndex;                            // +0x00
    IProcedureTreeExecState_140707660* pExecState;  // +0x08

    void BGSProcedureTreeSimultaneousExecState_ChildInfo_LoadGame(BGSLoadGameBuffer_140707660* apLoadGameBuffer, void* apCustomData);
};

// Restores the child index, then recreates the child state from its saved factory name and loads it.
void ChildInfo_140707660::BGSProcedureTreeSimultaneousExecState_ChildInfo_LoadGame(BGSLoadGameBuffer_140707660* apLoadGameBuffer, void* apCustomData)
{
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &iIndex, 4, 4);
    BSFixedString_140707660 string;
    BGSLoadGameBuffer_LoadStringA_BSFixedString(apLoadGameBuffer, &string);
    IProcedureTreeExecState_140707660* pState = 0;
    const FactoryEntry* pEntry = BSTSingletonImplicit_QInstance_BGSPackageProcedureSDM().FindEntry(string);
    if (pEntry)
    {
        IBSTCreator_140707660* pCreator = pEntry->value;
        if (pCreator)
            pState = pCreator->Create();
    }
    pExecState = pState;
    if (pState)
        pState->LoadGame(apLoadGameBuffer, apCustomData);
}
}   // namespace ns_BGSProcedureTreeSimultaneousExecState_ChildInfo_LoadGame
