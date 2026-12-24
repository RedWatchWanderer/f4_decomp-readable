// Functions of Havok/common/base/reflection/util/hkVariantDataUtil in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <windows.h>
#include <time.h>
#include <intrin.h>

// @f4 0x141932690
namespace ns_hkVariantDataUtil_getReal {
float hkVariantDataUtil_getReal(int type, const void* data)
{
    switch (type)
    {
    case 0xb:
        return *(const float*)data;
    case 0x20:
    {
        int value = (int)(*(const int16_t*)data) << 16;
        return *(const float*)&value;
    }
    default:
        return 0.0f;
    }
}
}   // namespace ns_hkVariantDataUtil_getReal

// @f4 0x1419326c0
namespace ns_hkVariantDataUtil_setReal {
struct hkClassMember
{
    enum Type
    {
        TYPE_REAL = 11,
        TYPE_HALF = 32
    };
};

struct hkVariantDataUtil
{
    static void setReal(hkClassMember::Type type, void* data, float value);
};

// src: PC_PDB_2019 0x1419326c0
void hkVariantDataUtil::setReal(hkClassMember::Type type, void* data, float value)
{
    switch (type)
    {
    case hkClassMember::TYPE_REAL:
        *(float*)data = value;
        break;
    case hkClassMember::TYPE_HALF:
    {
        union { float f; int i; } u;
        u.f = value;
        *(short*)data = (short)(u.i >> 16);
        break;
    }
    default:
        break;
    }
}
}   // namespace ns_hkVariantDataUtil_setReal

// @f4 0x1419326f0
namespace ns_hkVariantDataUtil_setHalf {
class hkClassMember
{
public:
    enum Type {
        TYPE_HALF_VECTOR = 0xb,
        TYPE_HALF = 0x20
    };
};

class hkHalf
{
public:
    short m_value;
};

struct hkVariantDataUtil
{
    static void setHalf(hkClassMember::Type type, void* data, hkHalf value);
};

// src: PC_PDB_2019 0x1419326f0
void hkVariantDataUtil::setHalf(hkClassMember::Type type, void* data, hkHalf value)
{
    switch (type) {
    case hkClassMember::TYPE_HALF_VECTOR:
        *static_cast<int*>(data) = static_cast<int>(value.m_value) << 16;
        break;
    case hkClassMember::TYPE_HALF:
        *static_cast<short*>(data) = value.m_value;
        break;
    }
}
}   // namespace ns_hkVariantDataUtil_setHalf

// @f4 0x141932710
namespace ns_hkVariantDataUtil_getInt_hkClassMember_Type_void {
struct hkVariantDataUtil { static __int64 getInt(hkClassMember::Type type,const void* data); };
// src: PC_PDB_2019 0x141932710
__int64 hkVariantDataUtil::getInt(hkClassMember::Type type,const void* data) {
 switch(type) {
 case hkClassMember::TYPE_BOOL:
 case hkClassMember::TYPE_CHAR:
 case hkClassMember::TYPE_INT8: return *static_cast<const signed char*>(data);
 case hkClassMember::TYPE_UINT8: return *static_cast<const unsigned char*>(data);
 case hkClassMember::TYPE_INT16: return *static_cast<const short*>(data);
 case hkClassMember::TYPE_UINT16: return *static_cast<const unsigned short*>(data);
 case hkClassMember::TYPE_INT32: return *static_cast<const int*>(data);
 case hkClassMember::TYPE_UINT32: return *static_cast<const unsigned int*>(data);
 case hkClassMember::TYPE_INT64:
 case hkClassMember::TYPE_UINT64:
 case hkClassMember::TYPE_ULONG: return *static_cast<const __int64*>(data);
 default: return 0;
 }
}
}   // namespace ns_hkVariantDataUtil_getInt_hkClassMember_Type_void

