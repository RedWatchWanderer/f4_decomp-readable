// Functions of Havok/common/serialize/util/hkSerializeUtil in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x1415010d0
namespace ns_hkSerializeUtil_loadOnHeap_hkSerializeUtil_2 {
// hkSerializeUtil_loadOnHeap_hkSerializeUtil_2: 82 bytes.

struct Key24 {
    __m128 v;
    double d;
};

struct Scratch40 {
    unsigned char bytes[0x20];
};

void* hkIstream_ctor_char(Scratch40* self, void* a);
void* hkSerializeUtil_loadOnHeap_hkSerializeUtil(void* self, void* b, Key24* key);
void hkIstream_dtor(Scratch40* self);

void* hkSerializeUtil_loadOnHeap_hkSerializeUtil_2(void* a, void* b, const Key24* key)
{
    Key24 local;
    local.v = _mm_loadu_ps(reinterpret_cast<const float*>(key));
    local.d = key->d;
    Scratch40 tmp;
    void* node = hkIstream_ctor_char(&tmp, a);
    void* result = hkSerializeUtil_loadOnHeap_hkSerializeUtil(*(void**)((char*)node + 0x10), b, &local);
    hkIstream_dtor(&tmp);
    return result;
}
}   // namespace ns_hkSerializeUtil_loadOnHeap_hkSerializeUtil_2

// @f4 0x141501130
namespace ns_hkSerializeUtil_loadOnHeap_hkSerializeUtil_3 {
// hkSerializeUtil::LoadOptions layout. // src: PDB 1.10.155
struct LoadOptions {
	__m128 m_storage;        // 0x00
	void* m_typeInfoReg;     // 0x10
};

// hkIstream layout (reader pointer at offset 0x10). // src: PDB 1.10.155
struct hkStreamReader {
	char pad[0x10];          // 0x00
	void* m_pntr;            // 0x10
};

struct hkIstream {
	hkStreamReader m_streamReader;   // 0x00
	char pad[0x8];                   // 0x18
};

extern "C" {
hkIstream* hkIstream_ctor_void_int(hkIstream* pThis, const void* buf, int buflen);    // hkIstream::hkIstream  // src: PDB 1.10.155
void hkIstream_dtor(hkIstream* pThis);                                      // hkIstream::~hkIstream  // src: PDB 1.10.155
void* hkSerializeUtil_loadOnHeap_hkSerializeUtil(void* pStream, void* errorOut, LoadOptions* options);  // hkSerializeUtil::loadOnHeap  // src: PDB 1.10.155
}

// hkSerializeUtil::loadOnHeap  // src: PDB 1.10.155
void* hkSerializeUtil_loadOnHeap_hkSerializeUtil_3(const void* buf, int buflen, void* errorOut, const LoadOptions* options)
{
	LoadOptions localOptions;
	__m128 storage = _mm_loadu_ps((const float*)&options->m_storage);
	__m128d registry = _mm_load_sd((const double*)&options->m_typeInfoReg);

	hkIstream stream;
	localOptions.m_storage = storage;
	_mm_store_sd((double*)&localOptions.m_typeInfoReg, registry);

	hkIstream* s = hkIstream_ctor_void_int(&stream, buf, buflen);
	void* result = hkSerializeUtil_loadOnHeap_hkSerializeUtil(s->m_streamReader.m_pntr, errorOut, &localOptions);
	hkIstream_dtor(&stream);
	return result;
}
}   // namespace ns_hkSerializeUtil_loadOnHeap_hkSerializeUtil_3

// @f4 0x1415016b0
namespace ns_hkSerializeUtil_save {
void hkSerializeUtil_saveTagfile(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned int);

unsigned __int64 hkSerializeUtil_save(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned int auiArg4)
{
	hkSerializeUtil_saveTagfile(auiArg0, auiArg1, auiArg2, auiArg3, 0, (unsigned int)auiArg4);
	return auiArg0;
}
}   // namespace ns_hkSerializeUtil_save

