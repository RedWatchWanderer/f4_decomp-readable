// Functions of bsmenu/DebugText in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <stdarg.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <new>
#include <string.h>

// @f4 0x14211a970
namespace ns_DebugText_Instance {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern unsigned __int64 DebugText_pInstance;
extern __declspec(thread) int etMemContextS_2;

extern "C" void MemoryManager_UpdateInitState(void* cbuffer, unsigned* fence);
extern "C" void* MemoryManager_Allocate(void* pool, unsigned __int64 size, unsigned alignment, bool aligned);
extern "C" void* DebugText_ctor(void* memory);

struct AllocationTagScope {
    int saved;
    AllocationTagScope(int aTag) : saved(etMemContextS_2) { etMemContextS_2 = aTag; }
    ~AllocationTagScope() { etMemContextS_2 = saved; }
};

// src: PC_PDB_2019 0x14211a970
unsigned __int64 DebugText_Instance(bool abCreate)
{
    AllocationTagScope scope(7);
    unsigned __int64 result = DebugText_pInstance;

    if (!result && abCreate)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        void* memory = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x60, 0, false);
        if (memory)
        {
            result = reinterpret_cast<unsigned __int64>(DebugText_ctor(memory));
            DebugText_pInstance = result;
            return result;
        }

        DebugText_pInstance = 0;
        result = 0;
    }

    return result;
}
}   // namespace ns_DebugText_Instance

// @f4 0x14211aa30
namespace ns_DebugText_Free {
class DispatchInterface_18 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

extern uint64_t DebugText_pInstance;

void DebugText_Free()
{
    const uint64_t value1 = DebugText_pInstance;
    if (value1 == 0) {
        return;
    }
    reinterpret_cast<DispatchInterface_18*>(value1)->Invoke(1);
    DebugText_pInstance = 0;
    return;
}
}   // namespace ns_DebugText_Free

// @f4 0x14211aaa0
namespace ns_DebugText_ResetDebugMenu {
extern __declspec(thread) uint32_t etMemContextS_2;   // thread memory context

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~ScopedMemoryContext() throw() { etMemContextS_2 = saved; }

    uint32_t saved;
};

class BSFixedString;

enum UI_MESSAGE_TYPE { UI_MESSAGE_TYPE_SHOW = 1, UI_MESSAGE_TYPE_HIDE = 3 };

class UIMessageQueue
{
public:
    void AddMessage(const BSFixedString& aMenuName, UI_MESSAGE_TYPE aType) throw();
};

namespace InterfaceStrings
{
    const BSFixedString& QDebugTextMenu() throw();
}

extern bool DebugText_bFullHelp;
extern bool DebugText_bDebugPages;
extern UIMessageQueue* BSTSingletonSDMBase_pinstanceS_35;

class DebugText
{
public:
    static DebugText* Instance(bool abCreate) throw();
    void DeleteAllDebugText() throw();
    static void ResetDebugMenu();
};

// src: PC_PDB_2019 0x14211aaa0
void DebugText::ResetDebugMenu()
{
    ScopedMemoryContext context(7);
    Instance(true)->DeleteAllDebugText();
    UI_MESSAGE_TYPE type;
    if (DebugText_bFullHelp || DebugText_bDebugPages)
        type = UI_MESSAGE_TYPE_SHOW;
    else
        type = UI_MESSAGE_TYPE_HIDE;
    UIMessageQueue* queue = BSTSingletonSDMBase_pinstanceS_35;
    queue->AddMessage(InterfaceStrings::QDebugTextMenu(), type);
}
}   // namespace ns_DebugText_ResetDebugMenu

// @f4 0x14211ab40
namespace ns_DebugText_GetDebugTextFontHeight {
// A refcounted object looked up once.
struct Object;

// A pair of floats produced by the lookup.
struct Float2
{
    float x;                  // 0x00
    float y;                  // 0x04
};

extern "C" void* BSTSingletonSDMBase_pinstanceS_52;
extern "C" uint8_t binitialized_DebugText;
extern "C" float DebugText_fFontHeight;

extern "C" void BSScaleformManager_GetTextManager(void* manager, Object** out);
extern "C" void Scaleform_RefCountNTSImpl_Release(Object* object);
extern "C" Float2* Scaleform_GFx_DrawTextManager_GetTextExtent(Object* object, Float2* out, const char* name, float value, void* extra);

// Looks the setting up once and caches it.
extern "C" float DebugText_GetDebugTextFontHeight()
{
    if (binitialized_DebugText == 0)
    {
        Object* object = 0;
        BSScaleformManager_GetTextManager(BSTSingletonSDMBase_pinstanceS_52, &object);
        Float2 result;
        Scaleform_GFx_DrawTextManager_GetTextExtent(object, &result, "Test", 0.0f, 0);
        binitialized_DebugText = 1;
        DebugText_fFontHeight = result.y;
        if (object != 0)
            Scaleform_RefCountNTSImpl_Release(object);
    }
    return DebugText_fFontHeight;
}
}   // namespace ns_DebugText_GetDebugTextFontHeight

// @f4 0x14211abc0
namespace ns_DebugText_Reset {
extern char DebugText_bFullHelp;
extern int iDebugTextTopBottomOffset_uValue_str;
extern int iDebugTextLeftRightOffset_uValue_str;
extern int BSGraphics_gState_uiBackBufferWidth;

class DebugText
{
public:
    virtual void Unk00();
    virtual void Reset();