// @f4 0x1419327a0
namespace ns_hkVariantDataUtil_getInt_hkClassMember_Type_hkClassMember_Type_void {
// Havok variant-data utility types. The shared headers do not declare them.
// src: PC_PDB_2019 0x1419327a0

class hkClassMember
{
public:
    enum Type
    {
        TYPE_VOID = 0x00,
        TYPE_ENUM = 0x18,
        TYPE_FLAGS = 0x1f
    };
};

struct hkVariantDataUtil
{
    static __int64 getInt(hkClassMember::Type type, hkClassMember::Type subType, const void* data);
    static __int64 getInt(hkClassMember::Type type, const void* data);
};

__int64 hkVariantDataUtil::getInt(hkClassMember::Type type, hkClassMember::Type subType, const void* data)
{
    hkClassMember::Type actualType = subType;
    if (type == hkClassMember::TYPE_ENUM || type == hkClassMember::TYPE_FLAGS)
        return getInt(actualType, data);
    return getInt(type, data);
}
}   // namespace ns_hkVariantDataUtil_getInt_hkClassMember_Type_hkClassMember_Type_void

// @f4 0x1419327c0
namespace ns_hkVariantDataUtil_setInt_hkClassMember_Type_void_int64 {
// Havok 2014.1 hkVariantDataUtil.h

class hkVariantDataUtil
{
	public:
		static void __cdecl setInt( hkClassMember::Type type, void* data, hkInt64 value );
};

// src: PC_PDB_2019 0x1419327c0
void __cdecl hkVariantDataUtil::setInt( hkClassMember::Type type, void* data, hkInt64 value )
{
	switch ( type )
	{
		case hkClassMember::TYPE_BOOL:
		{
			*(hkBool*)data = ( value != 0 );
			break;
		}
		case hkClassMember::TYPE_CHAR:
		case hkClassMember::TYPE_INT8:
		case hkClassMember::TYPE_UINT8:
		{
			*(hkUint8*)data = hkUint8( value );
			break;
		}
		case hkClassMember::TYPE_INT16:
		case hkClassMember::TYPE_UINT16:
		{
			*(hkUint16*)data = hkUint16( value );
			break;
		}
		case hkClassMember::TYPE_INT32:
		case hkClassMember::TYPE_UINT32:
		{
			*(hkUint32*)data = hkUint32( value );
			break;
		}
		case hkClassMember::TYPE_INT64:
		case hkClassMember::TYPE_UINT64:
		case hkClassMember::TYPE_ULONG:
		{
			*(hkInt64*)data = value;
			break;
		}
		default: break;
	}
}
}   // namespace ns_hkVariantDataUtil_setInt_hkClassMember_Type_void_int64

// @f4 0x141932840
namespace ns_hkVariantDataUtil_setInt_hkClassMember_Type_hkClassMember_Type_void_int64 {
void hkVariantDataUtil_setInt_hkClassMember_Type_void_int64(int code, void* arg, void* arg2);

void hkVariantDataUtil_setInt_hkClassMember_Type_hkClassMember_Type_void_int64(int code, int value, void* arg, void* arg2)
{
    if (code == 0x18 || code == 0x1f)
        hkVariantDataUtil_setInt_hkClassMember_Type_void_int64(value, arg, arg2);
    else
        hkVariantDataUtil_setInt_hkClassMember_Type_void_int64(code, arg, arg2);
}
}   // namespace ns_hkVariantDataUtil_setInt_hkClassMember_Type_hkClassMember_Type_void_int64

// @f4 0x141932870
namespace ns_hkVariantDataUtil_getString {
// src: PC_PDB_2019 0x141932870
unsigned long long hkVariantDataUtil_getString(int code, void* p) {
    switch (code) { case 0x1d: return *(unsigned long long*)p; case 0x21: return *(unsigned long long*)p & 0xfffffffffffffffeULL; default: return 0; }
}
}   // namespace ns_hkVariantDataUtil_getString

// @f4 0x141932890
namespace ns_hkVariantDataUtil_setString {
// src: PC_PDB_2019 0x141932890

class hkClassMember
{
public:
    enum Type
    {
        TYPE_VOID = 0,
        TYPE_CSTRING = 0x1d,
        TYPE_STRINGPTR = 0x21
    };
};

class hkStringPtr
{
public:
    hkStringPtr& operator=(const char* value);
};

struct hkVariantDataUtil
{
    static void setString(hkClassMember::Type type, void* data, const char* value);
};

void hkVariantDataUtil::setString(hkClassMember::Type type, void* data, const char* value)
{
    switch (type)
    {
    case hkClassMember::TYPE_CSTRING:
        *(const char**)data = value;
        break;
    case hkClassMember::TYPE_STRINGPTR:
        *(hkStringPtr*)data = value;
        break;
    }
}
}   // namespace ns_hkVariantDataUtil_setString