// @f4 0x141501740
namespace ns_hkSerializeUtil_detectFormat_hkStreamReader_hkSerializeUtil_ErrorDetails {
extern unsigned __int64 hkContainerHeapAllocator_s_alloc;

struct hkStringPtr
{
    const char* m_stringAndFlag;
};

void hkStringPtr_ctor_void(hkStringPtr* apString);
void hkStringPtr_dtor(hkStringPtr* apString);

struct hkStreamReader;

struct hkLayoutRules
{
    unsigned char m_bytesInPointer;
    unsigned char m_littleEndian;
    unsigned char m_reusePaddingOptimization;
    unsigned char m_emptyBaseClassOptimization;
};

template <typename T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct FormatDetails
{
    int m_formatType;
    int m_formatVersion;
    hkStringPtr m_version;
    hkLayoutRules m_layoutRules;
    unsigned short m_maxPredicateId;
    unsigned short m_reserved;
    hkArray<unsigned short> m_truePredicates;
};

struct ErrorDetails
{
    int m_id;
    int m_reserved;
    hkStringPtr m_defaultMessage;
};

void hkSerializeUtil_detectFormat_hkSerializeUtil_2(hkStreamReader* apStream, FormatDetails* apDetails, ErrorDetails* apError);

int* hkSerializeUtil_detectFormat_hkStreamReader_hkSerializeUtil_ErrorDetails(int* apFormatType, hkStreamReader* apStream, ErrorDetails* apError)
{
    FormatDetails details;
    hkStringPtr_ctor_void(&details.m_version);
    details.m_truePredicates.m_data = nullptr;
    details.m_truePredicates.m_size = 0;
    details.m_truePredicates.m_capacityAndFlags = 0x80000000;
    hkSerializeUtil_detectFormat_hkSerializeUtil_2(apStream, &details, apError);
    *apFormatType = details.m_formatType;
    details.m_truePredicates.m_size = 0;
    if (details.m_truePredicates.m_capacityAndFlags >= 0)
    {
        void** vtable = *(void***)&hkContainerHeapAllocator_s_alloc;
        ((void(__fastcall*)(void*, void*, int))vtable[4])((void*)&hkContainerHeapAllocator_s_alloc,
            details.m_truePredicates.m_data, 2 * (details.m_truePredicates.m_capacityAndFlags & 0x3fffffff));
    }
    details.m_truePredicates.m_data = nullptr;
    details.m_truePredicates.m_capacityAndFlags = 0x80000000;
    hkStringPtr_dtor(&details.m_version);
    return apFormatType;
}
}   // namespace ns_hkSerializeUtil_detectFormat_hkStreamReader_hkSerializeUtil_ErrorDetails

// @f4 0x141501800
namespace ns_hkSerializeUtil_detectFormat_hkSerializeUtil {
struct Guard
{
    char data[0x20];
};

struct Handle
{
    char pad00[0x10];
    void* target;                   // 0x10
};

Handle* hkIstream_ctor_char(Guard* guard, void* source) throw();
void hkIstream_dtor(Guard* guard) throw();
void hkSerializeUtil_detectFormat_hkSerializeUtil_2(void* target, void* a, void* b);

void hkSerializeUtil_detectFormat_hkSerializeUtil(void* source, void* a, void* b)
{
    Guard guard;
    Handle* handle = hkIstream_ctor_char(&guard, source);
    hkSerializeUtil_detectFormat_hkSerializeUtil_2(handle->target, a, b);
    hkIstream_dtor(&guard);
}
}   // namespace ns_hkSerializeUtil_detectFormat_hkSerializeUtil

// @f4 0x141501d40
namespace ns_hkSerializeUtil_isLoadable {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual __int64 s4(__int64);
};
struct vc1 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual int s6(__int64);
};

extern unsigned char hkBinaryPackfileWriter_CURRENT_FILE_VERSION[];
extern unsigned char hkContainerHeapAllocator_s_alloc[];
extern unsigned char hkStructureLayout_HostLayoutRules[];
extern unsigned char hkSingleton_hkSerializeDeprecated_s_instance[];
extern "C" void hkStringPtr_ctor_void(__int64);
extern "C" void hkStringPtr_dtor(__int64);
extern "C" int hkSerializeUtil_detectFormat_hkSerializeUtil_2(__int64, __int64, int);
extern "C" int hkString_strCmp(__int64, __int64);
extern "C" int hkString_memCmp(__int64, __int64, int);
extern "C" __int64 hkTagfileReader_detectFormat_hkStreamReader(__int64, __int64);
extern "C" __int64 hkVersionUtil_getCurrentVersion();

static __forceinline void dealloc(__int64 allocator, __int64 ptr, unsigned int bytes)
{
    void** vt = *(void***)allocator;
    ((void (*)(__int64, __int64, unsigned int))vt[4])(allocator, ptr, bytes);
}

