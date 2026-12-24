// Functions of Havok/behavior/utilities/generator/customtest/hkbCustomTestGenerator in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x141f4b3f0
namespace ns_hkbCustomTestGeneratorAnnotatedTypes_ctor_hkFinishLoadedObjectFlag {
// src: PC_PDB_2019 0x141f4b3f0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class hkFinishLoadedObjectFlag { public: int unk00; };

struct hkbCustomTestGeneratorBoneTypes
{
public:
    hkbCustomTestGeneratorBoneTypes(hkFinishLoadedObjectFlag);
    virtual ~hkbCustomTestGeneratorBoneTypes();
    uint8_t pad08[0x5b8];
};

class hkStringPtr
{
public:
    hkStringPtr(hkFinishLoadedObjectFlag);
    ~hkStringPtr();

    uint8_t data[0x8];
};

class hkbCustomTestGeneratorAnnotatedTypes : public hkbCustomTestGeneratorBoneTypes
{
public:
    hkbCustomTestGeneratorAnnotatedTypes(hkFinishLoadedObjectFlag);

    void* m_annotatedTypeCStringFilename;   // 5C0 const char*
    hkStringPtr m_annotatedTypeHkStringPtrFilename;   // 5C8
    void* m_annotatedTypeCStringScript;   // 5D0 const char*
    hkStringPtr m_annotatedTypeHkStringPtrScript;   // 5D8
    void* m_annotatedTypeCStringBoneAttachment;   // 5E0 const char*
    hkStringPtr m_annotatedTypeHkStringPtrBoneAttachment;   // 5E8
    void* m_annotatedTypeCStringLocalFrame;   // 5F0 const char*
    hkStringPtr m_annotatedTypeHkStringPtrLocalFrame;   // 5F8
    bool m_annotatedHiddenTypeCopyStart;   // 600
    int m_annotatedTypeHkInt32EventID;   // 604
    int m_annotatedTypeHkInt32VariableIndex;   // 608
    int m_annotatedTypeHkInt32AttributeIndex;   // 60C
    float m_annotatedTypeHkRealTime;   // 610
    bool m_annotatedTypeBoolNoVar;   // 614
    uint8_t m_annotatedTypeHkBoolNoVar[0x1];   // 615 hkBool
    char m_annotatedTypeHkInt8NoVar;   // 616
    short m_annotatedTypeHkInt16NoVar;   // 618
    int m_annotatedTypeHkInt32NoVar;   // 61C
    unsigned char m_annotatedTypeHkUint8NoVar;   // 620
    unsigned short m_annotatedTypeHkUint16NoVar;   // 622
    unsigned int m_annotatedTypeHkUint32NoVar;   // 624
    float m_annotatedTypeHkRealNoVar;   // 628
    bool m_annotatedTypeBoolOutput;   // 62C
    uint8_t m_annotatedTypeHkBoolOutput[0x1];   // 62D hkBool
    char m_annotatedTypeHkInt8Output;   // 62E
    short m_annotatedTypeHkInt16Output;   // 630
    int m_annotatedTypeHkInt32Output;   // 634
    unsigned char m_annotatedTypeHkUint8Output;   // 638
    unsigned short m_annotatedTypeHkUint16Output;   // 63A
    unsigned int m_annotatedTypeHkUint32Output;   // 63C
    float m_annotatedTypeHkRealOutput;   // 640
    bool m_annotatedHiddenTypeBool;   // 644
    uint8_t m_annotatedHiddenTypeHkBool[0x3];   // 645 hkBool
    void* m_annotatedHiddenTypeCString1;   // 648 const char*
    hkStringPtr m_annotatedHiddenTypeHkStringPtr1;   // 650
    void* m_annotatedHiddenTypeCString2;   // 658 const char*
    hkStringPtr m_annotatedHiddenTypeHkStringPtr2;   // 660
    char m_annotatedHiddenTypeHkInt8;   // 668
    short m_annotatedHiddenTypeHkInt16;   // 66A
    int m_annotatedHiddenTypeHkInt32;   // 66C
    unsigned char m_annotatedHiddenTypeHkUint8;   // 670
    unsigned short m_annotatedHiddenTypeHkUint16;   // 672
    unsigned int m_annotatedHiddenTypeHkUint32;   // 674
    bool m_annotatedHiddenTypeCopyEnd;   // 678
};

hkbCustomTestGeneratorAnnotatedTypes::hkbCustomTestGeneratorAnnotatedTypes(hkFinishLoadedObjectFlag flag)
    : hkbCustomTestGeneratorBoneTypes(flag), m_annotatedTypeHkStringPtrFilename(flag), m_annotatedTypeHkStringPtrScript(flag), m_annotatedTypeHkStringPtrBoneAttachment(flag), m_annotatedTypeHkStringPtrLocalFrame(flag), m_annotatedHiddenTypeHkStringPtr1(flag), m_annotatedHiddenTypeHkStringPtr2(flag)
{
}
}   // namespace ns_hkbCustomTestGeneratorAnnotatedTypes_ctor_hkFinishLoadedObjectFlag

