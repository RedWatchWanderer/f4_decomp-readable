// Functions of bspathfinding/BSNavmeshVertex in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include <intrin.h>

// @f4 0x14255afc0
struct FloatWriter {
    virtual void Finish();
    virtual void WriteFloat(float value);
};

struct Vector3 {
    float x;
    float y;
    float z;
    void BSNavmeshVertex_Write(FloatWriter* writer) const;
};

void Vector3::BSNavmeshVertex_Write(FloatWriter* writer) const
{
    writer->WriteFloat(x);
    writer->WriteFloat(y);
    return writer->WriteFloat(z);
}

// @f4 0x14255b010
struct Stream {
    virtual void Unused0();
    virtual void Transfer(void* value);
};

// Hands each of the record's three 32-bit values to the stream's second virtual function in turn.
void BSNavmeshVertex_Read(uint32_t* values, Stream* stream)
{
    stream->Transfer(values);
    stream->Transfer(values + 1);
    stream->Transfer(values + 2);
}