unsigned int hkSerializeUtil_isLoadable(__int64 a0)
{
    struct { __int64 q[5]; } lframe;

    __int64 v1004;
    __int64 v1005;
    __int64 v1010;
    __int64 v1019;
    __int64 v1020;
    __int64 v1025;
    __int64 v1036;
    __int64 v1050;
    __int64 v1051;
    unsigned int v1052;
    __int64 v1053;
    unsigned int v1067;
    unsigned int v1068;
    __int64 v1069;

    unsigned int v1075;
    __int64 v1088;
    __int64 v1097;
    __int64 v1098;
    __int64 v1099;
    unsigned int v1104;
    __int64 v1113;
    unsigned int v1114;
    __int64 v1115;
    __int64 v1116;
    __int64 v1117;
    unsigned int v1122;
    unsigned int v1131;
    unsigned int v1132;
    unsigned int v1135;
    __int64 v1134;
    unsigned int v1137;
    unsigned int v1166;
    unsigned int v1168;
    __int64 v_lh0;
    __int64 v1003;
    v1003 = (__int64)((__int64)(a0));
    if ((__int64)(a0) != (__int64)0) {
        __int64 v1070;
        v1004 = (__int64)(*(__int64*)((char*)((__int64)(a0))));
        v1005 = (__int64)((__int64)&v_lh0);
        v1010 = (__int64)((vc0*)((__int64)(a0)))->s4((__int64)(v1005));
        if ((unsigned char)*(unsigned char*)((char*)(v1010)) != (unsigned char)0) {
            v1019 = (__int64)((__int64)&v_lh0);
            v1020 = (__int64)(v1003);
            v1025 = (__int64)hkTagfileReader_detectFormat_hkStreamReader((__int64)(v1019), (__int64)(v1020));
            if ((int)*(int*)((char*)(v1025)) > (int)1) {
                return (unsigned int)1;
            }
            v1036 = (__int64)((__int64)&lframe + (__int64)8);
            hkStringPtr_ctor_void((__int64)(v1036));
            v1050 = (unsigned int)((unsigned int)0);
            v1051 = (__int64)((__int64)&lframe);
            v1052 = (unsigned int)((unsigned int)0);
            v1053 = (__int64)(v1003);
            *(__int64*)((char*)((__int64)&lframe) + 24) = (__int64)(v1050);
            *(int*)((char*)((__int64)&lframe) + 32) = (int)((unsigned int)(v1050));
            *(int*)((char*)((__int64)&lframe) + 36) = (int)((int)((-2147483647 - 1)));
            hkSerializeUtil_detectFormat_hkSerializeUtil_2((__int64)(v1053), (__int64)(v1051), (int)((int)(v1052)));
            v1067 = (unsigned int)(*(int*)((char*)((__int64)&lframe)));
            if (v1067 == (int)2) {
                v1068 = (unsigned int)((unsigned int)(v1050) + (unsigned int)4);
                v1069 = (__int64)((__int64)hkStructureLayout_HostLayoutRules);
                v1070 = (__int64)((__int64)&lframe + (__int64)16);
                v1075 = (int)hkString_memCmp((__int64)(v1070), (__int64)(v1069), (int)((int)(v1068)));
                if (v1075 == (unsigned int)0) {
                    v1088 = (__int64)hkVersionUtil_getCurrentVersion();
                    v1097 = (__int64)(*(__int64*)((char*)((__int64)&lframe) + 8));
                    v1098 = (__int64)(v1097 & (__int64)(-2));
                    if (v1098 != (__int64)0) {
                        if (v1088 == (__int64)0) goto L141501e16;
                        v1099 = (__int64)(v1088);
                        v1104 = (int)hkString_strCmp((__int64)(v1098), (__int64)(v1099));
                    } else {
                        v1113 = (__int64)(-v1088);
                        v1104 = (unsigned int)((v1088 != (__int64)0) ? (unsigned int)(-1) : (unsigned int)0);
                    }
                    if (v1104 != (unsigned int)0) goto L141501e16;
                    v1114 = (unsigned int)((int)(*(int*)hkBinaryPackfileWriter_CURRENT_FILE_VERSION));
                    if ((int)*(int*)((char*)((__int64)&lframe) + 4) == (int)(v1114)) goto L141501e2c;
                    goto L141501e16;
                }
                v1067 = (unsigned int)(*(int*)((char*)((__int64)&lframe)));
            }
            if (v1067 != (unsigned int)3) goto L141501e33;
            L141501e16:;
            v1115 = (__int64)((__int64)(*(__int64*)hkSingleton_hkSerializeDeprecated_s_instance));
            v1116 = (__int64)((__int64)&lframe);
            v1117 = (__int64)(*(__int64*)((char*)(v1115)));
            v1122 = (int)((vc1*)(v1115))->s6((__int64)(v1116));
            if (v1122 == (unsigned int)0) goto L141501e33;
            L141501e2c:;
            v1131 = (unsigned int)((int)1);
            goto L141501e35;
            L141501e33:;
            v1131 = (unsigned int)((unsigned int)(v1050));
            L141501e35:;
            v1132 = (unsigned int)(*(int*)((char*)((__int64)&lframe) + 36));
            *(int*)((char*)((__int64)&lframe) + 32) = (int)((unsigned int)(v1050));
            if ((int)(v1132) >= (int)0) {
                v1134 = (__int64)(*(__int64*)((char*)((__int64)&lframe) + 24));
                v1135 = (unsigned int)(v1132 & (unsigned int)1073741823);
                v1137 = (unsigned int)(v1135 + v1135);
                dealloc((__int64)hkContainerHeapAllocator_s_alloc, v1134, v1137);
            }
            *(__int64*)((char*)((__int64)&lframe) + 24) = (__int64)(v1050);
            *(int*)((char*)((__int64)&lframe) + 36) = (int)((int)((-2147483647 - 1)));
            hkStringPtr_dtor((__int64)((__int64)&lframe + (__int64)8));
            v1166 = (unsigned int)(v1131);
            return (unsigned int)(v1166);
        }
    }
    v1168 = (unsigned int)((unsigned int)0);
    return (unsigned int)(v1168);
}
}   // namespace ns_hkSerializeUtil_isLoadable