// @f4 0x1419328c0
namespace ns_hkVariantDataUtil_needsConstruction {
typedef uint8_t hkUint8;
typedef uint32_t hkUint32;

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }

    char m_bool;
};

template<typename ENUM, typename STORAGE>
class hkEnum
{
public:
    ENUM get() const { return static_cast<ENUM>(m_storage); }

    STORAGE m_storage;
};

class hkClass
{
public:
    const char* getName() const;
};

class hkClassMember
{
public:
    enum Type
    {
        TYPE_POINTER = 20,
        TYPE_ARRAY = 22,
        TYPE_STRUCT = 25,
        TYPE_VARIANT = 28,
        TYPE_STRINGPTR = 33
    };

    Type getType() const { return m_type.get(); }
    const hkClass* getClass() const;

    const char* m_name;
    const hkClass* m_class;
    const void* m_enum;
    hkEnum<Type, hkUint8> m_type;
    hkEnum<Type, hkUint8> m_subtype;
};

class hkTypeInfo
{
public:
    typedef void (*FinishLoadedObjectFunction)(void*, int);
    typedef void (*CleanupLoadedObjectFunction)(void*);

    const char* m_typeName;
    const char* m_scopedName;
    FinishLoadedObjectFunction m_finishLoadedObjectFunction;
    CleanupLoadedObjectFunction m_cleanupLoadedObjectFunction;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    mutable hkUint32 m_memSizeAndRefCount;
};

class hkTypeInfoRegistry : public hkReferencedObject
{
public:
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual const hkTypeInfo* getTypeInfo(const char* typeName) const;
};

class hkVariantDataUtil
{
public:
    static hkBool needsConstruction(const hkTypeInfoRegistry* infoReg, hkClassMember& mem);
};

// Whether a member must be constructed in place: pointers, arrays, variants and string pointers always; structs only
// when their registered type has finish/cleanup functions.
// src: PC_PDB_2019 0x1419328c0
hkBool hkVariantDataUtil::needsConstruction(const hkTypeInfoRegistry* infoReg, hkClassMember& mem)
{
    switch (mem.getType())
    {
    case hkClassMember::TYPE_POINTER:
    case hkClassMember::TYPE_ARRAY:
    case hkClassMember::TYPE_VARIANT:
    case hkClassMember::TYPE_STRINGPTR:
        return true;
    case hkClassMember::TYPE_STRUCT:
    {
        const hkTypeInfo* info = infoReg->getTypeInfo(mem.getClass()->getName());
        return info && (info->m_cleanupLoadedObjectFunction || info->m_finishLoadedObjectFunction);
    }
    default:
        return false;
    }
}
}   // namespace ns_hkVariantDataUtil_needsConstruction

// @f4 0x141932980
namespace ns_hkVariantDataUtil_newInstance {
// src: PC_PDB_2019 0x141932980
// Original: Havok/Common/Base/Reflection/Util/hkVariantDataUtil.cpp
// static void hkVariantDataUtil::newInstance(hkClass const& cls, void* data)

class hkBool { public: bool m_value; };

struct hkClass
{
    const char*      m_name;                     // +0x00
    const hkClass*   m_parent;                   // +0x08
    int              m_objectSize;               // +0x10
    int              m_numImplementedInterfaces; // +0x14
    const void*      m_declaredEnums;            // +0x18
    int              m_numDeclaredEnums;         // +0x20
    const void*      m_declaredMembers;          // +0x28
    int              m_numDeclaredMembers;       // +0x30
    const void*      m_defaults;                 // +0x38
    const void*      m_attributes;               // +0x40
    unsigned int     m_flags;                    // +0x48
    int              m_describedVersion;         // +0x4c