    float DebugText_GetDebugTextFontHeight();

    char pad08[0x38];
    int cellSize;           // 0x40
    int columns[3];         // 0x44
    int field50;
    int field54;
    int field58;
};

void DebugText::Reset()
{
    cellSize = (int)DebugText_GetDebugTextFontHeight();
    for (int i = 0; i < 3; ++i)
        columns[i] = (DebugText_bFullHelp ? 4 : 1) * cellSize + iDebugTextTopBottomOffset_uValue_str;
    int height = BSGraphics_gState_uiBackBufferWidth - iDebugTextLeftRightOffset_uValue_str;
    field54 = height;
    field50 = iDebugTextLeftRightOffset_uValue_str;
    field58 = ((height - iDebugTextLeftRightOffset_uValue_str) >> 1) + iDebugTextLeftRightOffset_uValue_str;
}
}   // namespace ns_DebugText_Reset

// @f4 0x14211ac70
namespace ns_DebugText_SkipLine {
// Reasoned: adds count times the unit (0x40) to total i (0x44).
struct DebugText_SkipLine_Object
{
    void DebugText_SkipLine(int32_t index, int32_t count);

    uint8_t unk00[0x40];
    int32_t unit;      // 0x40
    int32_t totals[1]; // 0x44
};

void DebugText_SkipLine_Object::DebugText_SkipLine(int32_t index, int32_t count)
{
    totals[index] += unit * count;
}
}   // namespace ns_DebugText_SkipLine

// @f4 0x14211ac90
namespace ns_DebugText_PrintX_int_char {
struct Log
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void Print(void* channel, int a, int b, const char* format, va_list args, void* extra); // slot 5
};

// printf-style front end for slot 5.
void DebugText_PrintX_int_char(Log* log, void* channel, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    log->Print(channel, 0, 1, format, args, NULL);
}
}   // namespace ns_DebugText_PrintX_int_char

// @f4 0x14211acd0
namespace ns_DebugText_PrintX_int_DEBUGTEXT_LOCATION_DEBUGTEXT_JUSTIFY_char {
struct DebugText_PrintX_int_DEBUGTEXT_LOCATION_DEBUGTEXT_JUSTIFY_char_object
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028(uint64_t first, uint64_t second, uint64_t third, uint64_t fourth, uint64_t* source, uint64_t reserved);
};

void DebugText_PrintX_int_DEBUGTEXT_LOCATION_DEBUGTEXT_JUSTIFY_char(DebugText_PrintX_int_DEBUGTEXT_LOCATION_DEBUGTEXT_JUSTIFY_char_object* object, uint64_t first, uint64_t second, uint64_t third, uint64_t fourth, uint64_t source)
{
    object->unknown028(first, second, third, fourth, &source, 0);
}
}   // namespace ns_DebugText_PrintX_int_DEBUGTEXT_LOCATION_DEBUGTEXT_JUSTIFY_char

// @f4 0x14211ad10
namespace ns_DebugText_VAPrintX {
extern "C" __declspec(dllimport) int __cdecl _vsnprintf(char* buffer, size_t count, const char* format, va_list arguments);

struct DebugText
{
    const int32_t* RowPositions() const
    {
        const size_t rowPositionsOffset = 0x44;
        return reinterpret_cast<const int32_t*>(
            reinterpret_cast<const uint8_t*>(this) + rowPositionsOffset);
    }

    void VAPrintX(int32_t x, int32_t row, uint32_t color,
                       const char* format, va_list arguments, void* context);
};

void DebugText_Print(DebugText* display, const char* text, float x, float y,
                   uint32_t color, int32_t font, float duration, uint32_t flags, void* context);

void DebugText::VAPrintX(int32_t x, int32_t row, uint32_t color,
                             const char* format, va_list arguments, void* context)
{
    char buffer[256];
    _vsnprintf(buffer, sizeof(buffer), format, arguments);
    DebugText_Print(this, buffer, static_cast<float>(x), static_cast<float>(RowPositions()[row]),
                  color, -1, -1.0f, 0, context);
}
}   // namespace ns_DebugText_VAPrintX

// @f4 0x14211adc0
namespace ns_DebugText_PrintLine {
class Object
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void Dispatch(void* a, void* b, uint64_t c, uint64_t* args, uint64_t extra);
    void DebugText_PrintLine(void* a, void* b, uint64_t c, ...);
};

void Object::DebugText_PrintLine(void* a, void* b, uint64_t c, ...)
{
    va_list ap;
    va_start(ap, c);
    Dispatch(a, b, c, (uint64_t*)ap, 0);
}
}   // namespace ns_DebugText_PrintLine

