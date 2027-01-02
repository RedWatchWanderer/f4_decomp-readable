// Functions of bspathfinding/BSNavmeshCoverEdge in the original source (src: PDB 1.10.155).
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>
#include "BSIntrusiveRefCounted.h"
#include "types/BSNavmeshCoverEdge.h"
#include "NiPoint3.h"

// @f4 0x1424f9d70  bspathfinding/BSNavmeshCoverEdge.cpp:52
struct Pair
{
    uint16_t low;
    uint16_t high;
    uint32_t uiData;
    Pair() : low(0), high(0), uiData(0) {}
    Pair(uint16_t l, uint16_t h) : low(l), high(h), uiData(0) {}
};

Pair* BSNavmeshCoverEdge_ctor(Pair* self, uint16_t ausLeftVertex, uint16_t ausRightVertex)
{
    uint16_t* w = &self->low;
    self->uiData = 0;
    w[0] = ausLeftVertex;
    w[1] = ausRightVertex;
    return self;
}

// @f4 0x1424f9e70  bspathfinding/BSNavmeshCoverEdge.cpp:156
extern volatile const float real_477fff00;

// src: reasoned - scales input by real_477fff00 and truncates to int64
long long BSNavmeshCoverEdge_GetVertexPositionIndex(float afPosition)
{
    return (long long)(afPosition * real_477fff00);
}

// @f4 0x1424f9e90  bspathfinding/BSNavmeshCoverEdge.cpp:164
// BSNavmeshCoverEdge::Write  // src: PDB 1.10.155

struct BSPathingStreamWrite;

struct BSPathingStreamWriteVTable
{
    void* unusedSlots[4];
    void (*doWrite5)(BSPathingStreamWrite*, unsigned int);
    void* unusedSlot5;
    void (*DoWrite)(BSPathingStreamWrite*, unsigned short);
};

struct BSPathingStreamWrite
{
    BSPathingStreamWriteVTable* vtable;
};


void BSNavmeshCoverEdge_Write(BSNavmeshCoverEdge* edge, BSPathingStreamWrite* arStream)
{
    arStream->vtable->DoWrite(arStream, edge->usVertexArray[0]);
    arStream->vtable->DoWrite(arStream, edge->usVertexArray[1]);
    arStream->vtable->doWrite5(arStream, edge->uiData);
}

// @f4 0x1424f9ee0  bspathfinding/BSNavmeshCoverEdge.cpp:177
struct BSNavmeshCoverEdge_Read_VTable {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void (*unk20)(void* self, void* dst);
    void* unk28;
    void (*DoRead)(void* self, void* dst);
};

struct BSNavmeshCoverEdge_Read_Object {
    BSNavmeshCoverEdge_Read_VTable* vtable;
};

extern "C" void BSNavmeshCoverEdge_Read(void* dst, BSNavmeshCoverEdge_Read_Object* arStream)
{
    BSNavmeshCoverEdge_Read_VTable* vt = arStream->vtable;
    vt->DoRead(arStream, dst);
    vt = arStream->vtable;
    vt->DoRead(arStream, static_cast<uint8_t*>(dst) + 2);
    vt = arStream->vtable;
    vt->unk20(arStream, static_cast<uint8_t*>(dst) + 4);
}

// @f4 0x1424f9f30  bspathfinding/BSNavmeshCoverEdge.cpp:60
namespace ns_BSNavmeshCoverEdge_SetHeight {
extern uint32_t BSNavmeshCoverEdgeBase_HEIGHT_MASK;  // the field's mask
extern uint32_t BSNavmeshCoverEdgeBase_HEIGHT_MASK_uiPosition;  // the field's position
extern uint32_t BSNavmeshCoverEdgeBase_HEIGHT_MASK_uiGranularity;  // the shift applied to the value first

// Stores a value into the bit field of the 32-bit word at offset 4 that the globals BSNavmeshCoverEdgeBase_HEIGHT_MASK/cc/d0 describe.
void BSNavmeshCoverEdge_SetHeight(uint32_t* object, uint32_t auiHeight)
{
    reinterpret_cast<BSNavmeshCoverEdge*>(object)->uiData = (reinterpret_cast<BSNavmeshCoverEdge*>(object)->uiData & ~BSNavmeshCoverEdgeBase_HEIGHT_MASK) | ((auiHeight >> BSNavmeshCoverEdgeBase_HEIGHT_MASK_uiGranularity) << BSNavmeshCoverEdgeBase_HEIGHT_MASK_uiPosition);
}
}   // namespace ns_BSNavmeshCoverEdge_SetHeight

// @f4 0x1424f9f60  bspathfinding/BSNavmeshCoverEdge.cpp:72
namespace ns_BSNavmeshCoverEdge_SetConnectionData {
extern uint32_t BSNavmeshCoverEdgeBase_CONTINUOUS_MASK;
extern uint32_t BSNavmeshCoverEdgeBase_CONTINUOUS_MASK_0_uiPosition;
extern uint32_t BSNavmeshCoverEdgeBase_CONTINUOUS_MASK_1_uiMask;
extern uint32_t BSNavmeshCoverEdgeBase_CONTINUOUS_MASK_1_uiPosition;
extern uint32_t BSNavmeshCoverEdgeBase_CONNECTED_MASK;
extern uint32_t BSNavmeshCoverEdgeBase_CONNECTED_MASK_0_uiPosition;
extern uint32_t BSNavmeshCoverEdgeBase_CONNECTED_MASK_0_uiGranularity;
extern uint32_t BSNavmeshCoverEdgeBase_CONNECTED_MASK_1_uiMask;
extern uint32_t BSNavmeshCoverEdgeBase_CONNECTED_MASK_1_uiPosition;
extern uint32_t BSNavmeshCoverEdgeBase_CONNECTED_MASK_1_uiGranularity;
extern uint32_t BSNavmeshCoverEdgeBase_CONNECTED_START_MASK;
extern uint32_t BSNavmeshCoverEdgeBase_CONNECTED_START_MASK_uiPosition;

class BSNavmeshCoverEdge {
protected:
    uint16_t usVertexArray[2];
    uint32_t uiData;

