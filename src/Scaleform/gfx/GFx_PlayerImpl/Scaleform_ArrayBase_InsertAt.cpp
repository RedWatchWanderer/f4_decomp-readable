#include <stddef.h>
#include <stdint.h>
#include "shared/RefCountedObject.h"

// The block move from the C runtime; declared here so it binds to this image.
extern "C" void* memmove(void* dst, const void* src, size_t count);

// Placement new, without pulling in the CRT headers that declare the
// import-library memmove.  src: standard
inline void* operator new(size_t, void* apWhere) throw()
{
    return apWhere;
}

inline void operator delete(void*, void*) throw()
{
}


// A pointer that adds a reference when copied.  src: reasoned name
struct RefPointer {
    RefCountedObject* object;  // +0x00

    RefPointer()
        : object(0)
    {
    }

    RefPointer(const RefPointer& aOther)
    {
        if (aOther.object)
            ++aOther.object->refCount;
        object = aOther.object;
    }
};

// One stored record.  src: reasoned name
struct LevelInfo {
    uint32_t Level;        // +0x00
    RefPointer pSprite;  // +0x08
};

// The dynamic array the records live in.  src: reasoned name
struct ElementArray {
    LevelInfo* Data_Data;   // +0x00
    size_t Data_Size;      // +0x08
    size_t Data_Policy;  // +0x10
};

// Grows or shrinks the array block.  src: reasoned name
extern "C" void Scaleform_ArrayDataBase_ResizeNoConstruct_LevelInfo(ElementArray* self, ElementArray* context, size_t newSize);

// Inserts a record before the given index, shifting the rest up by one.
// src: reasoned name
void Scaleform_ArrayBase_ArrayData_LevelInfo_InsertAt(ElementArray* self, size_t index, const LevelInfo* val)
{
    size_t oldSize = self->Data_Size;
    size_t newSize = oldSize + 1;
    Scaleform_ArrayDataBase_ResizeNoConstruct_LevelInfo(self, self, newSize);
    if (newSize > oldSize)
    {
        LevelInfo* item = self->Data_Data + oldSize;
        size_t count = newSize - oldSize;
        while (count != 0)
        {
            new (item) LevelInfo;
            ++item;
            --count;
        }
    }
    if (index < self->Data_Size - 1)
        memmove(&self->Data_Data[index + 1], &self->Data_Data[index], (self->Data_Size - index - 1) * sizeof(LevelInfo));
    new (&self->Data_Data[index]) LevelInfo(*val);
}