// @f4 0x14211adf0
namespace ns_DebugText_VAPrintLine {
// src: the C runtime (msvcr110), declared here without the deprecation the CRT header attaches
extern "C" __declspec(dllimport) int __cdecl _vsnprintf(char* buffer, size_t count, const char* format, va_list args);

// src: RTTI (.?AVDebugText@@, an IDebugText); fields from this function
struct DebugTextView {
    uint8_t unk00[0x40];
    int lineHeight;   // 40
    int lineY[3];     // 44 the next line's position for each corner
    int lineX[3];     // 50
};

uint32_t DebugText_Print(DebugTextView* text, const char* line, float x, float y, uint32_t color, int unk1, float duration,
                   int unk2, void* unk3);  // queues one line of debug text; returns its ID

// src: RTTI (slot 7 of DebugText's vtable); the function's name is not known. Formats the line,
// queues it at the corner's position, moves the corner down one line and returns the queued line's ID.
uint32_t DebugText_VAPrintLine(DebugTextView* text, int corner, uint32_t color, const char* format, va_list args, void* extra)
{
    char line[256];
    _vsnprintf(line, sizeof(line), format, args);
    uint32_t id = DebugText_Print(text, line, (float)text->lineX[corner], (float)text->lineY[corner], color, -1, -1.0f, 0, extra);
    text->lineY[corner] += text->lineHeight;
    return id;
}
}   // namespace ns_DebugText_VAPrintLine

// @f4 0x14211aea0
namespace ns_DebugText_PrintXC_int_NiColorA_char {
class Object {
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028(void* context, int flag, int level, const char* format, va_list args, void* source);
};

void DebugText_PrintXC_int_NiColorA_char(Object* object, void* context, void* source, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    object->unknown028(context, 0, 1, format, args, source);
    va_end(args);
}
}   // namespace ns_DebugText_PrintXC_int_NiColorA_char

// @f4 0x14211aee0
namespace ns_DebugText_PrintXC_int_NiColorA_DEBUGTEXT_LOCATION_DEBUGTEXT_JUSTIFY_char {
struct Callback
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028(uint64_t firstValue, uint32_t thirdValue, uint32_t fourthValue, uint64_t fifthValue, uint64_t* context, uint64_t secondValue);
};

void DebugText_PrintXC_int_NiColorA_DEBUGTEXT_LOCATION_DEBUGTEXT_JUSTIFY_char(Callback* object, uint64_t firstValue, uint64_t secondValue, uint32_t thirdValue, uint32_t fourthValue, uint64_t fifthValue, uint64_t contextValue)
{
    object->unknown028(firstValue, thirdValue, fourthValue, fifthValue, &contextValue, secondValue);
}
}   // namespace ns_DebugText_PrintXC_int_NiColorA_DEBUGTEXT_LOCATION_DEBUGTEXT_JUSTIFY_char

// @f4 0x14211af20
namespace ns_DebugText_PrintLineC {
// The debug text object's vtable: slot 7 is the variadic formatter.
// src: RTTI (DebugText)
struct DebugTextVtbl {
    void* m_pad00[7];
    void (*slot7)(void* self, int iX, int iY, const char* pFormat,
                  va_list pArguments, int64_t iExtra);   // +0x38
};

// The debug text object.  src: RTTI (DebugText)
struct DebugText {
    DebugTextVtbl* m_pVTable;   // +0x00
};

// Formats text at a position and forwards the variadic arguments.
// src: RTTI (DebugText, virtual function slot 10)
//
// The function is variadic: `va_start` on the fifth named parameter makes the
// va_list point at the first stack argument (E+0x30), which is what the game
// stores as the callee's fifth argument.
void DebugText_PrintLineC(DebugText* self, int64_t iExtra, int iX, int iY,
                   const char* pFormat, ...)
{
    va_list kArguments;
    va_start(kArguments, pFormat);

    self->m_pVTable->slot7(self, iX, iY, pFormat, kArguments, iExtra);

    va_end(kArguments);
}
}   // namespace ns_DebugText_PrintLineC

// @f4 0x14211af60
namespace ns_DebugText_GetCurrentLine {
struct Object
{
    uint32_t DebugText_GetCurrentLine(int32_t index) const;

    uint8_t unk00[0x44];
    uint32_t values[1]; // 0x44
};

// Returns the value at the index.
uint32_t Object::DebugText_GetCurrentLine(int32_t index) const
{
    return values[index];
}
}   // namespace ns_DebugText_GetCurrentLine

// @f4 0x14211af70
namespace ns_DebugText_GetLineHeight {
struct Object
{
    uint8_t unk00[0x40];
    uint32_t value; // 0x40
};

// Returns the 32-bit field at offset 0x40.
uint32_t DebugText_GetLineHeight(const Object* object)
{
    return object->value;
}
}   // namespace ns_DebugText_GetLineHeight

// @f4 0x14211af80
namespace ns_DebugText_GetText {
// src: PC_PDB_2019 0x14211af80
struct DebugText
{
    uint8_t unk00[0x40];
    int base;         // 0x40
    uint32_t starts[0x3];    // 0x44
    int widths[0x4];    // 0x50
    const char* GetText(int32_t index, int line, int32_t offset);
};

const char* DebugText_GetDebugText(DebugText* self, float width, float offset, int64_t line);

const char* DebugText::GetText(int32_t index, int line, int32_t offset)
{
    float width = (float)this->widths[index];
    if (0 > offset)
        offset = this->starts[index] - (&this->base)[0];
    return DebugText_GetDebugText(this, width, (float)offset, (uint32_t)line);
}
}   // namespace ns_DebugText_GetText

