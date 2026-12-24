// Functions of bsscript/BSScriptStack in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x1427074b0
namespace ns_BSScript_BuildUnlinkedFunction {
// The engine's interned string handle.  src: modding community
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    BSFixedString& operator=(const char* string);

    const char* data;
};

void BSTArrayBase_ctor(BSTArrayBase* base);   // BSTArrayBase constructor
void BSTArrayBase_dtor(BSTArrayBase* base);   // BSTArrayBase destructor

// BSScrapArray<BSFixedString>.
struct NameArray
{
    BSScrapArrayAllocator allocator;   // 0x00
    BSTArrayBase base;                 // 0x18

    NameArray()
    {
        allocator.heap = 0;
        allocator.data = 0;
        allocator.capacity = 0;
        BSTArrayBase_ctor(&base);
    }
    ~NameArray()
    {
        BSFixedString* items = (BSFixedString*)allocator.data;
        if (items)
        {
            uint32_t count = base.size;
            if (count)
            {
                uint64_t n = count;
                do
                {
                    items->~BSFixedString();
                    ++items;
                } while (--n);
            }
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }
};

// A reference-counted list node with a name.
class Node
{
public:
    virtual ~Node();
    volatile long refCount;            // 0x08
    BSFixedString name;                // 0x10
    Node* next;              // 0x18
};

// Strong pointer to a node.
struct NodePtr
{
    Node* object;

    explicit NodePtr(Node* p) : object(p)
    {
        if (object)
            _InterlockedIncrement(&object->refCount);
    }
    ~NodePtr()
    {
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            delete object;
    }
    NodePtr& operator=(Node* p)
    {
        if (p != object)
        {
            Node* old = object;
            object = p;
            if (p)
                _InterlockedIncrement(&p->refCount);
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                delete old;
        }
        return *this;
    }
};

void BSScript_ObjectTypeInfo_GetVariableNameArray(Node* node, NameArray* names);

class Source
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual const BSFixedString& GetName();     // 0x10
    virtual void Unk03(); virtual void Unk04(); virtual void Unk05(); virtual void Unk06(); virtual void Unk07();
    virtual void Unk08();
    virtual bool IsDefault();                   // 0x48
};

class Target
{
public:
    virtual void Unk00(); virtual void Unk01(); virtual void Unk02(); virtual void Unk03(); virtual void Unk04();
    virtual void Unk05(); virtual void Unk06(); virtual void Unk07(); virtual void Unk08(); virtual void Unk09();
    virtual void Unk10(); virtual void Unk11(); virtual void Unk12(); virtual void Unk13(); virtual void Unk14();
    virtual void Unk15(); virtual void Unk16(); virtual void Unk17(); virtual void Unk18(); virtual void Unk19();
    virtual void Unk20(); virtual void Unk21(); virtual void Unk22(); virtual void Unk23(); virtual void Unk24();
    virtual void Unk25(); virtual void Unk26(); virtual void Unk27(); virtual void Unk28(); virtual void Unk29();
    virtual void Unk30(); virtual void Unk31(); virtual void Unk32(); virtual void Unk33(); virtual void Unk34();
    virtual void Unk35(); virtual void Unk36(); virtual void Unk37(); virtual void Unk38(); virtual void Unk39();
    virtual void Unk40(); virtual void Unk41(); virtual void Unk42(); virtual void Unk43(); virtual void Unk44();
    virtual void Unk45(); virtual void Unk46(); virtual void Unk47(); virtual void Unk48(); virtual void Unk49();
    virtual void* GetHandle();                  // 0x190
};

struct Binder;
struct Result;
void BSScript_UnlinkedTypes_Function_SetFromFunction(Result* result, Binder* binder, NameArray* names, void* handle);

struct Binder
{
    Source* source;          // 0x00

    bool BSScript_BuildUnlinkedFunction(Node** list, Target* target, Result* result_);
};

// Binds target: directly when the source is the default one, otherwise through the list node named like the source.
bool Binder::BSScript_BuildUnlinkedFunction(Node** list, Target* target, Result* result_)
{
    bool result = true;
    if (source->IsDefault())
    {
        BSScript_UnlinkedTypes_Function_SetFromFunction(result_, this, 0, target->GetHandle());
    }
    else
    {
        NodePtr node(*list);
        BSFixedString name(source->GetName());
        for (;;)
        {
            if (!node.object)
            {
                result = false;
                break;
            }
            if (node.object->name.data == name.data)
            {
                NameArray names;
                BSScript_ObjectTypeInfo_GetVariableNameArray(node.object, &names);
                BSScript_UnlinkedTypes_Function_SetFromFunction(result_, this, &names, target->GetHandle());
                break;
            }
            node = node.object->next;
        }
    }
    return result;
}
}   // namespace ns_BSScript_BuildUnlinkedFunction