    hkBool hasVtable() const;                    // 0x1414ffaa0 (by value, thiscall)
};

extern int hkClass_getObjectSize(const hkClass* cls);        // hkClass::getObjectSize() const -> size_t
extern int hkString_memSet(void* p, int c, int n);     // hkString::memCmp (result unused here)

struct VariantData                                    // the freshly-allocated object that `data` points at
{
    void*        vtable;      // +0x00
    unsigned int header;      // +0x08  word written as (objectSize << 16) | 1
};

// src: PC_PDB_2019 0x141932980
// Original: static void hkVariantDataUtil::newInstance(hkClass const& cls, void* data)
class hkVariantDataUtil                                   // PDB: size-1 utility class owning static newInstance
{
public:
    static void newInstance(const hkClass& cls, void* data);   // 0x141932980
};

// src: PC_PDB_2019 0x141932980
void hkVariantDataUtil::newInstance(const hkClass& cls, void* data)
{
    hkString_memSet(data, 0, hkClass_getObjectSize(&cls));

    if (cls.hasVtable().m_value)
    {
        unsigned int header = ((unsigned int)hkClass_getObjectSize(&cls) << 16) | 1u;
        long* pw = (long*)&((VariantData*)data)->header;
        for (;;) {
            long cur = *pw;
            if (_InterlockedCompareExchange(pw, (long)header, cur) != cur) continue;   // retry while exchange failed (folds to the cmpxchg ZF)
            break;
        }
    }
}
}   // namespace ns_hkVariantDataUtil_newInstance

// @f4 0x1419329f0
namespace ns_hkVariantDataUtil_deleteInstance {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint64_t hkClass_getName(uint64_t);
extern void hkTypeInfo_cleanupLoadedObject(uint64_t, uint64_t);

void hkVariantDataUtil_deleteInstance(int64_t *argument1,uint64_t argument2,uint64_t argument3)
{
  uint64_t value1;
  int64_t value2;

  value2 = *argument1;
  value1 = hkClass_getName((uint64_t)(argument2));
  value2 = ((Callback2R)(*(uint64_t *)(value2 + 0x40)))((uint64_t)(argument1), (uint64_t)(value1));
  if ((value2 != 0) && (*(int64_t *)(value2 + 0x10) != 0)) {
    hkTypeInfo_cleanupLoadedObject((uint64_t)(value2), (uint64_t)(argument3));
  }
  return;
}
}   // namespace ns_hkVariantDataUtil_deleteInstance

// @f4 0x141932a50
namespace ns_hkVariantDataUtil_finishObject {
class hkTypeInfo;

class hkClass {
public:
    const char* getName() const;

    const char* m_name;
    const hkClass* m_parent;
    int m_objectSize;
    int m_numImplementedInterfaces;
    const void* m_declaredEnums;
    int m_numDeclaredEnums;
    const void* m_declaredMembers;
    int m_numDeclaredMembers;
    const void* m_defaults;
    const void* m_attributes;
    unsigned int m_flags;
    int m_describedVersion;
};

class hkTypeInfoRegistry {
public:
    virtual ~hkTypeInfoRegistry();
    virtual void registerTypeInfo(const hkTypeInfo* typeInfo);
    virtual void merge(const hkTypeInfoRegistry& other);
    virtual const hkTypeInfo* cleanupLoadedObject(void* obj, const char* className) const;
    virtual const hkTypeInfo* finishLoadedObject(void* obj, const char* className) const;
    virtual void vtableSlot5();
    virtual void vtableSlot6();
    virtual void vtableSlot7();
    virtual const hkTypeInfo* getTypeInfo(const char* name) const;
};

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    int m_memSizeAndFlags;
};

class hkTypeInfo : public hkReferencedObject {
public:
    void* m_finishData;
};

void hkTypeInfo_finishLoadedObject(const hkTypeInfo* typeInfo, void* data, int flag);

class hkVariantDataUtil {
public:
    static void finishObject(const hkTypeInfoRegistry* infoReg, const hkClass& cls, void* data);
};

// src: PC_PDB_2019 0x141932a50
void hkVariantDataUtil::finishObject(const hkTypeInfoRegistry* infoReg, const hkClass& cls, void* data)
{
    const hkTypeInfo* typeInfo = infoReg->getTypeInfo(cls.getName());
    if (typeInfo && typeInfo->m_finishData) {
        hkTypeInfo_finishLoadedObject(typeInfo, data, 1);
    }
}
}   // namespace ns_hkVariantDataUtil_finishObject