    void SetConnectionData(bool abContinuousLeft, bool abContinuousRight, unsigned int auiConnectedHeightLeft, unsigned int auiConnectedHeightRight, bool abConnectedStart);
};

// src: PC_PDB_2019 0x1424f9f60
void BSNavmeshCoverEdge::SetConnectionData(bool abContinuousLeft, bool abContinuousRight, unsigned int auiConnectedHeightLeft, unsigned int auiConnectedHeightRight, bool abConnectedStart)
{
    uint32_t& ruiData = uiData;
    unsigned int uiLeftHeight = (auiConnectedHeightLeft == 16) ? 1 : (auiConnectedHeightLeft >> BSNavmeshCoverEdgeBase_CONNECTED_MASK_0_uiGranularity);
    unsigned int uiconnectedHeightRight = (auiConnectedHeightRight == 16) ? 1 : (auiConnectedHeightRight >> BSNavmeshCoverEdgeBase_CONNECTED_MASK_1_uiGranularity);

    ruiData = (ruiData & ~BSNavmeshCoverEdgeBase_CONTINUOUS_MASK) | (static_cast<unsigned int>(abContinuousLeft) << BSNavmeshCoverEdgeBase_CONTINUOUS_MASK_0_uiPosition);
    ruiData = (ruiData & ~BSNavmeshCoverEdgeBase_CONTINUOUS_MASK_1_uiMask) | (static_cast<unsigned int>(abContinuousRight) << BSNavmeshCoverEdgeBase_CONTINUOUS_MASK_1_uiPosition);
    ruiData = (ruiData & ~BSNavmeshCoverEdgeBase_CONNECTED_MASK) | (uiLeftHeight << BSNavmeshCoverEdgeBase_CONNECTED_MASK_0_uiPosition);
    ruiData = (ruiData & ~BSNavmeshCoverEdgeBase_CONNECTED_MASK_1_uiMask) | (uiconnectedHeightRight << BSNavmeshCoverEdgeBase_CONNECTED_MASK_1_uiPosition);
    ruiData = (ruiData & ~BSNavmeshCoverEdgeBase_CONNECTED_START_MASK) | (static_cast<unsigned int>(abConnectedStart) << BSNavmeshCoverEdgeBase_CONNECTED_START_MASK_uiPosition);
}
}   // namespace ns_BSNavmeshCoverEdge_SetConnectionData

// @f4 0x1424fa040  bspathfinding/BSNavmeshCoverEdge.cpp:87
extern uint32_t BSNavmeshCoverEdgeBase_LOS_MASK;
extern uint32_t BSNavmeshCoverEdgeBase_LOS_MASK_0_uiPosition;
extern uint32_t BSNavmeshCoverEdgeBase_LOS_MASK_0_uiGranularity;
extern uint32_t BSNavmeshCoverEdgeBase_LOS_MASK_1_uiMask;
extern uint32_t BSNavmeshCoverEdgeBase_LOS_MASK_1_uiPosition;
extern uint32_t BSNavmeshCoverEdgeBase_LOS_MASK_1_uiGranularity;

struct PackedRange {
    uint32_t usVertexArray;
    uint32_t uiData;
};

void BSNavmeshCoverEdge_SetLOSDistance(PackedRange* self, float afLOSDistanceLeft, float afLOSDistanceRight)
{
    int64_t highRaw = (int64_t)afLOSDistanceRight;
    uint32_t uioffset = (1u << BSNavmeshCoverEdgeBase_LOS_MASK_0_uiGranularity) - 1;
    int64_t lowRaw = (int64_t)afLOSDistanceLeft;
    uint32_t uilosDistanceRight = (uint32_t)(highRaw + uioffset) >> BSNavmeshCoverEdgeBase_LOS_MASK_1_uiGranularity;
    uint32_t lowPacked = (uint32_t)(lowRaw + uioffset) >> BSNavmeshCoverEdgeBase_LOS_MASK_0_uiGranularity;
    uint32_t merged = (self->uiData & ~BSNavmeshCoverEdgeBase_LOS_MASK) | (lowPacked << BSNavmeshCoverEdgeBase_LOS_MASK_0_uiPosition);
    self->uiData = merged;
    self->uiData = (merged & ~BSNavmeshCoverEdgeBase_LOS_MASK_1_uiMask) | (uilosDistanceRight << BSNavmeshCoverEdgeBase_LOS_MASK_1_uiPosition);
}

// @f4 0x1424fa0c0  bspathfinding/BSNavmeshCoverEdge.cpp:100
namespace ns_BSNavmeshCoverEdge_SetExtendEdge {
// Layout of the packed fields in BSNavmeshCoverEdge::uiData: a mask and a shift per field.
struct BSNavmeshCoverEdgeField {
    unsigned int uiMask;
    unsigned int uiShift;
};

extern BSNavmeshCoverEdgeField BSNavmeshCoverEdgeBase_EXTEND_EDGE_MASK[];  // cover edge data fields

// src: PC_PDB_2019 (class and member names, layout)
class BSNavmeshCoverEdge {
public:
    enum Field { FIELD_EXTEND_LEFT = 0, FIELD_EXTEND_RIGHT = 2 };

    void SetExtendEdge(bool abExtendLeft, bool abExtendRight);

    void SetField(Field aeField, unsigned int auiValue)
    {
        const BSNavmeshCoverEdgeField& field = BSNavmeshCoverEdgeBase_EXTEND_EDGE_MASK[aeField];
        uiData = (uiData & ~field.uiMask) | (auiValue << field.uiShift);
    }

    unsigned short usVertexArray[2];  // 00
    unsigned int uiData;              // 04
};

// src: PC_PDB_2019 0x1424fa0c0
void BSNavmeshCoverEdge::SetExtendEdge(bool abExtendLeft, bool abExtendRight)
{
    SetField(FIELD_EXTEND_LEFT, abExtendLeft);
    SetField(FIELD_EXTEND_RIGHT, abExtendRight);
}
}   // namespace ns_BSNavmeshCoverEdge_SetExtendEdge

// @f4 0x1424fa110  bspathfinding/BSNavmeshCoverEdge.cpp:109
// The bit-field description: which bits the caller owns and where the value goes.
struct DataMask {
    uint32_t uiMask;
    uint32_t uiPosition;
};

// A record whose data word is updated inside a bit field.
struct MaskedData {
    uint16_t unk00;
    uint16_t unk02;
    uint32_t uiData;
};

// Clear the caller's bits of the data word and store the shifted value there.
void BSNavmeshCoverEdge_SetData(MaskedData* self, uint32_t auiData, const DataMask* arBitMask)
{
    self->uiData = (self->uiData & ~arBitMask->uiMask) | (auiData << arBitMask->uiPosition);
}

