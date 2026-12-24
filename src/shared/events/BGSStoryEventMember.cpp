// Functions of shared/events/BGSStoryEventMember in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include <new>

// @f4 0x1407ee2a0
namespace ns_BGSStoryEventMember_ctor {
struct SourceBuffer;

// A handle to an attached source, initialised empty.
struct SourceAttachment
{
    void* data;
    int32_t state;

    SourceAttachment() : data(0), state(0) {}
};

void BSStringT_char_1_DynamicMemoryManagementPol_Set(SourceAttachment* attachment, SourceBuffer* source, int32_t flags);

// A tagged entry holding an id, a signed 16-bit code read from two bytes, and an attached source.
struct CodedEntry
{
    int32_t id;
    int32_t code;
    SourceAttachment attachment;

    CodedEntry(int32_t entryId, SourceBuffer* source, const int8_t* codeBytes);
    CodedEntry* BGSStoryEventMember_ctor(int32_t entryId, SourceBuffer* source, const int8_t* codeBytes);
};

CodedEntry::CodedEntry(int32_t entryId, SourceBuffer* source, const int8_t* codeBytes)
    : id(entryId)
{
    code = (codeBytes[1] << 8) + codeBytes[0];
    BSStringT_char_1_DynamicMemoryManagementPol_Set(&attachment, source, 0);
}

CodedEntry* CodedEntry::BGSStoryEventMember_ctor(int32_t entryId, SourceBuffer* source, const int8_t* codeBytes)
{
    this->CodedEntry::CodedEntry(entryId, source, codeBytes);
    return this;
}
}   // namespace ns_BGSStoryEventMember_ctor

// @f4 0x1407ee2f0
namespace ns_BGSStoryEventMember_QName {
extern const char str_empty[]; // ""

// Reasoned: the name at 0x8, or "".
struct BGSStoryEventMember_QName_Object
{
    const char* BGSStoryEventMember_QName() const;

    uint8_t     unk00[0x8];
    const char* name; // 0x8
};

const char* BGSStoryEventMember_QName_Object::BGSStoryEventMember_QName() const
{
    return name ? name : str_empty;
}
}   // namespace ns_BGSStoryEventMember_QName

// @f4 0x1407ee310
namespace ns_BGSStoryEventMember_ConvertStringIDToUniqueID {
struct Object;

struct Object
{
	signed char u0;
	signed char u1;
};

unsigned int BGSStoryEventMember_ConvertStringIDToUniqueID(Object* apThis)
{

	return (apThis->u1 << 8) + apThis->u0;
}
}   // namespace ns_BGSStoryEventMember_ConvertStringIDToUniqueID