// @f4 0x141932ab0
namespace ns_hkVariantDataUtil_finishObjectWithoutTracker {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint64_t hkClass_getName(uint64_t);
extern void hkTypeInfo_finishLoadedObjectWithoutTracker(uint64_t, uint64_t, uint64_t);

void hkVariantDataUtil_finishObjectWithoutTracker(int64_t *argument1,uint64_t argument2,uint64_t argument3)
{
  uint64_t value1;
  int64_t value2;

  value2 = *argument1;
  value1 = hkClass_getName((uint64_t)(argument2));
  value2 = ((Callback2R)(*(uint64_t *)(value2 + 0x40)))((uint64_t)(argument1), (uint64_t)(value1));
  if ((value2 != 0) && (*(int64_t *)(value2 + 0x10) != 0)) {
    hkTypeInfo_finishLoadedObjectWithoutTracker((uint64_t)(value2), (uint64_t)(argument3), (uint64_t)(1));
  }
  return;
}
}   // namespace ns_hkVariantDataUtil_finishObjectWithoutTracker

// @f4 0x141932b10
namespace ns_hkVariantDataUtil_newArray_hkTypeInfoRegistry_hkClass_void_int_int {
class hkClass
{
public:
    const char* getName() const;
    int getObjectSize() const;
};

class hkTypeInfo
{
public:
    char pad00[0x10];
    void* m_finishLoadedObjectFunction;     // 0x10
};

class hkTypeInfoRegistry
{
public:
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3();
    virtual void Slot4(); virtual void Slot5(); virtual void Slot6(); virtual void Slot7();
    virtual const hkTypeInfo* getTypeInfo(const char* name) const;
};

void hkString_memSet(void* dst, int value, int size);
void hkTypeInfo_finishLoadedObjectWithoutTracker(const hkTypeInfo* info, void* object, int finishFlag);

struct hkVariantDataUtil
{
    static void newArray(const hkTypeInfoRegistry* infoReg, const hkClass& cls, void* array, int size, int stride);
};

// src: PC_PDB_2019 0x141932b10
void hkVariantDataUtil::newArray(const hkTypeInfoRegistry* infoReg, const hkClass& cls, void* array, int size, int stride)
{
    const hkTypeInfo* typeInfo = infoReg->getTypeInfo(cls.getName());
    if (typeInfo)
    {
        char* p = (char*)array;
        for (int i = 0; i < size; i++)
        {
            hkString_memSet(p, 0, cls.getObjectSize());
            if (typeInfo->m_finishLoadedObjectFunction)
                hkTypeInfo_finishLoadedObjectWithoutTracker(typeInfo, p, 1);
            p += stride;
        }
    }
}
}   // namespace ns_hkVariantDataUtil_newArray_hkTypeInfoRegistry_hkClass_void_int_int

// @f4 0x141932ca0
namespace ns_hkVariantDataUtil_finishObjectArray {
class hkTypeInfo
{
public:
    void finishLoadedObjectWithoutTracker(void* obj, int finishFlag) const;

    char pad00[0x10];
    void* m_finishLoadedObjectFunction;     // 0x10
};

class hkClass
{
public:
    const char* getName() const;
};

class hkTypeInfoRegistry
{
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Unknown20();
    virtual void Unknown28();
    virtual void Unknown30();
    virtual void Unknown38();
    virtual const hkTypeInfo* getTypeInfo(const char* name) const;     // 0x40
};

struct hkVariantDataUtil
{
    // src: PC_PDB_2019 0x141932ca0
    static void finishObjectArray(const hkTypeInfoRegistry* infoReg, const hkClass& cls, void* array, int size, int stride);
};

void hkVariantDataUtil::finishObjectArray(const hkTypeInfoRegistry* infoReg, const hkClass& cls, void* array, int size, int stride)
{
    const hkTypeInfo* info = infoReg->getTypeInfo(cls.getName());
    if (info && info->m_finishLoadedObjectFunction && 0 < size)
    {
        for (int i = 0; i < size; i++)
        {
            info->finishLoadedObjectWithoutTracker(array, 1);
            array = (char*)array + stride;
        }
    }
}
}   // namespace ns_hkVariantDataUtil_finishObjectArray

// @f4 0x141932d30
namespace ns_hkVariantDataUtil_deleteArray_hkTypeInfoRegistry_hkClass_void_int_int {
class hkTypeInfo
{
public:
    void cleanupLoadedObject(void* obj) const;