// @f4 0x1424fa130  bspathfinding/BSNavmeshCoverEdge.cpp:197
namespace ns_BSNavmeshCoverUtilities_FindConnectedCoverEdge {
// src: PC_PDB_2019 0x1424fa130 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, member, method, parameter and layout names of the stand-in types)


// src: PDB 1.10.155 (static members, the size, 0x1)
class BSNavmeshCoverEdgeBase
{
public:
    struct BitMask
    {
        BitMask(unsigned int, unsigned int, unsigned int);

        unsigned int uiMask;
        unsigned int uiPosition;
        unsigned int uiGranularity;
        unsigned int uiShift;
    };

    static const BitMask HEIGHT_MASK;
    static const BitMask CONTINUOUS_MASK[2];
    static const BitMask CONNECTED_MASK[2];
    static const BitMask CONNECTED_START_MASK;
    static const BitMask LOS_MASK[2];
    static const BitMask EXTEND_EDGE_MASK[2];
    static const unsigned char HEIGHT_MIN;
    static const unsigned char HEIGHT_MAX;
    static const unsigned int HEIGHT_GRANULARITY;
    static const float HEIGHT_GRANULARITY_INVERSE;
    static const float MIN_WIDTH;
    static const unsigned int CONNECTED_LEDGE_COVER_HEIGHT;
    static const unsigned char CONNECTED_HEIGHT_MAX;
    static const unsigned char LEDGE_COVER_HEIGHT;
    static const float VERTEX_POSITION_MULT;
};

// .data globals with no name in the shared map, read through their addresses: BSNavmeshCoverEdgeBase::CONNECTED_MASK
// and BSNavmeshCoverEdgeBase::CONNECTED_START_MASK (src: PDB 1.10.155)
extern const BSNavmeshCoverEdgeBase::BitMask BSNavmeshCoverEdgeBase_CONNECTED_MASK[2];
extern const BSNavmeshCoverEdgeBase::BitMask BSNavmeshCoverEdgeBase_CONNECTED_START_MASK;

// src: PDB 1.10.155 (base, the constructors with their parameter names, members at their offsets, the size, 0x8,
// the data accessors with their parameter names)
class BSNavmeshCoverEdge : public BSNavmeshCoverEdgeBase
{
public:
    BSNavmeshCoverEdge(unsigned short ausLeftVertex, unsigned short ausRightVertex);
    BSNavmeshCoverEdge();

    bool QConnected(unsigned int auiDirection) const { return QDataShifted(BSNavmeshCoverEdgeBase_CONNECTED_MASK[auiDirection]) != 0; }
    unsigned int QConnectedStart() const { return QData(BSNavmeshCoverEdgeBase_CONNECTED_START_MASK); }

protected:
    unsigned int QData(const BitMask& arBitMask) const { return uiData & arBitMask.uiMask; }
    unsigned int QDataShifted(const BitMask& arBitMask) const { return (uiData & arBitMask.uiMask) >> arBitMask.uiShift; }

public:
    unsigned short usVertexArray[2];
    unsigned int uiData;
};

// src: PDB 1.10.155 (base, the destructor, the constructor, virtual slot 1, parameter names, the size, 0x208;
// the members are one gap named by their offset)
class BSNavmesh : public BSIntrusiveRefCounted
{
public:
    BSNavmesh();

    virtual ~BSNavmesh();
    virtual unsigned int QNavmeshID() const = 0;

    unsigned short QCoverEdgeCount() const;
    const BSNavmeshCoverEdge& QCoverEdge(unsigned short ausCoverEdgeIndex) const;

    unsigned char unknown010[0x1f8];
};

namespace BSNavmeshCoverUtilities
{

// src: PC_PDB_2019 0x1424fa130
unsigned short FindConnectedCoverEdge(const BSNavmesh* apNavmesh, unsigned short ausCoverEdgeIndex, unsigned int auiDirection)
{
    unsigned short usRetIndex = 0xffff;
    const BSNavmeshCoverEdge& coverEdge = apNavmesh->QCoverEdge(ausCoverEdgeIndex);  // Q14: the cover edge reference, kept for the bytes (the PDB lists no such local; QCoverEdge written out at each use the target DIFFERS)
    if (coverEdge.QConnected(auiDirection))
    {
        if (auiDirection == 0)
        {
            if (coverEdge.QConnectedStart() != 0)
            {
                unsigned short uscoverEdgeCount = apNavmesh->QCoverEdgeCount();  // Q14: the edge count read once, kept for the bytes (the PDB lists no such local; QCoverEdgeCount written out in the two places the target DIFFERS)
                usRetIndex = uscoverEdgeCount - 1;
                for (unsigned short usIndex = ausCoverEdgeIndex + 1; usIndex < uscoverEdgeCount; ++usIndex)
                {
                    if (apNavmesh->QCoverEdge(usIndex).QConnectedStart() != 0)
                    {
                        usRetIndex = usIndex - 1;
                        break;
                    }
                }
            }
            else
            {
                usRetIndex = ausCoverEdgeIndex - 1;
            }
        }
        else
        {
            unsigned short usIndex = ausCoverEdgeIndex + 1;
            if (usIndex < apNavmesh->QCoverEdgeCount() && apNavmesh->QCoverEdge(usIndex).QConnectedStart() == 0)
            {
                usRetIndex = usIndex;
            }
            else
            {
                usIndex = ausCoverEdgeIndex - 1;
                while (apNavmesh->QCoverEdge(usIndex).QConnectedStart() == 0)
                {
                    --usIndex;
                }
                usRetIndex = usIndex;
            }
        }
    }
    return usRetIndex;
}

}
}   // namespace ns_BSNavmeshCoverUtilities_FindConnectedCoverEdge