// @f4 0x14211bb10
namespace ns_DebugText_SetColor {
class NiColorA {
public:
    NiColorA(float red, float green, float blue, float alpha) : r(red), g(green), b(blue), a(alpha) {}
    float r, g, b, a;
};

union PackedRGBA {
    struct {
        unsigned char alpha, blue, green, red;
    } channels;
    unsigned short halves[2];
    uint32_t value;
};

extern "C" const PackedRGBA xDebugTextColor_uValue_str;

namespace Scaleform {
class String;
namespace Render {
class Color {
public:
    Color(unsigned int red, unsigned int green, unsigned int blue, unsigned int alpha)
    {
        channels.Red = static_cast<unsigned char>(red);
        channels.Green = static_cast<unsigned char>(green);
        channels.Blue = static_cast<unsigned char>(blue);
        channels.Alpha = static_cast<unsigned char>(alpha);
    }

    Color(const Color& other) : Raw(other.Raw) {}

private:
    union {
        uint32_t Raw;
        struct {
            unsigned char Blue, Green, Red, Alpha;
        } channels;
    };
};
}

namespace GFx {
class DrawText {
public:
    virtual ~DrawText();
    virtual void SetText(const String& text);
    virtual void SetText(const wchar_t* text, size_t length);
    virtual void SetText(const char* text, size_t length);
    virtual String GetText() const;
    virtual void SetHtmlText(const String& text);
    virtual void SetHtmlText(const wchar_t* text, size_t length);
    virtual void SetHtmlText(const char* text, size_t length);
    virtual String GetHtmlText() const;
    virtual void SetColor(Render::Color color, size_t begin, size_t end);
};
}
}

struct DebugTextData {
    char textState[0x2c];
    NiColorA color;
    Scaleform::GFx::DrawText* drawText;
};

class DebugText {
public:
    static void SetColor(DebugTextData& text, const NiColorA* color);
};

// src: PC_PDB_2019 0x14211bb10
void DebugText::SetColor(DebugTextData& text, const NiColorA* color)
{
    if (color) {
        text.color = *color;
    } else {
        const float normalize = 1.0f / 255.0f;
        text.color = NiColorA(static_cast<int>(xDebugTextColor_uValue_str.channels.red) * normalize,
                             static_cast<unsigned short>(xDebugTextColor_uValue_str.halves[1] & 0xFF) * normalize,
                             static_cast<int>(xDebugTextColor_uValue_str.channels.blue) * normalize,
                             static_cast<float>(xDebugTextColor_uValue_str.value & 0xFF) * normalize);
    }
    const float scale = 255.0f;
    const Scaleform::Render::Color packed(static_cast<unsigned int>(text.color.r * scale),
                                          static_cast<unsigned int>(text.color.g * scale),
                                          static_cast<unsigned int>(text.color.b * scale),
                                          static_cast<unsigned int>(text.color.a * scale));
    text.drawText->SetColor(packed, 0, size_t(-1));
}
}   // namespace ns_DebugText_SetColor

// @f4 0x14211bc20
namespace ns_DebugText_ClearFloatingText_NiAVObject_int {
extern "C" void DebugText_ClearFloatingText_NiNode_int(void* self, uint32_t value);

struct Cls {
    void** vtable;
    uint8_t unk08[0x20];
    void* ptr28;
};

extern "C" void DebugText_ClearFloatingText_NiAVObject_int(Cls* self, uint32_t value)
{
    if (self == nullptr) {
        return;
    }
    void* result = reinterpret_cast<void*(*)(Cls*)>(self->vtable[4])(self);
    if (result == nullptr) {
        result = self->ptr28;
        if (result == nullptr) {
            return;
        }
    }
    DebugText_ClearFloatingText_NiNode_int(result, value);
}
}   // namespace ns_DebugText_ClearFloatingText_NiAVObject_int

// @f4 0x14211bc70
namespace ns_DebugText_ClearFloatingText_NiNode_int {
// src: PC_PDB_2019 0x14211bc70

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();
};

template <class T>
struct BSAutoLockReadLockPolicy {
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

struct ListNode {
    void* item;
    ListNode* next;
};

struct NodeVTable {
    void* reserved[2];
    ListNode* (*GetList)(void* self);
};

struct PrintData {
    NodeVTable* vtable;
    uint64_t reserved0[2];
    void* child;
    uint64_t reserved1[2];
    int height;
};

struct TargetVTable {
    void* reserved[61];
    void (*RemoveChild)(void* self, void* child);
};

class NiNode {
public:
    TargetVTable* vtable;
    uint64_t reserved[3];
    void* printData;
};

struct PrintDataArray {
    void** items;
    uint64_t reserved0;
    uint32_t count;
    uint32_t reserved1;
    BSReadWriteLock lock;
};

class DebugText {
public:
    static void ClearFloatingText(NiNode* apTarget, int aiHeight);
};

extern ListNode DebugTextExtraData_ms_RTTI;

// Walks a node chain looking for the sentinel; the sentinel test is at the
// head of the loop and the null test guards the back edge.
static inline bool ContainsSentinel(ListNode* node, ListNode* sentinel)
{
    do {
        if (node == sentinel)
            return true;
        node = node->next;
    } while (node);
    return false;
}

// Removes the floating-text entries whose node list contains the sentinel;
// a negative height removes all entries.
void DebugText::ClearFloatingText(NiNode* apTarget, int aiHeight)
{
    ListNode* const sentinel = &DebugTextExtraData_ms_RTTI;
    uint16_t index = 0;

    for (;;) {
        PrintDataArray* array = (PrintDataArray*)apTarget->printData;
        if (!array)
            return;

        uint32_t count;
        {
            BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> guard(array->lock);
            count = array->count;
        }
        if (index >= (uint16_t)count)
            return;

        PrintData* data;
        PrintDataArray* current = (PrintDataArray*)apTarget->printData;
        if (current) {
            BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> guard(current->lock);
            data = (PrintData*)current->items[index];
        } else {
            data = 0;
        }
        ++index;
        if (!data)
            continue;

        ListNode* node = data->vtable->GetList(data);
        if (!node)
            continue;

        // Walk the list: test the sentinel at the head of the loop, advance at
        // the tail, and leave when the chain ends.
        if (!ContainsSentinel(node, sentinel))
            continue;

        if (aiHeight < 0) {
            apTarget->vtable->RemoveChild(apTarget, data->child);
            continue;
        }
        if (aiHeight != data->height)
            continue;
        apTarget->vtable->RemoveChild(apTarget, data->child);
        return;
    }
}
}   // namespace ns_DebugText_ClearFloatingText_NiNode_int

