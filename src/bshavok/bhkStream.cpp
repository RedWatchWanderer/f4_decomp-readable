// Functions of bshavok/bhkStream in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <windows.h>
#include <intrin.h>
#include <atomic>
#include <emmintrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141db9990
namespace ns_hkMath_quadFabs_bhkStream {
// Clears the top bit of each 32-bit lane of the vector (the absolute value of four floats) and returns it.
__m128i hkMath_quadFabs_bhkStream(const __m128i* value)
{
    return _mm_srli_epi32(_mm_slli_epi32(*value, 1), 1);
}
}   // namespace ns_hkMath_quadFabs_bhkStream

// @f4 0x141db99b0
namespace ns_bhkStream_SetSaveTargetLayout {
extern unsigned int CurrentLayout_2;
void bhkStream_SetSaveTargetLayout(unsigned int value)
{
    CurrentLayout_2 = value;
}
}   // namespace ns_bhkStream_SetSaveTargetLayout

// @f4 0x141db99c0
namespace ns_bhkStream_GetSaveTargetLayout {
extern unsigned int CurrentLayout_2;
unsigned int bhkStream_GetSaveTargetLayout()
{
    return CurrentLayout_2;
}
}   // namespace ns_bhkStream_GetSaveTargetLayout

// @f4 0x141db99d0
namespace ns_bhkStream_SaveBinary_NiStream_hkArray_hkVector4f_hkContainerHeapAllocator {
// src: PC_PDB_2019 0x141db99d0

class NiBinaryStream
{
public:
    virtual ~NiBinaryStream();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual uint64_t DoWrite(const void* apBuffer, uint32_t auiBytes);

    void Write(const void* apBuffer, uint32_t auiBytes)
    {
        m_uiAbsoluteCurrentPos += DoWrite(apBuffer, auiBytes);
    }

    uint64_t m_uiAbsoluteCurrentPos;
};

class NiStream
{
public:
    virtual ~NiStream();
    uint8_t m_aucHeaderAndState[0x398];
    NiBinaryStream* m_pkOstr;
};

class hkVector4f
{
public:
    hkVector4f(const hkVector4f& arOther) : m_quad(arOther.m_quad) {}

    __m128 m_quad;
};

struct hkContainerHeapAllocator
{
};

template <class T, class Allocator>
class hkArray
{
public:
    int getSize() const
    {
        return m_size;
    }

    T& operator[](int i)
    {
        return m_data[i];
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
inline void NiStreamSaveBinary(NiStream& arStream, const T& arValue)
{
    arStream.m_pkOstr->Write(&arValue, sizeof(T));
}

namespace bhkStream
{
    int SaveBinary(NiStream& arStream, hkArray<hkVector4f, hkContainerHeapAllocator>& arArray)
    {
        int size = arArray.getSize();
        NiStreamSaveBinary(arStream, size);
        int bytesWritten = size * sizeof(hkVector4f);
        for (int i = 0; i < size; ++i)
        {
            hkVector4f vector = arArray[i];
            NiStreamSaveBinary(arStream, vector);
        }
        return bytesWritten;
    }
}
}   // namespace ns_bhkStream_SaveBinary_NiStream_hkArray_hkVector4f_hkContainerHeapAllocator

// @f4 0x141db9a90
namespace ns_bhkStream_LoadBinary_NiStream_hkArray_hkVector4f_hkContainerHeapAllocator {
extern __declspec(thread) uint32_t etMemContextS_2;
struct AllocationContext {
    unsigned int previous;
    void Enter(unsigned int value) {
        previous = etMemContextS_2;
        etMemContextS_2 = value;
    }
    void Leave() { etMemContextS_2 = previous; }
};
class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    virtual bool IsValid() const;
    virtual void Seek(int offset);
    virtual unsigned int GetPosition() const;
    virtual void SetEndianSwap(bool swap);
    virtual size_t Read(void* destination, size_t size);