// @f4 0x1424fa250  bspathfinding/BSNavmeshCoverEdge.cpp:251
namespace ns_BSNavmeshCoverUtilities_FindConnectedEdges {

class BSNavmesh
{
public:
    const BSNavmeshCoverEdge& QCoverEdge(unsigned short ausIndex) const;
    unsigned short QCoverEdgeCount() const;
};

extern unsigned int BSNavmeshCoverEdgeBase_CONNECTED_MASK_1_uiMask;
extern unsigned int BSNavmeshCoverEdgeBase_CONNECTED_MASK_1_uiShift;
extern unsigned int BSNavmeshCoverEdgeBase_CONNECTED_START_MASK;

namespace BSNavmeshCoverUtilities
{
// src: PC_PDB_2019 0x1424fa250
bool FindConnectedEdges(const BSNavmesh* apNavmesh, unsigned short ausCoverEdgeIndex, unsigned short& arusConnectedStartIndex, unsigned short& arusConnectedEndIndex)
{
    arusConnectedStartIndex = ausCoverEdgeIndex;
    arusConnectedEndIndex = ausCoverEdgeIndex;
    while (!(apNavmesh->QCoverEdge(arusConnectedStartIndex).uiData & BSNavmeshCoverEdgeBase_CONNECTED_START_MASK))
    {
        --arusConnectedStartIndex;
    }
    if ((apNavmesh->QCoverEdge(ausCoverEdgeIndex).uiData & BSNavmeshCoverEdgeBase_CONNECTED_MASK_1_uiMask) >> BSNavmeshCoverEdgeBase_CONNECTED_MASK_1_uiShift)
    {
        arusConnectedEndIndex = apNavmesh->QCoverEdgeCount() - 1;
        for (unsigned short i = ausCoverEdgeIndex + 1; i < apNavmesh->QCoverEdgeCount(); ++i)
        {
            if (apNavmesh->QCoverEdge(i).uiData & BSNavmeshCoverEdgeBase_CONNECTED_START_MASK)
            {
                arusConnectedEndIndex = i - 1;
                break;
            }
        }
    }
    return arusConnectedStartIndex != arusConnectedEndIndex;
}
}
}   // namespace ns_BSNavmeshCoverUtilities_FindConnectedEdges

// @f4 0x1424fa360  bspathfinding/BSNavmeshCoverEdge.cpp:284
namespace ns_BSNavmeshCoverUtilities_GetConnectionHeight {
// src: PC_PDB_2019 0x1424fa360

class BSNavmeshCoverEdge;

class BSNavmesh
{
public:
    BSNavmeshCoverEdge const& QCoverEdge(unsigned short) const;
};

class BSNavmeshCoverEdge
{
public:
    unsigned short usVertexArray[2];
    union
    {
        unsigned int Flags;
        unsigned char Height;
    };
};

struct ConnectionMask
{
    unsigned int mask;
    unsigned char pad[8];
    unsigned int shift;
};

extern "C" unsigned int BSNavmeshCoverEdgeBase_HEIGHT_MASK;
extern "C" ConnectionMask BSNavmeshCoverEdgeBase_CONNECTED_MASK[];

inline unsigned char MaskLow(unsigned int auiHeight)
{
    return (unsigned char)(auiHeight & BSNavmeshCoverEdgeBase_HEIGHT_MASK);
}

class BSNavmeshCoverUtilities
{
public:
    static unsigned char GetConnectionHeight(BSNavmesh const* apNavmesh, unsigned short ausCoverEdgeIndex, unsigned short ausConnectedCoverEdgeIndex, unsigned int auiDirection);
};

unsigned char BSNavmeshCoverUtilities::GetConnectionHeight(BSNavmesh const* apNavmesh, unsigned short ausCoverEdgeIndex, unsigned short ausConnectedCoverEdgeIndex, unsigned int auiDirection)
{
    BSNavmeshCoverEdge const& navmeshCoverEdge = apNavmesh->QCoverEdge(ausCoverEdgeIndex);
    BSNavmeshCoverEdge const& connectedNavmeshCoverEdge = apNavmesh->QCoverEdge(ausConnectedCoverEdgeIndex);

    // Compare the connection indices; the masked height is only needed on equality.
    if (navmeshCoverEdge.usVertexArray[auiDirection] == connectedNavmeshCoverEdge.usVertexArray[auiDirection == 0])
    {
        unsigned char altHeight = MaskLow(connectedNavmeshCoverEdge.Height);
        unsigned char dirHeight = MaskLow(navmeshCoverEdge.Height);
        return dirHeight < altHeight ? dirHeight : altHeight;
    }

    ConnectionMask const* table = BSNavmeshCoverEdgeBase_CONNECTED_MASK;
    unsigned int flags = navmeshCoverEdge.Flags;
    unsigned int mask = table[auiDirection].mask;
    unsigned int shift = table[auiDirection].shift;
    return (unsigned char)((flags & mask) >> shift);
}
}   // namespace ns_BSNavmeshCoverUtilities_GetConnectionHeight

// @f4 0x1424fa400  bspathfinding/BSNavmeshCoverEdge.cpp:301
namespace ns_BSNavmeshCoverUtilities_GetConnectedCoverHeight {
extern const unsigned BSNavmeshCoverEdgeBase_HEIGHT_MASK;
struct CoverHeightField {
    unsigned mask, firstBit, resultBit, shift;
    unsigned Decode(unsigned flags) const { return (flags & mask) >> shift; }
};
extern const CoverHeightField BSNavmeshCoverEdgeBase_CONNECTED_MASK[];
class BSNavmeshCoverEdge {
public:
    unsigned short vertex[2];
    unsigned flags;
    unsigned char Height() const { return static_cast<unsigned char>(flags & BSNavmeshCoverEdgeBase_HEIGHT_MASK); }
    unsigned char HeightAt(unsigned dir) const {
        return static_cast<unsigned char>(BSNavmeshCoverEdgeBase_CONNECTED_MASK[dir].Decode(flags));
    }
};
class BSNavmesh { public: const BSNavmeshCoverEdge& QCoverEdge(unsigned short) const; };
namespace BSNavmeshCoverUtilities {
unsigned short FindConnectedCoverEdge(const BSNavmesh*, unsigned short, unsigned);
inline unsigned char LowerHeight(unsigned char a, unsigned char b) { return a < b ? a : b; }
inline unsigned char UpperHeight(unsigned char a, unsigned char b) { return a > b ? a : b; }

// src: PC_PDB_2019 0x1424fa400
void GetConnectedCoverHeight(const BSNavmesh* apNavmesh, unsigned short ausCoverEdgeStartIndex,
    unsigned short ausCoverEdgeEndIndex, unsigned auiDirection, unsigned char& arucMinHeight, unsigned char& arucMaxHeight) {
    unsigned short uscurrentCoverEdgeIndex = ausCoverEdgeStartIndex;
    arucMinHeight = apNavmesh->QCoverEdge(uscurrentCoverEdgeIndex).Height();
    arucMaxHeight = arucMinHeight;
    while (uscurrentCoverEdgeIndex != ausCoverEdgeEndIndex) {
        unsigned short usnextCoverEdgeIndex = FindConnectedCoverEdge(apNavmesh, uscurrentCoverEdgeIndex, auiDirection);
        const BSNavmeshCoverEdge& edge = apNavmesh->QCoverEdge(uscurrentCoverEdgeIndex);
        const BSNavmeshCoverEdge& neighbor = apNavmesh->QCoverEdge(usnextCoverEdgeIndex);
        unsigned char height;
        if (edge.vertex[auiDirection] == neighbor.vertex[!auiDirection]) {
            height = LowerHeight(edge.Height(), neighbor.Height());
        } else {
            height = edge.HeightAt(auiDirection);
        }
        arucMinHeight = LowerHeight(arucMinHeight, height);
        arucMaxHeight = UpperHeight(arucMaxHeight, height);
        uscurrentCoverEdgeIndex = usnextCoverEdgeIndex;
    }
}
}
}   // namespace ns_BSNavmeshCoverUtilities_GetConnectedCoverHeight