// @f4 0x141501ea0
namespace ns_classSignaturesUpToDate {
namespace hkString {
    int strCmp(const char* a, const char* b);
    int strLen(const char* text);
}

class hkClass {
public:
    unsigned int getSignature(int flags) const;
};

class hkPackfileSectionHeader;

class hkPackfileHeader {
public:
    const hkPackfileSectionHeader* getSectionHeader(const void* data, int index) const;

    int m_magic[2];
    int m_userTag;
    int m_fileVersion;
    unsigned char m_layoutRules[4];
    int m_numSections;
};

class hkTypeInfoRegistry {
public:
    virtual void unused0();
    virtual void unused1();
    virtual void unused2();
    virtual void unused3();
    virtual void unused4();
    virtual const hkClass* getClass(const char* className);
};

class hkPackfileSectionHeader {
public:
    char m_sectionTag[20];
    int m_dataStart;
    int m_dataSize;
    int m_padding[9];
};

struct hkPackfileObject {
    unsigned int m_signature;
    unsigned char m_type;
    unsigned char m_name[1];
};

extern const char* hkBinaryPackfileWriter_SECTION_TAG_CLASSNAMES;

bool& classSignaturesUpToDate(bool& result, const void* data, hkTypeInfoRegistry* registry)
{
    int offset = 0;
    int i = 0;
    const hkPackfileHeader* header = static_cast<const hkPackfileHeader*>(data);
    const hkPackfileSectionHeader* section = header->getSectionHeader(data, 0);

    for (; i < header->m_numSections; ++i)
    {
        if (hkString::strCmp(section->m_sectionTag, hkBinaryPackfileWriter_SECTION_TAG_CLASSNAMES) == 0)
        {
            while (offset < section->m_dataSize - 6)
            {
                int position = section->m_dataStart + offset;
                const hkPackfileObject* object =
                    reinterpret_cast<const hkPackfileObject*>(static_cast<const char*>(data) + position);
                unsigned int signature = object->m_signature;
                if (object->m_name[0] == 0xFF)
                    break;
                if (object->m_type != 9)
                {
                    result = false;
                    return result;
                }
                const hkClass* klass = registry->getClass(reinterpret_cast<const char*>(object->m_name));
                if (!klass)
                {
                    result = false;
                    return result;
                }
                if (signature != klass->getSignature(0))
                {
                    result = false;
                    return result;
                }
                offset += hkString::strLen(reinterpret_cast<const char*>(object->m_name)) + 6;
            }
            result = true;
            return result;
        }
        ++section;
    }
    result = false;
    return result;
}
}   // namespace ns_classSignaturesUpToDate