// @f4 0x141f4f360
namespace ns_hkbCustomTestGenerator_scalar_deleting_dtor {
// src: PC_PDB_2019 0x141f4f360
// hkbCustomTestGenerator's vector deleting destructor: runs the destructor, then (when asked) returns the object to the thread's
// Havok heap using its recorded allocation size (or the class size when none was recorded).

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance();
    hkMemoryAllocator& heap() { return *m_heap; }

    uint8_t unk00[0x58];
    hkMemoryAllocator* m_heap;
};

extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS index)

inline hkMemoryRouter& hkMemoryRouter::getInstance()
{
    return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
}

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    uint16_t m_referenceCount;
    uint16_t m_memSizeAndFlags;
};

class hkStringPtr
{
public:
    ~hkStringPtr();

    uint8_t unk00[0x10];
};

class hkbCustomTestGeneratorBoneTypes : public hkReferencedObject
{
public:
    virtual ~hkbCustomTestGeneratorBoneTypes();

    uint8_t unk10[0x5c8 - 0x10];
};

class __declspec(novtable) hkbCustomTestGenerator : public hkbCustomTestGeneratorBoneTypes
{
public:
    virtual ~hkbCustomTestGenerator() {}

    void operator delete(void* p)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        int size = (b->m_memSizeAndFlags == 0xffff) ? (int)sizeof(hkbCustomTestGenerator) : b->m_memSizeAndFlags;
        hkMemoryRouter::getInstance().heap().blockFree(p, size);
    }

    void* hkbCustomTestGenerator_scalar_deleting_dtor(unsigned int auiFlags);

    hkStringPtr m_member5c8;
    hkStringPtr m_member5d8;
    hkStringPtr m_member5e8;
    hkStringPtr m_member5f8;
    uint8_t unk608[0x650 - 0x608];
    hkStringPtr m_member650;
    hkStringPtr m_member660;
    uint8_t unk670[0x690 - 0x670];
};

// The compiler-generated vector deleting destructor, written out under the placeholder name.
void* hkbCustomTestGenerator::hkbCustomTestGenerator_scalar_deleting_dtor(unsigned int auiFlags)
{
    this->hkbCustomTestGenerator::~hkbCustomTestGenerator();
    if (auiFlags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_hkbCustomTestGenerator_scalar_deleting_dtor

// @f4 0x141f4f410
namespace ns_hkbCustomTestGeneratorAnnotatedTypes_scalar_deleting_dtor {
// src: PC_PDB_2019 0x141f4f410
// hkbCustomTestGeneratorAnnotatedTypes's vector deleting destructor: runs the destructor, then (when asked) returns the object to the thread's
// Havok heap using its recorded allocation size (or the class size when none was recorded).

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance();
    hkMemoryAllocator& heap() { return *m_heap; }

    uint8_t unk00[0x58];
    hkMemoryAllocator* m_heap;
};

extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS index)

inline hkMemoryRouter& hkMemoryRouter::getInstance()
{
    return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
}

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    uint16_t m_referenceCount;
    uint16_t m_memSizeAndFlags;
};

class hkStringPtr
{
public:
    ~hkStringPtr();

    uint8_t unk00[0x10];
};

class hkbCustomTestGeneratorBoneTypes : public hkReferencedObject
{
public:
    virtual ~hkbCustomTestGeneratorBoneTypes();

    uint8_t unk10[0x5c8 - 0x10];
};

class __declspec(novtable) hkbCustomTestGeneratorAnnotatedTypes : public hkbCustomTestGeneratorBoneTypes
{
public:
    virtual ~hkbCustomTestGeneratorAnnotatedTypes() {}

    void operator delete(void* p)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        int size = (b->m_memSizeAndFlags == 0xffff) ? (int)sizeof(hkbCustomTestGeneratorAnnotatedTypes) : b->m_memSizeAndFlags;
        hkMemoryRouter::getInstance().heap().blockFree(p, size);
    }

    void* hkbCustomTestGeneratorAnnotatedTypes_scalar_deleting_dtor(unsigned int auiFlags);

    hkStringPtr m_member5c8;
    hkStringPtr m_member5d8;
    hkStringPtr m_member5e8;
    hkStringPtr m_member5f8;
    uint8_t unk608[0x650 - 0x608];
    hkStringPtr m_member650;
    hkStringPtr m_member660;
    uint8_t unk670[0x680 - 0x670];
};

// The compiler-generated vector deleting destructor, written out under the placeholder name.
void* hkbCustomTestGeneratorAnnotatedTypes::hkbCustomTestGeneratorAnnotatedTypes_scalar_deleting_dtor(unsigned int auiFlags)
{
    this->hkbCustomTestGeneratorAnnotatedTypes::~hkbCustomTestGeneratorAnnotatedTypes();
    if (auiFlags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_hkbCustomTestGeneratorAnnotatedTypes_scalar_deleting_dtor