// @f4 0x1424fa540  bspathfinding/BSNavmeshCoverEdge.cpp:330
namespace ns_BSNavmeshCoverUtilities_FindContinuousEdges {
struct BSNavmesh;

struct BSNavmeshCoverEdge
{
    uint32_t usVertexArray;
    uint32_t uiData;
};

extern uint32_t BSNavmeshCoverEdgeBase_CONTINUOUS_MASK;
extern uint32_t BSNavmeshCoverEdgeBase_CONTINUOUS_MASK_1_uiMask;
const BSNavmeshCoverEdge* BSNavmesh_QCoverEdge(const BSNavmesh* mesh, uint16_t index);

void BSNavmeshCoverUtilities_FindContinuousEdges(const BSNavmesh* apNavmesh, uint16_t ausCoverEdgeIndex, uint16_t* arusContinuousStartIndex, uint16_t* arusContinuousEndIndex)
{
    *arusContinuousStartIndex = ausCoverEdgeIndex;
    *arusContinuousEndIndex = ausCoverEdgeIndex;

    while (BSNavmesh_QCoverEdge(apNavmesh, *arusContinuousStartIndex)->uiData & BSNavmeshCoverEdgeBase_CONTINUOUS_MASK)
        --*arusContinuousStartIndex;
    while (BSNavmesh_QCoverEdge(apNavmesh, *arusContinuousEndIndex)->uiData & BSNavmeshCoverEdgeBase_CONTINUOUS_MASK_1_uiMask)
        ++*arusContinuousEndIndex;
}
}   // namespace ns_BSNavmeshCoverUtilities_FindContinuousEdges

// @f4 0x1424fa5f0  bspathfinding/BSNavmeshCoverEdge.cpp:349
namespace ns_BSNavmeshCoverUtilities_FindContinuousEdgeExtent {
struct BSNavmeshCoverEdge {
	uint32_t pad;
	uint32_t uiData;     // 0x04
};

struct BSNavmesh {
	BSNavmeshCoverEdge* BSNavmesh_QCoverEdge(uint16_t index);
	uint16_t BSNavmeshCoverUtilities_FindContinuousEdgeExtent(uint16_t index, int direction);
};

extern uint32_t BSNavmeshCoverEdgeBase_CONTINUOUS_MASK_1_uiMask;
extern uint32_t BSNavmeshCoverEdgeBase_CONTINUOUS_MASK;

uint16_t BSNavmesh::BSNavmeshCoverUtilities_FindContinuousEdgeExtent(uint16_t ausCoverEdgeIndex, int auiDirection)
{
	switch (auiDirection) {
	case 0:
		if (BSNavmesh_QCoverEdge(ausCoverEdgeIndex)->uiData & BSNavmeshCoverEdgeBase_CONTINUOUS_MASK) {
			do {
				ausCoverEdgeIndex += 0xffff;
			} while (BSNavmesh_QCoverEdge(ausCoverEdgeIndex)->uiData & BSNavmeshCoverEdgeBase_CONTINUOUS_MASK);
		}
		break;
	case 1:
		if (BSNavmesh_QCoverEdge(ausCoverEdgeIndex)->uiData & BSNavmeshCoverEdgeBase_CONTINUOUS_MASK_1_uiMask) {
			do {
				++ausCoverEdgeIndex;
			} while (BSNavmesh_QCoverEdge(ausCoverEdgeIndex)->uiData & BSNavmeshCoverEdgeBase_CONTINUOUS_MASK_1_uiMask);
		}
		break;
	}
	return ausCoverEdgeIndex;
}
}   // namespace ns_BSNavmeshCoverUtilities_FindContinuousEdgeExtent