    char pad00[0x10];
    void* m_cleanupFunction;        // 0x10
};

class hkClass
{
public:
    const char* getName() const;
};

class hkTypeInfoRegistry
{
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Unknown20();
    virtual void Unknown28();
    virtual void Unknown30();
    virtual void Unknown38();
    virtual const hkTypeInfo* finishLoadedObjectInfo(const char* name) const;     // 0x40
};

struct hkVariantDataUtil
{
    // src: PC_PDB_2019 0x141932d30
    static void deleteArray(const hkTypeInfoRegistry* infoReg, const hkClass& cls, void* array, int size, int stride);
};

void hkVariantDataUtil::deleteArray(const hkTypeInfoRegistry* infoReg, const hkClass& cls, void* array, int size, int stride)
{
    const hkTypeInfo* info = infoReg->finishLoadedObjectInfo(cls.getName());
    if (info && info->m_cleanupFunction && 0 < size)
    {
        for (int i = 0; i < size; i++)
        {
            info->cleanupLoadedObject(array);
            array = (char*)array + stride;
        }
    }
}
}   // namespace ns_hkVariantDataUtil_deleteArray_hkTypeInfoRegistry_hkClass_void_int_int

// @f4 0x141932dc0
namespace ns_hkVariantDataUtil_deleteArray_hkTypeInfoRegistry_hkClassMember_Type_hkClass_void_int_int {
// src: PC_PDB_2019 0x141932dc0

class hkTypeInfoRegistry;
class hkClass;

class hkClassMember {
public:
    enum Type {
        TYPE_VOID = 0,
        TYPE_BOOL = 1,
        TYPE_CHAR = 2,
        TYPE_INT8 = 3,
        TYPE_UINT8 = 4,
        TYPE_INT16 = 5,
        TYPE_UINT16 = 6,
        TYPE_INT32 = 7,
        TYPE_UINT32 = 8,
        TYPE_INT64 = 9,
        TYPE_UINT64 = 10,
        TYPE_REAL = 11,
        TYPE_VECTOR4 = 12,
        TYPE_QUATERNION = 13,
        TYPE_MATRIX3 = 14,
        TYPE_ROTATION = 15,
        TYPE_QSTRANSFORM = 16,
        TYPE_MATRIX4 = 17,
        TYPE_TRANSFORM = 18,
        TYPE_ZERO = 19,
        TYPE_POINTER = 20,
        TYPE_FUNCTIONPOINTER = 21,
        TYPE_ARRAY = 22,
        TYPE_INPLACEARRAY = 23,
        TYPE_ENUM = 24,
        TYPE_STRUCT = 25,
        TYPE_SIMPLEARRAY = 26,
        TYPE_HOMOGENEOUSARRAY = 27,
        TYPE_VARIANT = 28,
        TYPE_CSTRING = 29,
        TYPE_ULONG = 30,
        TYPE_FLAGS = 31,
        TYPE_HALF = 32,
        TYPE_STRINGPTR = 33,
        TYPE_RELARRAY = 34,
        TYPE_MAX = 35
    };
};

class hkStringPtr {
public:
    ~hkStringPtr();
};

class hkVariantDataUtil {
public:
    static void deleteArray(hkTypeInfoRegistry const* infoReg, hkClass const& cls, void* array, int size, int stride);
    static void deleteArray(hkTypeInfoRegistry const* infoReg, hkClassMember::Type type, hkClass const* cls, void* array, int size, int stride);
};

void hkVariantDataUtil::deleteArray(hkTypeInfoRegistry const* infoReg, hkClassMember::Type type, hkClass const* cls, void* array, int size, int stride)
{
    switch (type)
    {
    case hkClassMember::TYPE_STRUCT:
        deleteArray(infoReg, *cls, array, size, stride);
        break;

    case hkClassMember::TYPE_STRINGPTR:
    {
        char* cur = (char*)array;
        for (int i = 0; i < size; ++i)
        {
            ((hkStringPtr*)cur)->~hkStringPtr();
            cur += stride;
        }
        break;
    }

    default:
        break;
    }
}
}   // namespace ns_hkVariantDataUtil_deleteArray_hkTypeInfoRegistry_hkClassMember_Type_hkClass_void_int_int