// @f4 0x14211bd90
namespace ns_DebugText_AddFloatingText {
class DebugText_AddFloatingText_Object
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();    virtual void Stop(); // 0x20
};

// Reasoned: stops the object, if any; always returns false.
bool DebugText_AddFloatingText(DebugText_AddFloatingText_Object* object)
{
    if (object)
        object->Stop();
    return false;
}
}   // namespace ns_DebugText_AddFloatingText

// @f4 0x14211bdc0
namespace ns_DebugText_GetFloatingText {
struct SpinLock;
void BSReadWriteLock_LockForRead(SpinLock* lock);
void BSReadWriteLock_UnlockRead(SpinLock* lock);

struct SpinLock
{
    uint32_t ownerThread;
    uint32_t lockCount;
};

struct ReadScope
{
    SpinLock* lock;

    void Enter(SpinLock* lock)
    {
        this->lock = lock;
        BSReadWriteLock_LockForRead(lock);
    }

    void Leave()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }
};

struct SceneType
{
    const char* name;
    const SceneType* base;
};

extern const SceneType DebugTextExtraData_ms_RTTI;

struct SceneChild
{
    virtual ~SceneChild();
    virtual void DeleteThis();
    virtual const SceneType* RuntimeType() const;

    uint32_t referenceCount;
    void* name;
    void* controller;
    void* parent;
    void* properties;
    uint32_t key;
    uint32_t value;

    bool IsType(const SceneType* expected) const
    {
        for (const SceneType* type = RuntimeType(); type; type = type->base)
        {
            if (type == expected)
                return true;
        }
        return false;
    }
};

struct ChildList
{
    SceneChild** entries;
    size_t capacity;
    uint32_t count;
    uint32_t allocationFlags;
    SpinLock lock;
};

struct SceneParent
{
    void* dispatch;
    void* name;
    void* controller;
    void* parent;
    ChildList* children;

    uint32_t ChildCount() const
    {
        ChildList* list = children;
        if (!list)
            return 0;
        ReadScope scope;
        scope.Enter(&list->lock);
        const uint32_t count = list->count;
        scope.Leave();
        return count;
    }

    SceneChild* ChildAt(uint16_t index) const
    {
        ChildList* list = children;
        if (list)
        {
            ReadScope scope;
            scope.Enter(&list->lock);
            SceneChild* child = list->entries[index];
            scope.Leave();
            return child;
        }
        return 0;
    }
};

SceneChild* DebugText_GetFloatingText(const SceneParent* parent, const void* searchContext, uint32_t key, uint32_t* value)
{
    if (!parent)
        return 0;

    uint16_t index = 0;
    SceneChild* result = 0;
    while (index < static_cast<uint16_t>(parent->ChildCount()))
    {
        SceneChild* child = parent->ChildAt(index);
        ++index;
        if (child && child->IsType(&DebugTextExtraData_ms_RTTI))
        {
            *value = child->value;
            result = child;
            if (key == child->key)
                break;
            result = 0;
        }
    }
    return result;
}
}   // namespace ns_DebugText_GetFloatingText