// @f4 0x1424fa6b0  bspathfinding/BSNavmeshCoverEdge.cpp:367
namespace ns_BSNavmeshCoverUtilities_FindContinuousConnectedEdgeExtent {
extern uint32_t BSNavmeshCoverEdgeBase_CONTINUOUS_MASK_1_uiMask;
extern uint32_t BSNavmeshCoverEdgeBase_CONNECTED_MASK_1_uiMask;
extern uint32_t BSNavmeshCoverEdgeBase_CONNECTED_MASK_1_uiShift;
extern uint32_t BSNavmeshCoverEdgeBase_CONTINUOUS_MASK;
extern uint32_t BSNavmeshCoverEdgeBase_CONNECTED_MASK;
extern uint32_t BSNavmeshCoverEdgeBase_CONNECTED_MASK_0_uiShift;

struct BSNavmeshCoverEdge
{
    uint32_t pad00;
    uint32_t uiData;                   // 0x04
};

class BSNavmesh
{
public:
    uint16_t BSNavmeshCoverUtilities_FindContinuousConnectedEdgeExtent(uint16_t index, int direction);
    BSNavmeshCoverEdge* BSNavmesh_QCoverEdge(uint16_t index);
};

uint16_t BSNavmesh::BSNavmeshCoverUtilities_FindContinuousConnectedEdgeExtent(uint16_t ausCoverEdgeIndex, int auiDirection)
{
    switch (auiDirection)
    {
    case 0:
    {
        if (BSNavmesh_QCoverEdge(ausCoverEdgeIndex)->uiData & BSNavmeshCoverEdgeBase_CONTINUOUS_MASK)
        {
            do
            {
                if (!((BSNavmesh_QCoverEdge(ausCoverEdgeIndex)->uiData & BSNavmeshCoverEdgeBase_CONNECTED_MASK) >> BSNavmeshCoverEdgeBase_CONNECTED_MASK_0_uiShift))
                    break;
                ausCoverEdgeIndex += 0xffff;
            } while (BSNavmesh_QCoverEdge(ausCoverEdgeIndex)->uiData & BSNavmeshCoverEdgeBase_CONTINUOUS_MASK);
        }
        break;
    }
    case 1:
    {
        if (BSNavmesh_QCoverEdge(ausCoverEdgeIndex)->uiData & BSNavmeshCoverEdgeBase_CONTINUOUS_MASK_1_uiMask)
        {
            do
            {
                if (!((BSNavmesh_QCoverEdge(ausCoverEdgeIndex)->uiData & BSNavmeshCoverEdgeBase_CONNECTED_MASK_1_uiMask) >> BSNavmeshCoverEdgeBase_CONNECTED_MASK_1_uiShift))
                    break;
                ++ausCoverEdgeIndex;
            } while (BSNavmesh_QCoverEdge(ausCoverEdgeIndex)->uiData & BSNavmeshCoverEdgeBase_CONTINUOUS_MASK_1_uiMask);
        }
        break;
    }
    }
    return ausCoverEdgeIndex;
}
}   // namespace ns_BSNavmeshCoverUtilities_FindContinuousConnectedEdgeExtent

// @f4 0x1424fa7b0  bspathfinding/BSNavmeshCoverEdge.cpp:395
namespace ns_BSNavmeshCoverUtilities_FindOverlappingCoverEdges {
struct NavPoint { float x, y, z; };
struct EdgeRecord {
    uint16_t start;
    uint16_t end;
    uint32_t flags;
};
struct BSNavmesh;
const EdgeRecord& BSNavmesh_QCoverEdge(const BSNavmesh*, uint16_t);
bool BSNavmeshMath_CheckSegmentsOverlap(const NavPoint&, const NavPoint&, const NavPoint&, const NavPoint&, float&, float&);
extern uint32_t BSNavmeshCoverEdgeBase_CONTINUOUS_MASK, BSNavmeshCoverEdgeBase_CONTINUOUS_MASK_1_uiMask;
extern const float real_37800080;  // Reciprocal of the largest 16-bit fraction.
extern NavPoint NiPoint3_ZERO;

struct BSNavmesh {
    char base[0x10];
    NavPoint* Vertices_pBuffer;
    uint64_t allocatorState;
    uint32_t Vertices_iSize;

    const NavPoint& Vertex(uint16_t index) const {
        return index < Vertices_iSize ? Vertices_pBuffer[index] : NiPoint3_ZERO;
    }
};

// src: reasoned from the linked edge flags and the normalized subdivision endpoints.
bool FindOverlappingEdgeRange(const BSNavmesh* mesh, uint16_t edge, const NavPoint& arLeftVertex,
                              const NavPoint& arRightVertex, uint16_t& arusCoverEdgeStartIndex, uint16_t& arusCoverEdgeEndIndex) {
    uint16_t uscontinuousStartIndex = edge, uscontinousEndIndex = edge;
    while (BSNavmesh_QCoverEdge(mesh, uscontinuousStartIndex).flags & BSNavmeshCoverEdgeBase_CONTINUOUS_MASK)
        --uscontinuousStartIndex;
    while (BSNavmesh_QCoverEdge(mesh, uscontinousEndIndex).flags & BSNavmeshCoverEdgeBase_CONTINUOUS_MASK_1_uiMask)
        ++uscontinousEndIndex;

    const NavPoint& startPoint = mesh->Vertex(BSNavmesh_QCoverEdge(mesh, uscontinuousStartIndex).start);
    const NavPoint& rightCoverVertex = mesh->Vertex(BSNavmesh_QCoverEdge(mesh, uscontinousEndIndex).end);
    float foverlapStartPosition = 0.0f, foverlapEndPosition = 1.0f;
    if (BSNavmeshMath_CheckSegmentsOverlap(startPoint, rightCoverVertex, arLeftVertex, arRightVertex, foverlapStartPosition, foverlapEndPosition)) {
        if (uscontinuousStartIndex == uscontinousEndIndex) {
            arusCoverEdgeStartIndex = arusCoverEdgeEndIndex = edge;
            return true;
        }

        arusCoverEdgeStartIndex = uscontinuousStartIndex;
        while (BSNavmesh_QCoverEdge(mesh, arusCoverEdgeStartIndex).flags & BSNavmeshCoverEdgeBase_CONTINUOUS_MASK_1_uiMask) {
            if (BSNavmesh_QCoverEdge(mesh, arusCoverEdgeStartIndex).end * real_37800080 >= foverlapStartPosition)
                break;
            ++arusCoverEdgeStartIndex;
        }
        arusCoverEdgeEndIndex = arusCoverEdgeStartIndex;
        while (BSNavmesh_QCoverEdge(mesh, arusCoverEdgeEndIndex).flags & BSNavmeshCoverEdgeBase_CONTINUOUS_MASK_1_uiMask) {
            if (BSNavmesh_QCoverEdge(mesh, arusCoverEdgeEndIndex).end * real_37800080 >= foverlapEndPosition)
                break;
            ++arusCoverEdgeEndIndex;
        }
        return true;
    }
    return false;
}
}   // namespace ns_BSNavmeshCoverUtilities_FindOverlappingCoverEdges

// @f4 0x1424fa9e0  bspathfinding/BSNavmeshCoverEdge.cpp:438
namespace ns_BSNavmeshCoverUtilities_GetCoverEdgeVertices_BSNavmeshCoverEdge {
class BSNavmesh;
void* BSNavmeshCoverUtilities_GetCoverEdgeVertices_BSNavmeshCoverEdge_2(void* object, uint16_t from, uint16_t to, void* first, void* second);

// Calls BSNavmeshCoverUtilities_GetCoverEdgeVertices_BSNavmeshCoverEdge_2 with the same 16-bit id as both its start and end ids.
void BSNavmeshCoverUtilities_GetCoverEdgeVertices_BSNavmeshCoverEdge(void* apNavmesh, uint16_t ausCoverEdgeIndex, void* arLeftVertex, void* arRightVertex)
{
    BSNavmeshCoverUtilities_GetCoverEdgeVertices_BSNavmeshCoverEdge_2(apNavmesh, ausCoverEdgeIndex, ausCoverEdgeIndex, arLeftVertex, arRightVertex);
}
}   // namespace ns_BSNavmeshCoverUtilities_GetCoverEdgeVertices_BSNavmeshCoverEdge

