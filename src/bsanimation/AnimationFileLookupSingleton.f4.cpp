// Functions of bsanimation/AnimationFileLookupSingleton in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <new>
#include <intrin.h>

// @f4 0x1416e9600
namespace ns_BSTArray_BSFixedString_BSTArrayHeapAllocator_ConstructItems_char_AnimationFileLookupSingleton {
class BSFixedString
{
public:
    const char* data;

    BSFixedString(const char* text);
};

struct FixedStringArray
{
    BSFixedString* data;
    uint32_t capacity;
    uint32_t unk0C;
    uint32_t size;

    void BSTArray_BSFixedString_BSTArrayHeapAllocator_ConstructItems_char(uint32_t index, uint32_t count, const char* value);
};

void FixedStringArray::BSTArray_BSFixedString_BSTArrayHeapAllocator_ConstructItems_char(uint32_t index, uint32_t count, const char* value)
{
    BSFixedString* item = data + index;
    for (uint32_t i = 0; i < count; ++i)
    {
        new (item) BSFixedString(value);
        ++item;
    }
}
}   // namespace ns_BSTArray_BSFixedString_BSTArrayHeapAllocator_ConstructItems_char_AnimationFileLookupSingleton

// @f4 0x1416e9650
namespace ns_BSResource_EntryDBBase_DirectoryForEachStream_u_int_lambda_4e87f40f {

struct RefCountedEntry
{
    virtual void DeleteThis(uint32_t flags);

    uint32_t unk08;
    long refCount;  // upper 20 bits count references

    void DecRef()
    {
        long oldValue = refCount;
        long expected;
        long newValue;
        do {
            expected = oldValue;
            newValue = expected - 0x1000;
            oldValue = _InterlockedCompareExchange(&refCount, newValue, expected);
        } while (oldValue != expected);
        if ((newValue & 0xFFFFF000) == 0) {
            DeleteThis(1);
        }
    }
};

struct EntryPtr
{
    RefCountedEntry* ptr;

    EntryPtr() : ptr(0) {}
    ~EntryPtr()
    {
        if (ptr) {
            ptr->DecRef();
        }
    }
};

struct QueryRange
{
    uint32_t begin;
    uint32_t end;
};

QueryRange* BSResource_FileID_ctor_u_int_u_int(QueryRange* range, uint32_t begin, uint32_t end);

struct QueryKey
{
    QueryRange range;
    uint32_t type;

    QueryKey()
    {
        range.begin = 0;
        range.end = 0;
        type = 0;
    }

    explicit QueryKey(uint32_t a_type)
    {
        BSResource_FileID_ctor_u_int_u_int(&range, 0, 0);
        type = a_type;
    }
};

struct QueryData;

struct Query;
Query* BSResource_SDirectory2_GetReader(Query* query);
void BSResource_SDirectory2_HandlePolicy_ReleaseReader(QueryData* data);

struct Query
{
    QueryData* data;

    Query() { BSResource_SDirectory2_GetReader(this); }
    ~Query() { BSResource_SDirectory2_HandlePolicy_ReleaseReader(data); }
};


void BSResource_SDirectory2_Goto(QueryData* data, QueryKey* filter);
bool BSResource_SDirectory2_Next_BSResourceArchive2(QueryData* data, QueryKey* key, EntryPtr* entry);
void lambda_4e87f40f_operator_call(void* target, QueryKey* key, EntryPtr* entry);

uint32_t BSResource_EntryDBBase_DirectoryForEachStream_u_int_lambda_4e87f40f(void* self, uint32_t type, void* target)
{
    QueryKey key;
    EntryPtr entry;
    Query query;
    uint32_t none = 1;
    QueryKey filter(type);
    BSResource_SDirectory2_Goto(query.data, &filter);

    while (BSResource_SDirectory2_Next_BSResourceArchive2(query.data, &key, &entry) && key.type == type) {
        lambda_4e87f40f_operator_call(target, &key, &entry);
        none = 0;
    }
    return none;
}

}   // namespace ns_BSResource_EntryDBBase_DirectoryForEachStream_u_int_lambda_4e87f40f