// @f4 0x14211c260
namespace ns_BSTArray_ForEach_lambda_dd3fcfe4 {
struct Item;
struct Context;

uint32_t lambda_dd3fcfe4_operator_call(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t BSTArray_ForEach_lambda_dd3fcfe4(ItemArray* items, Context* context)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = lambda_dd3fcfe4_operator_call(context, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_dd3fcfe4

// @f4 0x14211c2d0
namespace ns_BSTArray_DebugText_sPrintData_BSTArrayHeapAllocator_ctor {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* BSTArray_DebugText_sPrintData_BSTArrayHeapAllocator_ctor(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace ns_BSTArray_DebugText_sPrintData_BSTArrayHeapAllocator_ctor

// @f4 0x14211c340
namespace ns_Scaleform_Render_Color_ctor {
// Scaleform_Render_Color_ctor: returns its first register argument unchanged.
uint64_t Scaleform_Render_Color_ctor(uint64_t value)
{
    return value;
}
}   // namespace ns_Scaleform_Render_Color_ctor

// @f4 0x14211c4a0
namespace ns_Scaleform_GFx_DrawTextManager_TextParams_ctor_Scaleform_GFx_DrawTextManager_TextParams {
struct PropertyRecordStorage
{
    unsigned int identifier;
    unsigned int index;
    unsigned int type;
    unsigned int attributes;
    unsigned int count;
    unsigned int state;
    unsigned __int64 reference;
    unsigned char enabled;
    unsigned char visible;
    unsigned char active;
};

extern void Scaleform_String_ctor_Scaleform_String(unsigned __int64* destination, const unsigned __int64* source);

// src: reasoned name; copies property fields, its retained reference and three byte flags.
PropertyRecordStorage* CopyPropertyRecordStorage(
    PropertyRecordStorage* destination, const PropertyRecordStorage* source)
{
    destination->identifier = source->identifier;
    destination->index = source->index;
    destination->type = source->type;
    destination->attributes = source->attributes;
    destination->count = source->count;
    Scaleform_String_ctor_Scaleform_String(&destination->reference, &source->reference);
    destination->enabled = source->enabled;
    destination->visible = source->visible;
    destination->active = source->active;
    return destination;
}
}   // namespace ns_Scaleform_GFx_DrawTextManager_TextParams_ctor_Scaleform_GFx_DrawTextManager_TextParams

// @f4 0x14211c500
namespace ns_BSTArray_DebugText_sPrintData_BSTArrayHeapAllocator_dtor {
struct DebugText_sPrintData;  // DebugText::sPrintData
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<DebugText::sPrintData*, BSTArrayHeapAllocator>
struct DebugText_sPrintDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_DebugText_sPrintData_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void DebugText_sPrintDataPtrArray::BSTArray_DebugText_sPrintData_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_DebugText_sPrintData_BSTArrayHeapAllocator_dtor

// @f4 0x14211c720
namespace ns_DebugText_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class DebugText;

void DebugText_dtor(DebugText* object);  // DebugText's destructor

// src: RTTI (slot 0 of DebugText's vtable, .?AVDebugText@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(DebugText* object, unsigned int flags)
{
    DebugText_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_DebugText_scalar_deleting_dtor

// @f4 0x14211c780
namespace ns_DebugTextData_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void DebugTextData_dtor(void*, int);

void* DebugTextData_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    DebugTextData_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_DebugTextData_scalar_deleting_dtor

// @f4 0x14211c7e0
namespace ns_IDebugText_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AVIDebugText@@)
class IDebugText {
public:
    virtual ~IDebugText() {}
};

// src: RTTI (slot 0 of IDebugText's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(IDebugText* object, unsigned int flags)
{
    object->IDebugText::~IDebugText();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_IDebugText_scalar_deleting_dtor

// @f4 0x14211c830
namespace ns_BSTArray_DebugText_sPrintData_BSTArrayHeapAllocator_Add {
// The same machine code as BSTArray<BSTEventSink<AnimationDataCleanupEvent>*,BSTArrayHeapAllocator>::Add(BSTEventSink<AnimationDataCleanupEvent>*&) (0x14002e2d0); the declarations below are named after that copy's types.

struct BSTEventSinkAnimationDataCleanupEvent;  // BSTEventSink<AnimationDataCleanupEvent>

// BSTArray<BSTEventSink<AnimationDataCleanupEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAnimationDataCleanupEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_DebugText_sPrintData_BSTArrayHeapAllocator_Add(BSTEventSinkAnimationDataCleanupEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkAnimationDataCleanupEventPtrArray::BSTArray_DebugText_sPrintData_BSTArrayHeapAllocator_Add(BSTEventSinkAnimationDataCleanupEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkAnimationDataCleanupEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkAnimationDataCleanupEvent**>(data)[index]) BSTEventSinkAnimationDataCleanupEvent*(item);
    }
    return index;
}
}   // namespace ns_BSTArray_DebugText_sPrintData_BSTArrayHeapAllocator_Add

// @f4 0x14211c890
namespace ns_BSTArray_DebugText_sPrintData_BSTArrayHeapAllocator_AddUninitialized {
struct DebugText_sPrintData;  // DebugText::sPrintData

// BSTArray<DebugText::sPrintData*, BSTArrayHeapAllocator>
struct DebugText_sPrintDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t DebugText_sPrintDataPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(DebugText_sPrintData*));
}
}   // namespace ns_BSTArray_DebugText_sPrintData_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x14211c8d0
namespace ns_BSTArray_DebugText_sPrintData_BSTArrayHeapAllocator_Clear {
struct DebugText_sPrintData;  // DebugText::sPrintData

// BSTArray<DebugText::sPrintData*, BSTArrayHeapAllocator>
struct DebugText_sPrintDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void DebugText_sPrintDataPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_DebugText_sPrintData_BSTArrayHeapAllocator_Clear

// @f4 0x14211c900
namespace ns_DFALL_NiTListItem_DebugTextData_Deallocate {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void DFALL_NiTListItem_DebugTextData_Deallocate(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_DFALL_NiTListItem_DebugTextData_Deallocate

// @f4 0x14211c940
namespace ns_NiTPointerListBase_DeleteItem_NiTListItem_DebugTextData {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct NiTMap_TESFile_TESWorldSpace_OFFSET_DATA_DeleteItem_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void NiTPointerListBase_DeleteItem_NiTListItem_DebugTextData(void* self, NiTMap_TESFile_TESWorldSpace_OFFSET_DATA_DeleteItem_Struct* ptr)
{
    ptr->unk10 = 0;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, ptr, false);
}
}   // namespace ns_NiTPointerListBase_DeleteItem_NiTListItem_DebugTextData

// @f4 0x14211ca00
namespace ns_NiTPointerListBase_DFALL_NiTListItem_DebugTextData_DebugTextData_Remove {
struct DebugTextData;

typedef void* NiTListIterator;

template <class T>
class NiTListItem
{
public:
    NiTListItem* m_pkNext;      // 0x00
    NiTListItem* m_pkPrev;      // 0x08
    T m_element;                // 0x10
};

template <class T> class DFALL {};

template <class TheAllocator, class T>
class NiTPointerListBase
{
public:
    T Remove(const T& element);
    T RemovePos(NiTListIterator& kPos);

    NiTListIterator GetHeadPos() const { return m_pkHead; }
    T& GetNext(NiTListIterator& kPos) const
    {
        T& element = ((NiTListItem<T>*)kPos)->m_element;
        kPos = ((NiTListItem<T>*)kPos)->m_pkNext;
        return element;
    }
    NiTListIterator FindPos(const T& element, NiTListIterator kStart = 0) const
    {
        if (kStart == 0)
            kStart = GetHeadPos();
        while (kStart)
        {
            NiTListIterator kPos = kStart;
            if (element == GetNext(kStart))
                return kPos;
        }
        return 0;
    }

    NiTListItem<T>* m_pkHead;
};

typedef NiTPointerListBase<DFALL<NiTListItem<DebugTextData*> >, DebugTextData*> DebugTextList;

// src: PC_PDB_2019 0x14211ca00
template <>
DebugTextData* DebugTextList::Remove(DebugTextData* const& element)
{
    NiTListIterator kPos = FindPos(element);
    return kPos ? RemovePos(kPos) : element;
}
}   // namespace ns_NiTPointerListBase_DFALL_NiTListItem_DebugTextData_DebugTextData_Remove

// @f4 0x14211ca50
namespace ns_NiTPointerListBase_RemoveAll_DebugText {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

struct Node {
    Node* next;
    uint8_t unk08[8];
    void* unk10;
};

struct List {
    Node* head;
    void* unk08;
    uint32_t count;
};

void NiTPointerListBase_RemoveAll_DebugText(List* list)
{
    Node* next = list->head;
    while (next)
    {
        Node* node = next;
        next = next->next;
        node->unk10 = 0;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Instance_cbuffer.Deallocate(node, false);
    }
    list->count = 0;
    list->head = 0;
    list->unk08 = 0;
}
}   // namespace ns_NiTPointerListBase_RemoveAll_DebugText

// @f4 0x14211cad0
namespace ns_NiTPointerListBase_RemoveHead_DebugText {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct Node {
    Node* next;
    Node* prev;
    uint64_t unk10;
};

struct List {
    Node* head;
    Node* tail;
    uint32_t count;
};

extern "C" void* NiTPointerListBase_RemoveHead_DebugText(List* self)
{
    Node* node = self->head;
    Node* next = node->next;
    self->head = next;
    if (next != nullptr) {
        next->prev = nullptr;
    } else {
        self->tail = nullptr;
    }
    void* result = reinterpret_cast<void*>(node->unk10);
    node->unk10 = 0;
    if (MemoryManager_Instance_uiinitFence != 2U) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, false);
    --self->count;
    return result;
}
}   // namespace ns_NiTPointerListBase_RemoveHead_DebugText

// @f4 0x14211cb50
namespace ns_NiTPointerListBase_RemovePos_DebugText {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);

struct Node
{
    Node* next;       // 0x00
    Node* prev;       // 0x08
    void* value;                // 0x10
};

struct List
{
    Node* head;       // 0x00
    Node* tail;       // 0x08
    int count;                  // 0x10

    void* NiTPointerListBase_RemovePos_DebugText(Node** it);
};

void* NiTPointerListBase_RemoveHead_DebugText(List* list, Node** it);
void* NiTPointerListBase_RemoveTail_DebugText(List* list, Node** it);

static void FreeNode(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Deallocate(memory, false);
}

void* List::NiTPointerListBase_RemovePos_DebugText(Node** it)
{
    Node* node = *it;
    if (node == head)
    {
        *it = node->next;
        return NiTPointerListBase_RemoveHead_DebugText(this, it);
    }
    if (node == tail)
    {
        *it = 0;
        return NiTPointerListBase_RemoveTail_DebugText(this, it);
    }
    Node* prev = node->prev;
    Node* next = node->next;
    *it = next;
    if (prev)
        prev->next = next;
    if (next)
        next->prev = prev;
    void* value = node->value;
    node->value = 0;
    FreeNode(node);
    --count;
    return value;
}
}   // namespace ns_NiTPointerListBase_RemovePos_DebugText

// @f4 0x14211cc10
namespace ns_NiTPointerListBase_RemoveTail_DebugText {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct Node {
    Node* prev;
    Node* next;
    void* unk10;
};

struct List {
    Node* head;
    Node* tail;
    uint32_t count;
};

extern "C" void* NiTPointerListBase_RemoveTail_DebugText(List* self)
{
    Node* node = self->tail;
    Node* next = node->next;
    self->tail = next;
    if (next != nullptr) {
        next->prev = nullptr;
    } else {
        self->head = nullptr;
    }
    void* result = node->unk10;
    node->unk10 = nullptr;
    if (MemoryManager_Instance_uiinitFence != 2U) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, false);
    --self->count;
    return result;
}
}   // namespace ns_NiTPointerListBase_RemoveTail_DebugText

// @f4 0x14211ccc0
namespace ns_DebugText_SetCurrentLine {
// src: reasoned - assigns an indexed 32-bit slot after seventeen leading slots.
void SetIndexedDword(unsigned int* values, int index, unsigned int value)
{
    values[static_cast<__int64>(index) + 17] = value;
}
}   // namespace ns_DebugText_SetCurrentLine

// @f4 0x14211ccd0
namespace ns_Scaleform_Render_Color_SetRGBAFloat {
struct Object;

struct Object
{
	unsigned char u0;
	unsigned char u1;
	unsigned char u2;
	unsigned char u3;
};

void Scaleform_Render_Color_SetRGBAFloat(Object* apThis, float afArg1, float afArg2, float afArg3, float afArg4)
{
	apThis->u2 = (unsigned char)((__int64)(afArg1 * 255.0f));
	apThis->u1 = (unsigned char)((__int64)(afArg2 * 255.0f));
	apThis->u0 = (unsigned char)((__int64)(afArg3 * 255.0f));
	apThis->u3 = (unsigned char)((__int64)(afArg4 * 255.0f));
}
}   // namespace ns_Scaleform_Render_Color_SetRGBAFloat

// @f4 0x14211cd10
namespace ns_Scaleform_Render_Color_SetRGBFloat {
struct Object;

struct Object
{
	unsigned char u0;
	unsigned char u1;
	unsigned char u2;
};

void Scaleform_Render_Color_SetRGBFloat(Object* apThis, float afArg1, float afArg2, float afArg3)
{
	apThis->u2 = (unsigned char)((__int64)(afArg1 * 255.0f));
	apThis->u1 = (unsigned char)((__int64)(afArg2 * 255.0f));
	apThis->u0 = (unsigned char)((__int64)(afArg3 * 255.0f));
}
}   // namespace ns_Scaleform_Render_Color_SetRGBFloat

// @f4 0x14211cd40
namespace ns_Scaleform_Render_Rect_float_SetTopLeft {
// src: REASONED copies the observed fields in order.
void CopyDword0To0And4To4(uint32_t* dest, const uint32_t* src) {
    dest[0] = src[0];
    dest[1] = src[1];
}
}   // namespace ns_Scaleform_Render_Rect_float_SetTopLeft

// @f4 0x14211cd50
namespace ns_BSTArray_DebugText_sPrintData_BSTArrayHeapAllocator_begin {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* BSTArray_DebugText_sPrintData_BSTArrayHeapAllocator_begin(Source* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace ns_BSTArray_DebugText_sPrintData_BSTArrayHeapAllocator_begin

// @f4 0x14211cd70
namespace ns_BSTArray_DebugText_sPrintData_BSTArrayHeapAllocator_end {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* BSTArray_DebugText_sPrintData_BSTArrayHeapAllocator_end(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace ns_BSTArray_DebugText_sPrintData_BSTArrayHeapAllocator_end

// @f4 0x142b15ba0
namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_DebugText {
extern float Scaleform_Render_Matrix3x4_float_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Scaleform_Render_Matrix3x4_float_Identity[row][col] = 0.0f;
    Scaleform_Render_Matrix3x4_float_Identity[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[2][2] = 1.0f;
}
}   // namespace ns_init_Scaleform_Render_Matrix3x4_float_Identity_DebugText

// @f4 0x142b15bf0
namespace ns_init_DebugTextExtraData_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DebugTextExtraData_ms_RTTI;
extern TypeInfo NiExtraData_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the DebugTextExtraData type by name.  src: STRING "DebugTextExtraData"
void init_DebugTextExtraData_ms_RTTI()
{
    NiRTTI_ctor(&DebugTextExtraData_ms_RTTI, "DebugTextExtraData", &NiExtraData_ms_RTTI);
}
}   // namespace ns_init_DebugTextExtraData_ms_RTTI

// @f4 0x142b15d20
namespace ns_init_pDebugTextList {
extern unsigned char pDebugTextList[];
void DebugTextData_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_pDebugTextList();

void init_pDebugTextList()
{
    void* cur = pDebugTextList;
    int cur2 = 0xc7;
    do
    {
        DebugTextData_ctor(cur);
        cur = (uint8_t*)cur + 0x48;
        cur2 = cur2 - 1;
    } while ((cur2) >= 0);
    atexit_atonexit(atexit_pDebugTextList);
}
}   // namespace ns_init_pDebugTextList

// @f4 0x142c01600
namespace ns_atexit_pDebugTextList {
struct Element {
    char data[0x48];
};
extern Element pDebugTextList[200];
void DebugTextData_dtor(Element* element);  // destroys one element

// Destroys the 200 elements of the global array at 0x146578a30 at exit, last first.
void atexit_pDebugTextList()
{
    Element* element = pDebugTextList + 200;
    int count = 199;
    do {
        --element;
        DebugTextData_dtor(element);
    } while (--count >= 0);
}
}   // namespace ns_atexit_pDebugTextList