// @f4 0x1424faa00  bspathfinding/BSNavmeshCoverEdge.cpp:449
namespace ns_BSNavmeshCoverUtilities_GetCoverEdgeVertices_BSNavmeshCoverEdge_2 {
extern const NiPoint3 NiPoint3_ZERO;
extern const unsigned BSNavmeshCoverEdgeBase_CONTINUOUS_MASK, BSNavmeshCoverEdgeBase_CONTINUOUS_MASK_1_uiMask;
struct BSNavmeshCoverEdge {
    unsigned short start, end;
    unsigned uiData;
};
struct BSNavmesh {
    void* meshHeader[2];
    NiPoint3* Vertices_pBuffer;
    unsigned Vertices_iAllocSize, allocatorState, Vertices_iSize;
    const NiPoint3& vertex(unsigned short index) const {
        return index < Vertices_iSize ? Vertices_pBuffer[index] : NiPoint3_ZERO;
    }
};
extern const BSNavmeshCoverEdge& BSNavmesh_QCoverEdge(const BSNavmesh*, unsigned short);

void BSNavmeshCoverUtilities_GetCoverEdgeVertices_BSNavmeshCoverEdge_2(const BSNavmesh* apNavmesh, unsigned short ausCoverEdgeStartIndex, unsigned short ausCoverEdgeEndIndex,
                   NiPoint3& arLeftVertex, NiPoint3& arRightVertex) {
    const BSNavmeshCoverEdge& leftCoverEdge = BSNavmesh_QCoverEdge(apNavmesh, ausCoverEdgeStartIndex);
    const BSNavmeshCoverEdge& rightCoverEdge = BSNavmesh_QCoverEdge(apNavmesh, ausCoverEdgeEndIndex);
    NiPoint3 leftVertex = NiPoint3_ZERO;
    NiPoint3 edgeVector = NiPoint3_ZERO;
    if ((leftCoverEdge.uiData & BSNavmeshCoverEdgeBase_CONTINUOUS_MASK) || (rightCoverEdge.uiData & BSNavmeshCoverEdgeBase_CONTINUOUS_MASK_1_uiMask)) {
        unsigned short uscontinuousStartIndex = ausCoverEdgeStartIndex, uscontinuousEndIndex = ausCoverEdgeStartIndex;
        while (BSNavmesh_QCoverEdge(apNavmesh, uscontinuousStartIndex).uiData & BSNavmeshCoverEdgeBase_CONTINUOUS_MASK)
            --uscontinuousStartIndex;
        while (BSNavmesh_QCoverEdge(apNavmesh, uscontinuousEndIndex).uiData & BSNavmeshCoverEdgeBase_CONTINUOUS_MASK_1_uiMask)
            ++uscontinuousEndIndex;
        leftVertex = apNavmesh->vertex(BSNavmesh_QCoverEdge(apNavmesh, uscontinuousStartIndex).start);
        edgeVector = apNavmesh->vertex(BSNavmesh_QCoverEdge(apNavmesh, uscontinuousEndIndex).end) - leftVertex;
    }
    arLeftVertex = (leftCoverEdge.uiData & BSNavmeshCoverEdgeBase_CONTINUOUS_MASK)
        ? leftVertex + edgeVector * (leftCoverEdge.start * (1.0f / 65535.0f))
        : apNavmesh->vertex(leftCoverEdge.start);
    arRightVertex = (rightCoverEdge.uiData & BSNavmeshCoverEdgeBase_CONTINUOUS_MASK_1_uiMask)
        ? leftVertex + edgeVector * (rightCoverEdge.end * (1.0f / 65535.0f))
        : apNavmesh->vertex(rightCoverEdge.end);
}
}   // namespace ns_BSNavmeshCoverUtilities_GetCoverEdgeVertices_BSNavmeshCoverEdge_2

// @f4 0x1424fad30  bspathfinding/BSNavmeshCoverEdge.cpp:474
namespace ns_BSNavmeshCoverUtilities_GetVertexPosition {
struct BitField {
    uint32_t mask;
    uint32_t unused4;
    uint32_t unused8;
    uint32_t shift;
};

extern const BitField BSNavmeshCoverEdgeBase_CONTINUOUS_MASK[];  // the bit-field table

// Returns value `index` of the record: its stored 16-bit value scaled by real_37800080 when its bit is set, otherwise
// 0 for the first value and real_3f800000 for the others.
float BSNavmeshCoverUtilities_GetVertexPosition(const BSNavmeshCoverEdge* arCoverEdge, uint32_t auiDirection)
{
    if (arCoverEdge->uiData & BSNavmeshCoverEdgeBase_CONTINUOUS_MASK[auiDirection].mask) {
        return static_cast<float>(reinterpret_cast<const uint16_t*>(arCoverEdge)[auiDirection]) * 0.000015259022f;
    }
    if (auiDirection == 0) {
        return 0.0f;
    }
    return 1.0f;
}
}   // namespace ns_BSNavmeshCoverUtilities_GetVertexPosition

// @f4 0x1424fad80  bspathfinding/BSNavmeshCoverEdge.cpp:383
namespace ns_GetVertex {
struct BSNavmesh
{
    char pad0[0x10];
    void* Vertices_pBuffer; // +0x10
    char pad18[0x8];
    unsigned int Vertices_iSize; // +0x20
};


extern NiPoint3 NiPoint3_ZERO;  // the entry returned for an index out of range

// Returns entry `index` of the 12-byte entry table at +0x10, or NiPoint3_ZERO past the count at +0x20.
NiPoint3* GetVertex(char* apNavmesh, uint16_t ausVertexIndex)
{
    if (ausVertexIndex < reinterpret_cast<BSNavmesh*>(apNavmesh)->Vertices_iSize) {
        return reinterpret_cast<NiPoint3*&>(reinterpret_cast<BSNavmesh*>(apNavmesh)->Vertices_pBuffer) + ausVertexIndex;
    }
    return &NiPoint3_ZERO;
}
}   // namespace ns_GetVertex