    size_t position;
    void ReadBytes(void* destination, size_t size) {
        position += Read(destination, size);
    }
};

class NiStream {
public:
    virtual ~NiStream();
    char m_BSStreamHeader[456];
    char m_kGroups[48];
    unsigned int m_uiNifFileVersion;
    unsigned int m_uiNifFileUserDefinedVersion;
    char m_acFileName[260];
    bool m_bSaveLittleEndian;
    bool m_bSourceIsLittleEndian;
    void* m_pkSearchPath;
    char m_kObjects[32];
    char m_kObjectSizes[32];
    char m_kTopObjects[32];
    char m_kFixedStrings[32];
    NiBinaryStream* m_pkIstr;
};
namespace bhkStream {
// src: PC_PDB_2019 0x141db9a90
int LoadBinary(NiStream& arStream, hkArray<hkVector4f, hkContainerHeapAllocator>& arArray)
{
    AllocationContext scope;
    scope.Enter(0x32);
    unsigned int ielements = 0;
    arStream.m_pkIstr->ReadBytes(&ielements, sizeof(ielements));
    arArray.clearAndDeallocate();
    arArray.setSize(static_cast<int>(ielements));
    int bytes = static_cast<int>(ielements * sizeof(hkVector4f));
    for (unsigned int index = 0; index < ielements; ++index)
        arStream.m_pkIstr->ReadBytes(&arArray[index], sizeof(hkVector4f));
    scope.Leave();
    return bytes;
}
}
}   // namespace ns_bhkStream_LoadBinary_NiStream_hkArray_hkVector4f_hkContainerHeapAllocator

// @f4 0x141db9bc0
namespace ns_bhkStream_SaveBinary_NiStream_hkArray_u_int_hkContainerHeapAllocator {
typedef uint64_t (*Callback3R)(uint64_t, uint64_t, uint64_t);

int bhkStream_SaveBinary_NiStream_hkArray_u_int_hkContainerHeapAllocator(int64_t argument1,int64_t *argument2)
{
  int value1;
  int64_t *value2;
  int64_t value3;
  int64_t value4;
  int value5;
  int buffer8 [2];
  uint32_t buffer10 [2];

  buffer8[0] = (int)argument2[1];
  value2 = *(int64_t **)(argument1 + 0x3a0);
  value3 = ((Callback3R)(*(uint64_t *)(*value2 + 0x30)))((uint64_t)(value2), (uint64_t)(buffer8), (uint64_t)(4));
  value5 = 0;
  value2[1] = value2[1] + value3;
  value1 = buffer8[0] * 4;
  if (0 < buffer8[0]) {
    value3 = 0;
    do {
      value2 = *(int64_t **)(argument1 + 0x3a0);
      buffer10[0] = *(uint32_t *)(value3 + *argument2);
      value4 = ((Callback3R)(*(uint64_t *)(*value2 + 0x30)))((uint64_t)(value2), (uint64_t)(buffer10), (uint64_t)(4));
      value5 = value5 + 1;
      value3 = value3 + 4;
      value2[1] = value2[1] + value4;
    } while (value5 < buffer8[0]);
  }
  return value1;
}
}   // namespace ns_bhkStream_SaveBinary_NiStream_hkArray_u_int_hkContainerHeapAllocator

// @f4 0x141db9e00
namespace ns_bhkStream_SaveBinary_NiStream_hknpShape {
// src: PC_PDB_2019 0x141db9e00

class hkStructureLayout
{
public:
    struct LayoutRules
    {
        unsigned char m_bytesInPointer;
        unsigned char m_littleEndian;
        unsigned char m_reusePaddingOptimization;
        unsigned char m_emptyBaseClassOptimization;
    };
    hkStructureLayout() throw();
    hkStructureLayout(const LayoutRules& rules) throw();
protected:
    LayoutRules m_rules;
};

class hkPackfileWriter
{
public:
    class AddObjectListener;
    struct Options
    {
        Options()
            : m_userTag(0), m_writeMetaInfo(false), m_writeSerializedFalse(false), m_contentsVersion(0)
        {
        }
        unsigned int m_userTag;
        hkStructureLayout m_layout;
        bool m_writeMetaInfo;
        bool m_writeSerializedFalse;
        const char* m_contentsVersion;
        hkArray<unsigned short> m_truePredicates;
    };
};

namespace hkSerializeUtil
{
    enum SaveOptionBits
    {
        SAVE_DEFAULT = 0x00,
        SAVE_TEXT_FORMAT = 0x01,
        SAVE_SERIALIZE_IGNORED_MEMBERS = 0x02,
        SAVE_WRITE_ATTRIBUTES = 0x04,
        SAVE_CONCISE = 0x08
    };
    struct SaveOptions : public hkFlags<SaveOptionBits, int>
    {
        SaveOptions(SaveOptionBits b = SAVE_DEFAULT) : hkFlags<SaveOptionBits, int>(b) {}
    };
    hkResult savePackfile(const void* object, const hkClass& klass, hkStreamWriter* writer,
        const hkPackfileWriter::Options& opts,
        hkPackfileWriter::AddObjectListener* listener = 0,
        SaveOptions options = SAVE_DEFAULT) throw();
}

class hknpShape;

extern "C" const hkClass* hknpShape_staticClass() throw();
extern "C" const hkStructureLayout::LayoutRules hkStructureLayout_MsvcAmd64LayoutRules;

class NiBinaryStream
{
public:
    virtual void V00() throw();
    virtual void V01() throw();
    virtual void V02() throw();
    virtual void V03() throw();
    virtual void V04() throw();
    virtual void V05() throw();
    virtual unsigned __int64 Write(void const* buf, size_t numBytes) throw();
    unsigned __int64 m_uiStreamPos;
    void Save(const void* buf, unsigned int n) { m_uiStreamPos += Write(buf, n); }
};

class NiStream
{
public:
    virtual ~NiStream();
    unsigned __int64 unk008;
    unsigned __int64 unk010;
    unsigned __int64 unk018;
    unsigned __int64 unk020;
    unsigned __int64 unk028;
    unsigned __int64 unk030;
    unsigned __int64 unk038;
    unsigned __int64 unk040;
    unsigned __int64 unk048;
    unsigned __int64 unk050;
    unsigned __int64 unk058;
    unsigned __int64 unk060;
    unsigned __int64 unk068;
    unsigned __int64 unk070;
    unsigned __int64 unk078;
    unsigned __int64 unk080;
    unsigned __int64 unk088;
    unsigned __int64 unk090;
    unsigned __int64 unk098;
    unsigned __int64 unk0A0;
    unsigned __int64 unk0A8;
    unsigned __int64 unk0B0;
    unsigned __int64 unk0B8;
    unsigned __int64 unk0C0;
    unsigned __int64 unk0C8;
    unsigned __int64 unk0D0;
    unsigned __int64 unk0D8;
    unsigned __int64 unk0E0;
    unsigned __int64 unk0E8;
    unsigned __int64 unk0F0;
    unsigned __int64 unk0F8;
    unsigned __int64 unk100;
    unsigned __int64 unk108;
    unsigned __int64 unk110;
    unsigned __int64 unk118;
    unsigned __int64 unk120;
    unsigned __int64 unk128;
    unsigned __int64 unk130;
    unsigned __int64 unk138;
    unsigned __int64 unk140;
    unsigned __int64 unk148;
    unsigned __int64 unk150;
    unsigned __int64 unk158;
    unsigned __int64 unk160;
    unsigned __int64 unk168;
    unsigned __int64 unk170;
    unsigned __int64 unk178;
    unsigned __int64 unk180;
    unsigned __int64 unk188;
    unsigned __int64 unk190;
    unsigned __int64 unk198;
    unsigned __int64 unk1A0;
    unsigned __int64 unk1A8;
    unsigned __int64 unk1B0;
    unsigned __int64 unk1B8;
    unsigned __int64 unk1C0;
    unsigned __int64 unk1C8;
    unsigned __int64 unk1D0;
    unsigned __int64 unk1D8;
    unsigned __int64 unk1E0;
    unsigned __int64 unk1E8;
    unsigned __int64 unk1F0;
    unsigned __int64 unk1F8;
    unsigned int m_uiNifFileVersion;
    unsigned int m_uiNifFileUserDefinedVersion;
    char m_acFileName[260];
    bool m_bSaveLittleEndian;
    bool m_bSourceIsLittleEndian;
    void* m_pkSearchPath;
    unsigned __int64 unk318;
    unsigned __int64 unk320;
    unsigned __int64 unk328;
    unsigned __int64 unk330;
    unsigned __int64 unk338;
    unsigned __int64 unk340;
    unsigned __int64 unk348;
    unsigned __int64 unk350;
    unsigned __int64 unk358;
    unsigned __int64 unk360;
    unsigned __int64 unk368;
    unsigned __int64 unk370;
    unsigned __int64 unk378;
    unsigned __int64 unk380;
    unsigned __int64 unk388;
    unsigned __int64 unk390;
    NiBinaryStream* m_pkIstr;
    NiBinaryStream* m_pkOstr;
};


namespace bhkStream { int SaveBinary(NiStream& arStream, hknpShape const* apShape) throw(); }

int bhkStream::SaveBinary(NiStream& arStream, hknpShape const* apShape) throw()
{
    int bytesWritten = 0;
    int isize;

    // Q14: isize is cleared at the start of each branch (the compiler merges the two stores ahead of the test); a single
    // initialiser at the declaration gives a different callee-saved register assignment.
    if (apShape) {
        isize = 0;
        hkPackfileWriter::Options opt;
        {
            hkStructureLayout layout(hkStructureLayout_MsvcAmd64LayoutRules);
            opt.m_layout = layout;
        }
        hkArray<char, hkContainerHeapAllocator> tempPackfileBuffer;
        hkOstream out(tempPackfileBuffer);

        hkSerializeUtil::savePackfile(apShape, *hknpShape_staticClass(), out.getStreamWriter(), opt);

        isize = tempPackfileBuffer.getSize();
        arStream.m_pkOstr->Save(&isize, sizeof(isize));
        bytesWritten += sizeof(isize);
        if (isize) {
            arStream.m_pkOstr->Save(tempPackfileBuffer.begin(), isize);
            bytesWritten += isize;
        }
    } else {
        isize = 0;
        arStream.m_pkOstr->Save(&isize, sizeof(isize));
        bytesWritten += sizeof(isize);
    }
    return bytesWritten;
}
}   // namespace ns_bhkStream_SaveBinary_NiStream_hknpShape
