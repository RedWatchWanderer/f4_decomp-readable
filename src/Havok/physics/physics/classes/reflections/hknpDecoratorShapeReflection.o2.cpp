// Functions of Havok/physics/physics/classes/reflections/hknpDecoratorShapeReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stddef.h>

// @f4 0x142b10430
namespace ns_init_hknpDecoratorShapeClass {
// Globals used to register the decorator shape type with the Havok type registry.
extern char hknpDecoratorShapeClass_Members;
extern char hknpShapeClass;
extern char hknpDecoratorShapeClass;

// Registers a shape type: the registry, the type name, its virtual table, the
// instance size, and the type's descriptor fields passed as individual values.
extern void hkClass_ctor(void* registry, const char* typeName, const void* vtable,
                          uint32_t instanceSize,
                          void* parentType, uint32_t flagsA,
                          void* allocator, uint32_t flagsB,
                          void* typeData, uint32_t variant,
                          void* defaultShape, void* factory,
                          uint32_t flagsC, uint32_t flagsD);

// Registers the hknpDecoratorShape type with the global shape registry.
void init_hknpDecoratorShapeClass()
{
    hkClass_ctor(&hknpDecoratorShapeClass, "hknpDecoratorShape", &hknpShapeClass, 0x40,
                  0, 0, 0, 0,
                  &hknpDecoratorShapeClass_Members, 2,
                  0, 0, 0, 0);
}
}   // namespace ns_init_hknpDecoratorShapeClass

// @f4 0x142b104a0
namespace ns_init_hknpDecoratorShapeTypeInfo {
// One Havok class-registration record: the type name, its negated name, the two
// registration hooks, the class vtable and the class size.  src: reasoned name
struct ClassRecord
{
    const char* m_pName;      // 0x00
    const char* m_pNegName;   // 0x08
    void* m_pHook1;           // 0x10
    void* m_pHook2;           // 0x18
    void* m_pVtable;          // 0x20
    uint64_t m_uiSize;        // 0x28
};

// The record the hknpDecoratorShape registration fills.  src: reasoned name
extern "C" uint8_t hknpDecoratorShapeTypeInfo[];

// Builds the class vtable.  src: reasoned name
extern "C" uint64_t getVtablehknpDecoratorShape();

// Registration hooks stored in the record.  src: reasoned name
extern "C" uint8_t finishLoadedObjecthknpDecoratorShape[];
extern "C" uint8_t cleanupLoadedObjecthknpDecoratorShape[];

// src: reasoned name — registers hknpDecoratorShape with the Havok type system.
void init_hknpDecoratorShapeTypeInfo()
{
    void* vtable = (void*)getVtablehknpDecoratorShape();

    ClassRecord* record = (ClassRecord*)hknpDecoratorShapeTypeInfo;
    record->m_pName = "hknpDecoratorShape";
    record->m_pNegName = "!hknpDecoratorShape";
    record->m_pHook1 = finishLoadedObjecthknpDecoratorShape;
    record->m_pHook2 = cleanupLoadedObjecthknpDecoratorShape;
    record->m_pVtable = vtable;
    record->m_uiSize = 0x40;
}
}   // namespace ns_init_hknpDecoratorShapeTypeInfo