// @f4 0x1424fada0  bscore/win32/bscoremath_win32.inl:562
// The smaller of a 32-bit unsigned value and an 8-bit one.
unsigned int BSMIN(unsigned int iA, unsigned char iB)
{
	return iA < iB ? iA : iB;
}

// @f4 0x1424fadb0  bspathfinding/BSNavmeshCoverEdge.h:80
namespace ns_BSNavmeshCoverEdge_QConnected {
extern uint32_t BSNavmeshCoverEdgeBase_CONNECTED_MASK[][4];

bool BSNavmeshCoverEdge_QConnected(const BSNavmeshCoverEdge* obj, uint32_t auiDirection)
{
    uint32_t value = obj->uiData;
    const uint32_t (*table)[4] = BSNavmeshCoverEdgeBase_CONNECTED_MASK;
    value &= table[auiDirection][0];
    uint32_t shift = table[auiDirection][3];
    value >>= shift;
    return value != 0;
}
}   // namespace ns_BSNavmeshCoverEdge_QConnected

// @f4 0x1424fadd0  bspathfinding/BSNavmeshCoverEdge.h:81
namespace ns_BSNavmeshCoverEdge_QConnectedHeight {
struct BitField
{
    uint32_t mask;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t shift;

    uint32_t Extract(uint32_t value) const { return (value & mask) >> shift; }
};

extern const BitField BSNavmeshCoverEdgeBase_CONNECTED_MASK[];

struct BSNavmeshCoverEdge
{
    uint32_t usVertexArray;
    uint32_t uiData;

    uint32_t BSNavmeshCoverEdge_QConnectedHeight(uint32_t field) const;
};

// Extracts one packed bit field using its mask/shift table entry.
uint32_t BSNavmeshCoverEdge::BSNavmeshCoverEdge_QConnectedHeight(uint32_t auiDirection) const
{
    return BSNavmeshCoverEdgeBase_CONNECTED_MASK[auiDirection].Extract(uiData);
}
}   // namespace ns_BSNavmeshCoverEdge_QConnectedHeight

// @f4 0x1424fadf0  bspathfinding/BSNavmeshCoverEdge.h:82
namespace ns_BSNavmeshCoverEdge_QConnectedStart {
extern unsigned int BSNavmeshCoverEdgeBase_CONNECTED_START_MASK;  // a global bit mask

// Returns the 32-bit value at offset 4 of the object masked with the global mask BSNavmeshCoverEdgeBase_CONNECTED_START_MASK.
unsigned int BSNavmeshCoverEdge_QConnectedStart(const BSNavmeshCoverEdge* object)
{
    return object->uiData & BSNavmeshCoverEdgeBase_CONNECTED_START_MASK;
}
}   // namespace ns_BSNavmeshCoverEdge_QConnectedStart

// @f4 0x142b3a570  bspathfinding/BSNavmeshCoverEdge.cpp:44
namespace ns_init_BSNavmeshCoverEdgeBase_CONNECTED_HEIGHT_MAX {
extern uint32_t BSNavmeshCoverEdgeBase_CONNECTED_MASK;
extern uint32_t BSNavmeshCoverEdgeBase_CONNECTED_MASK_0_uiShift;
extern uint8_t BSNavmeshCoverEdgeBase_CONNECTED_HEIGHT_MAX;

// Stores the value at 0x1438a55f8 shifted right by the count at 0x1438a5604 into the byte at 0x1465947bd.
void init_BSNavmeshCoverEdgeBase_CONNECTED_HEIGHT_MAX()
{
    BSNavmeshCoverEdgeBase_CONNECTED_HEIGHT_MAX = static_cast<uint8_t>(BSNavmeshCoverEdgeBase_CONNECTED_MASK >> BSNavmeshCoverEdgeBase_CONNECTED_MASK_0_uiShift);
}
}   // namespace ns_init_BSNavmeshCoverEdgeBase_CONNECTED_HEIGHT_MAX

// @f4 0x142b3a590  bspathfinding/BSNavmeshCoverEdge.cpp:40
extern uint32_t BSNavmeshCoverEdgeBase_HEIGHT_MASK_uiGranularity; // a bit index
extern uint32_t BSNavmeshCoverEdgeBase_HEIGHT_GRANULARITY;

// Static initialiser: the mask for the configured bit.
void init_BSNavmeshCoverEdgeBase_HEIGHT_GRANULARITY()
{
    BSNavmeshCoverEdgeBase_HEIGHT_GRANULARITY = 1 << BSNavmeshCoverEdgeBase_HEIGHT_MASK_uiGranularity;
}

// @f4 0x142b3a5b0  bspathfinding/BSNavmeshCoverEdge.cpp:41
namespace ns_init_BSNavmeshCoverEdgeBase_HEIGHT_GRANULARITY_INVERSE {
extern uint32_t BSNavmeshCoverEdgeBase_HEIGHT_GRANULARITY;
extern float BSNavmeshCoverEdgeBase_HEIGHT_GRANULARITY_INVERSE;

// Stores the constant at 0x142c48d60 divided by the count at 0x1465947c0.
void init_BSNavmeshCoverEdgeBase_HEIGHT_GRANULARITY_INVERSE()
{
    BSNavmeshCoverEdgeBase_HEIGHT_GRANULARITY_INVERSE = 1.0f / static_cast<float>(BSNavmeshCoverEdgeBase_HEIGHT_GRANULARITY);
}
}   // namespace ns_init_BSNavmeshCoverEdgeBase_HEIGHT_GRANULARITY_INVERSE

// @f4 0x142b3a5e0  bspathfinding/BSNavmeshCoverEdge.cpp:38
namespace ns_init_BSNavmeshCoverEdgeBase_HEIGHT_MAX {
extern unsigned char BSNavmeshCoverEdgeBase_HEIGHT_MASK;
extern unsigned char BSNavmeshCoverEdgeBase_HEIGHT_MAX;

void init_BSNavmeshCoverEdgeBase_HEIGHT_MAX()
{
	unsigned int v0 = BSNavmeshCoverEdgeBase_HEIGHT_MASK;
	BSNavmeshCoverEdgeBase_HEIGHT_MAX = (unsigned char)v0;
}
}   // namespace ns_init_BSNavmeshCoverEdgeBase_HEIGHT_MAX