// @f4 0x141932e40
namespace ns_hkVariantDataUtil_clearArray {
struct PendingState {
    uint32_t* data;
    uint32_t count;
};

int hkVariantDataUtil_calcElementSize(uint32_t count, void* ptr);
void hkVariantDataUtil_deleteArray(void* target, uint32_t count, void* ptr, uint32_t* data, uint32_t count2, int result);

void hkVariantDataUtil_clearArray(void* target, PendingState* state, uint32_t count, void* ptr)
{
    if (state->count != 0)
    {
        int result = hkVariantDataUtil_calcElementSize(count, ptr);
        hkVariantDataUtil_deleteArray(target, count, ptr, state->data, state->count, result);
        state->count = 0;
    }
}
}   // namespace ns_hkVariantDataUtil_clearArray

// @f4 0x141932eb0
namespace ns_hkVariantDataUtil_setArraySize {
class hkMemoryAllocator;

struct hkContainerHeapAllocator
{
    // hkContainerHeapAllocator::s_alloc
    static hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
};

struct hkResult
{
    hkResult() {}

    int m_enum;
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int elemSize);
};

template<typename T, typename Allocator>
class hkArray
{
public:
    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    T* begin() { return m_data; }
    void setSizeUnchecked(int n) { m_size = n; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkClass;
class hkTypeInfoRegistry;

class hkClassMember
{
public:
    enum Type
    {
    };
};

class hkVariantDataUtil
{
public:
    static int calcElementSize(hkClassMember::Type type, const hkClass* cls);
    static void newArray(const hkTypeInfoRegistry* infoReg, hkClassMember::Type type, const hkClass* cls, void* array, int size, int stride);
    static void deleteArray(const hkTypeInfoRegistry* infoReg, hkClassMember::Type type, const hkClass* cls, void* array, int size, int stride);
    static void* setArraySize(const hkTypeInfoRegistry* infoReg, void* arrayIn, hkClassMember::Type type, const hkClass* cls, int size);
};

// Resizes a reflected hkArray of the given member type: destroys the dropped elements or constructs the new ones.
// Returns the data pointer.
// src: PC_PDB_2019 0x141932eb0
void* hkVariantDataUtil::setArraySize(const hkTypeInfoRegistry* infoReg, void* arrayIn, hkClassMember::Type type, const hkClass* cls, int size)
{
    hkArray<char, hkContainerHeapAllocator>& array = *static_cast<hkArray<char, hkContainerHeapAllocator>*>(arrayIn);
    const int oldSize = array.getSize();
    if (oldSize == size)
        return array.begin();

    const int eleSize = calcElementSize(type, cls);
    if (size < array.getSize())
    {
        deleteArray(infoReg, type, cls, array.begin() + eleSize * size, oldSize - size, eleSize);
    }
    else
    {
        if (array.getCapacity() < size)
            hkArrayUtil::_reserve(hkContainerHeapAllocator::hkContainerHeapAllocator_s_alloc, &array, size, eleSize);
        newArray(infoReg, type, cls, array.begin() + eleSize * oldSize, size - oldSize, eleSize);
    }
    array.setSizeUnchecked(size);
    return array.begin();
}
}   // namespace ns_hkVariantDataUtil_setArraySize

// @f4 0x141932fa0
namespace ns_hkVariantDataUtil_getArraySize {
// src: PC_PDB_2019 0x141932fa0  static int hkVariantDataUtil::getArraySize(void* arrayIn)
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    int hkVariantDataUtil_getArraySize() const;
};

int hkArrayBase::hkVariantDataUtil_getArraySize() const
{
    return size;
}
}   // namespace ns_hkVariantDataUtil_getArraySize

// @f4 0x141932fb0
namespace ns_hkVariantDataUtil_reserveArray {
// addr: 0x141932fb0
// src: reasoned

struct hkResult
{
    int m_enum;
    hkResult();
};

extern uint8_t hkContainerHeapAllocator_s_alloc;

int hkVariantDataUtil_calcElementSize(int type, const void* klass);
hkResult hkArrayUtil_reserve(uint8_t& alloc, void* array, int numElem, int sizeElem);

void* hkVariantDataUtil_reserveArray(void* array, int type, const void* klass, int numElem)
{
    int elemSize = hkVariantDataUtil_calcElementSize(type, klass);
    hkArrayUtil_reserve(hkContainerHeapAllocator_s_alloc, array, numElem, elemSize);
    return *(void**)array;
}
}   // namespace ns_hkVariantDataUtil_reserveArray
