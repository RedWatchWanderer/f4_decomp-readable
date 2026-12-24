// Functions of bsmenu/components/BSGFxShaderFXTarget in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"

// @f4 0x1420f1770
namespace ns_BSGFxShaderFXTarget_ctor_Scaleform_GFx_Value {
namespace Scaleform {
namespace GFx {
class Movie;
class Value {
public:
    bool IsDisplayObject() const { return (Type & 0x8f) == 10; }
    ~Value();

private:
    class ObjectInterface;
    ObjectInterface* pObjectInterface;
    unsigned int Type;
    union ValueUnion {
        void* object;
        double number;
    } mValue;
    uint64_t DataAux;
};
}
}

extern "C" void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern "C" void BSTArrayBase_ctor(BSTArrayBase* array);

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray {
public:
    BSTArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    ~BSTArray();

private:
    Allocator allocator;
    BSTArrayBase base;
};

class BSGFxFunctionBase;
class UsesBSGFXFunctionHandler {
    BSTArray<BSGFxFunctionBase*> functions;
};

class BSGFxObject : public Scaleform::GFx::Value, public UsesBSGFXFunctionHandler {
public:
    bool HasMember(const char* name) const;
    bool GetMemberBool(const char* name) const;
};

class BSGFxDisplayObject {
public:
    struct DisplayObjectInit;
    BSGFxDisplayObject();
    BSGFxDisplayObject(const Scaleform::GFx::Value& parent, const char* name);
    BSGFxDisplayObject(const Scaleform::GFx::Movie& movie, const char* name);
    BSGFxDisplayObject(BSGFxDisplayObject& parent, const DisplayObjectInit& init);
    virtual ~BSGFxDisplayObject();

protected:
    BSGFxObject FlashObject;

private:
    BSGFxDisplayObject* parent;
    float width;
    float height;
};

enum BSEventNotifyControl { kContinue, kStop };

template <class Event>
class BSTEventSink;

template <class Event>
class BSTEventSource {
public:
    void RegisterSink(BSTEventSink<Event>* sink);
};

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(const Event&, BSTEventSource<Event>*) = 0;
};

class BSTGlobalEvent {
public:
    struct KillSDMEvent;
    class KillSDMEventSource : public BSTEventSource<KillSDMEvent> {};

    template <class Event>
    class EventSource : public BSTEventSink<KillSDMEvent> {
    public:
        explicit EventSource(KillSDMEventSource* shutdownSource);
        BSEventNotifyControl ProcessEvent(const KillSDMEvent&, BSTEventSource<KillSDMEvent>*) override;

    private:
        void* singletonRegistration;

    public:
        BSTEventSource<Event> source;

    private:
        unsigned char eventSourceStorage[0x57];
    };

    void* singletonState[2];
    KillSDMEventSource shutdownSource;
};

struct ApplyColorUpdateEvent;
extern BSTGlobalEvent* BSTSingletonSDMBase_pinstanceS_8;
extern BSTGlobalEvent::EventSource<ApplyColorUpdateEvent>* BSTSingletonSDMBase_pinstanceS_355;
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_222[];

enum HUDColorTypes { kNoHUDColor };
enum BackgroundColorTypes { kNoBackgroundColor, kShadedBackground };

struct UIShaderColors {
    UIShaderColors()
        : horizontalRange(0), verticalRange(0), backgroundRedGreen(0), backgroundBlueAlpha(0),
          multiplierRedGreen(0), multiplierBlueAlpha(0), alpha(1.0f), flags(0) {}

    uint64_t horizontalRange;
    uint64_t verticalRange;
    uint64_t backgroundRedGreen;
    uint64_t backgroundBlueAlpha;
    uint64_t multiplierRedGreen;
    uint64_t multiplierBlueAlpha;
    float alpha;
    unsigned int flags;
};

class BSGFxShaderFXTarget : public BSGFxDisplayObject, public BSTEventSink<ApplyColorUpdateEvent> {
public:
    explicit BSGFxShaderFXTarget(const Scaleform::GFx::Value& arFlashObject);
    BSGFxShaderFXTarget(const Scaleform::GFx::Value& parent, const char* name);
    BSGFxShaderFXTarget(const Scaleform::GFx::Movie& movie, const char* name);
    BSGFxShaderFXTarget(BSGFxDisplayObject& parent, const DisplayObjectInit& init);
    ~BSGFxShaderFXTarget() override;
    BSEventNotifyControl ProcessEvent(const ApplyColorUpdateEvent&, BSTEventSource<ApplyColorUpdateEvent>*) override;
    void EnableShadedBackground(BackgroundColorTypes type, float alpha);

private:
    UIShaderColors ShaderFX;
    BSTArray<BSGFxShaderFXTarget*> ShaderFXObjectsA;
    HUDColorTypes eHUDColorType;
    BackgroundColorTypes eBackgroundColorType;
};

// src: PC_PDB_2019 0x1420f1770
BSGFxShaderFXTarget::BSGFxShaderFXTarget(const Scaleform::GFx::Value& arFlashObject)
    : BSGFxDisplayObject(), eHUDColorType(kNoHUDColor), eBackgroundColorType(kNoBackgroundColor) {
    if (FlashObject.IsDisplayObject() && FlashObject.HasMember("bUseShadedBackground") &&
        FlashObject.GetMemberBool("bUseShadedBackground")) {
        EnableShadedBackground(kShadedBackground, 1.0f);
    }

    typedef BSTGlobalEvent::EventSource<ApplyColorUpdateEvent> ColorUpdateSource;
    if (!BSTSingletonSDMBase_pinstanceS_355) {
        BSTSingletonSDMBase_pinstanceS_355 = new (BSTSingletonSDMOpStaticBuffer_cBuffer_222) ColorUpdateSource(&BSTSingletonSDMBase_pinstanceS_8->shutdownSource);
    }
    BSTSingletonSDMBase_pinstanceS_355->source.RegisterSink(this);
}
}   // namespace ns_BSGFxShaderFXTarget_ctor_Scaleform_GFx_Value

// @f4 0x1420f1890
namespace ns_BSGFxShaderFXTarget_ctor_Scaleform_GFx_Value_char {
namespace Scaleform {
namespace GFx {
class Movie;
class Value {
public:
    bool IsDisplayObject() const { return (Type & 0x8f) == 10; }
    ~Value();

private:
    class ObjectInterface;
    ObjectInterface* pObjectInterface;
    unsigned int Type;
    union ValueUnion {
        void* object;
        double number;
    } mValue;
    uint64_t DataAux;
};
}
}

extern "C" void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern "C" void BSTArrayBase_ctor(BSTArrayBase* array);

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray {
public:
    BSTArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    ~BSTArray();

private:
    Allocator allocator;
    BSTArrayBase base;
};

class BSGFxFunctionBase;
class UsesBSGFXFunctionHandler {
    BSTArray<BSGFxFunctionBase*> functions;
};

class BSGFxObject : public Scaleform::GFx::Value, public UsesBSGFXFunctionHandler {
public:
    bool HasMember(const char* name) const;
    bool GetMemberBool(const char* name) const;
};

class BSGFxDisplayObject {
public:
    struct DisplayObjectInit;
    BSGFxDisplayObject();
    BSGFxDisplayObject(const Scaleform::GFx::Value& parent, const char* name);
    BSGFxDisplayObject(const Scaleform::GFx::Movie& movie, const char* name);
    BSGFxDisplayObject(BSGFxDisplayObject& parent, const DisplayObjectInit& init);
    virtual ~BSGFxDisplayObject();

protected:
    BSGFxObject FlashObject;

private:
    BSGFxDisplayObject* parent;
    float width;
    float height;
};

enum BSEventNotifyControl { kContinue, kStop };

template <class Event>
class BSTEventSink;

template <class Event>
class BSTEventSource {
public:
    void RegisterSink(BSTEventSink<Event>* sink);
};

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(const Event&, BSTEventSource<Event>*) = 0;
};

class BSTGlobalEvent {
public:
    struct KillSDMEvent;
    class KillSDMEventSource : public BSTEventSource<KillSDMEvent> {};

    template <class Event>
    class EventSource : public BSTEventSink<KillSDMEvent> {
    public:
        explicit EventSource(KillSDMEventSource* shutdownSource);
        BSEventNotifyControl ProcessEvent(const KillSDMEvent&, BSTEventSource<KillSDMEvent>*) override;

    private:
        void* singletonRegistration;

    public:
        BSTEventSource<Event> source;

    private:
        unsigned char eventSourceStorage[0x57];
    };

    void* singletonState[2];
    KillSDMEventSource shutdownSource;
};

struct ApplyColorUpdateEvent;
extern BSTGlobalEvent* BSTSingletonSDMBase_pinstanceS_8;
extern BSTGlobalEvent::EventSource<ApplyColorUpdateEvent>* BSTSingletonSDMBase_pinstanceS_355;
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_222[];

enum HUDColorTypes { kNoHUDColor };
enum BackgroundColorTypes { kNoBackgroundColor, kShadedBackground };

struct UIShaderColors {
    UIShaderColors()
        : horizontalRange(0), verticalRange(0), backgroundRedGreen(0), backgroundBlueAlpha(0),
          multiplierRedGreen(0), multiplierBlueAlpha(0), alpha(1.0f), flags(0) {}

    uint64_t horizontalRange;
    uint64_t verticalRange;
    uint64_t backgroundRedGreen;
    uint64_t backgroundBlueAlpha;
    uint64_t multiplierRedGreen;
    uint64_t multiplierBlueAlpha;
    float alpha;
    unsigned int flags;
};

class BSGFxShaderFXTarget : public BSGFxDisplayObject, public BSTEventSink<ApplyColorUpdateEvent> {
public:
    explicit BSGFxShaderFXTarget(const Scaleform::GFx::Value& arFlashObject);
    BSGFxShaderFXTarget(const Scaleform::GFx::Value& parent, const char* name);
    BSGFxShaderFXTarget(const Scaleform::GFx::Movie& movie, const char* name);
    BSGFxShaderFXTarget(BSGFxDisplayObject& parent, const DisplayObjectInit& init);
    ~BSGFxShaderFXTarget() override;
    BSEventNotifyControl ProcessEvent(const ApplyColorUpdateEvent&, BSTEventSource<ApplyColorUpdateEvent>*) override;
    void EnableShadedBackground(BackgroundColorTypes type, float alpha);

private:
    UIShaderColors ShaderFX;
    BSTArray<BSGFxShaderFXTarget*> ShaderFXObjectsA;
    HUDColorTypes eHUDColorType;
    BackgroundColorTypes eBackgroundColorType;
};

// src: PC_PDB_2019 0x1420f1890
BSGFxShaderFXTarget::BSGFxShaderFXTarget(const Scaleform::GFx::Value& parent, const char* name)
    : BSGFxDisplayObject(parent, name), eHUDColorType(kNoHUDColor), eBackgroundColorType(kNoBackgroundColor) {
    if (FlashObject.IsDisplayObject() && FlashObject.HasMember("bUseShadedBackground") &&
        FlashObject.GetMemberBool("bUseShadedBackground")) {
        EnableShadedBackground(kShadedBackground, 1.0f);
    }

    typedef BSTGlobalEvent::EventSource<ApplyColorUpdateEvent> ColorUpdateSource;
    if (!BSTSingletonSDMBase_pinstanceS_355) {
        BSTSingletonSDMBase_pinstanceS_355 = new (BSTSingletonSDMOpStaticBuffer_cBuffer_222) ColorUpdateSource(&BSTSingletonSDMBase_pinstanceS_8->shutdownSource);
    }
    BSTSingletonSDMBase_pinstanceS_355->source.RegisterSink(this);
}
}   // namespace ns_BSGFxShaderFXTarget_ctor_Scaleform_GFx_Value_char

// @f4 0x1420f19b0
namespace ns_BSGFxShaderFXTarget_ctor_Scaleform_GFx_Movie_char {
namespace Scaleform {
namespace GFx {
class Movie;
class Value {
public:
    bool IsDisplayObject() const { return (Type & 0x8f) == 10; }
    ~Value();

private:
    class ObjectInterface;
    ObjectInterface* pObjectInterface;
    unsigned int Type;
    union ValueUnion {
        void* object;
        double number;
    } mValue;
    uint64_t DataAux;
};
}
}

extern "C" void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern "C" void BSTArrayBase_ctor(BSTArrayBase* array);

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray {
public:
    BSTArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    ~BSTArray();

private:
    Allocator allocator;
    BSTArrayBase base;
};

class BSGFxFunctionBase;
class UsesBSGFXFunctionHandler {
    BSTArray<BSGFxFunctionBase*> functions;
};

class BSGFxObject : public Scaleform::GFx::Value, public UsesBSGFXFunctionHandler {
public:
    bool HasMember(const char* name) const;
    bool GetMemberBool(const char* name) const;
};

class BSGFxDisplayObject {
public:
    struct DisplayObjectInit;
    BSGFxDisplayObject();
    BSGFxDisplayObject(const Scaleform::GFx::Value& parent, const char* name);
    BSGFxDisplayObject(const Scaleform::GFx::Movie& movie, const char* name);
    BSGFxDisplayObject(BSGFxDisplayObject& parent, const DisplayObjectInit& init);
    virtual ~BSGFxDisplayObject();

protected:
    BSGFxObject FlashObject;

private:
    BSGFxDisplayObject* parent;
    float width;
    float height;
};

enum BSEventNotifyControl { kContinue, kStop };

template <class Event>
class BSTEventSink;

template <class Event>
class BSTEventSource {
public:
    void RegisterSink(BSTEventSink<Event>* sink);
};

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(const Event&, BSTEventSource<Event>*) = 0;
};

class BSTGlobalEvent {
public:
    struct KillSDMEvent;
    class KillSDMEventSource : public BSTEventSource<KillSDMEvent> {};

    template <class Event>
    class EventSource : public BSTEventSink<KillSDMEvent> {
    public:
        explicit EventSource(KillSDMEventSource* shutdownSource);
        BSEventNotifyControl ProcessEvent(const KillSDMEvent&, BSTEventSource<KillSDMEvent>*) override;

    private:
        void* singletonRegistration;

    public:
        BSTEventSource<Event> source;

    private:
        unsigned char eventSourceStorage[0x57];
    };

    void* singletonState[2];
    KillSDMEventSource shutdownSource;
};

struct ApplyColorUpdateEvent;
extern BSTGlobalEvent* BSTSingletonSDMBase_pinstanceS_8;
extern BSTGlobalEvent::EventSource<ApplyColorUpdateEvent>* BSTSingletonSDMBase_pinstanceS_355;
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_222[];

enum HUDColorTypes { kNoHUDColor };
enum BackgroundColorTypes { kNoBackgroundColor, kShadedBackground };

struct UIShaderColors {
    UIShaderColors()
        : horizontalRange(0), verticalRange(0), backgroundRedGreen(0), backgroundBlueAlpha(0),
          multiplierRedGreen(0), multiplierBlueAlpha(0), alpha(1.0f), flags(0) {}

    uint64_t horizontalRange;
    uint64_t verticalRange;
    uint64_t backgroundRedGreen;
    uint64_t backgroundBlueAlpha;
    uint64_t multiplierRedGreen;
    uint64_t multiplierBlueAlpha;
    float alpha;
    unsigned int flags;
};

class BSGFxShaderFXTarget : public BSGFxDisplayObject, public BSTEventSink<ApplyColorUpdateEvent> {
public:
    explicit BSGFxShaderFXTarget(const Scaleform::GFx::Value& arFlashObject);
    BSGFxShaderFXTarget(const Scaleform::GFx::Value& parent, const char* name);
    BSGFxShaderFXTarget(const Scaleform::GFx::Movie& movie, const char* name);
    BSGFxShaderFXTarget(BSGFxDisplayObject& parent, const DisplayObjectInit& init);
    ~BSGFxShaderFXTarget() override;
    BSEventNotifyControl ProcessEvent(const ApplyColorUpdateEvent&, BSTEventSource<ApplyColorUpdateEvent>*) override;
    void EnableShadedBackground(BackgroundColorTypes type, float alpha);

private:
    UIShaderColors ShaderFX;
    BSTArray<BSGFxShaderFXTarget*> ShaderFXObjectsA;
    HUDColorTypes eHUDColorType;
    BackgroundColorTypes eBackgroundColorType;
};

// src: PC_PDB_2019 0x1420f19b0
BSGFxShaderFXTarget::BSGFxShaderFXTarget(const Scaleform::GFx::Movie& movie, const char* name)
    : BSGFxDisplayObject(movie, name), eHUDColorType(kNoHUDColor), eBackgroundColorType(kNoBackgroundColor) {
    if (FlashObject.IsDisplayObject() && FlashObject.HasMember("bUseShadedBackground") &&
        FlashObject.GetMemberBool("bUseShadedBackground")) {
        EnableShadedBackground(kShadedBackground, 1.0f);
    }

    typedef BSTGlobalEvent::EventSource<ApplyColorUpdateEvent> ColorUpdateSource;
    if (!BSTSingletonSDMBase_pinstanceS_355) {
        BSTSingletonSDMBase_pinstanceS_355 = new (BSTSingletonSDMOpStaticBuffer_cBuffer_222) ColorUpdateSource(&BSTSingletonSDMBase_pinstanceS_8->shutdownSource);
    }
    BSTSingletonSDMBase_pinstanceS_355->source.RegisterSink(this);
}
}   // namespace ns_BSGFxShaderFXTarget_ctor_Scaleform_GFx_Movie_char

// @f4 0x1420f1ad0
namespace ns_BSGFxShaderFXTarget_ctor_BSGFxDisplayObject_BSGFxDisplayObject_DisplayObjectInit {
namespace Scaleform {
namespace GFx {
class Movie;
class Value {
public:
    bool IsDisplayObject() const { return (Type & 0x8f) == 10; }
    ~Value();

private:
    class ObjectInterface;
    ObjectInterface* pObjectInterface;
    unsigned int Type;
    union ValueUnion {
        void* object;
        double number;
    } mValue;
    uint64_t DataAux;
};
}
}

extern "C" void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern "C" void BSTArrayBase_ctor(BSTArrayBase* array);

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray {
public:
    BSTArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    ~BSTArray();

private:
    Allocator allocator;
    BSTArrayBase base;
};

class BSGFxFunctionBase;
class UsesBSGFXFunctionHandler {
    BSTArray<BSGFxFunctionBase*> functions;
};

class BSGFxObject : public Scaleform::GFx::Value, public UsesBSGFXFunctionHandler {
public:
    bool HasMember(const char* name) const;
    bool GetMemberBool(const char* name) const;
};

class BSGFxDisplayObject {
public:
    struct DisplayObjectInit;
    BSGFxDisplayObject();
    BSGFxDisplayObject(const Scaleform::GFx::Value& parent, const char* name);
    BSGFxDisplayObject(const Scaleform::GFx::Movie& movie, const char* name);
    BSGFxDisplayObject(BSGFxDisplayObject& parent, const DisplayObjectInit& init);
    virtual ~BSGFxDisplayObject();

protected:
    BSGFxObject FlashObject;

private:
    BSGFxDisplayObject* parent;
    float width;
    float height;
};

enum BSEventNotifyControl { kContinue, kStop };

template <class Event>
class BSTEventSink;

template <class Event>
class BSTEventSource {
public:
    void RegisterSink(BSTEventSink<Event>* sink);
};

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(const Event&, BSTEventSource<Event>*) = 0;
};

class BSTGlobalEvent {
public:
    struct KillSDMEvent;
    class KillSDMEventSource : public BSTEventSource<KillSDMEvent> {};

    template <class Event>
    class EventSource : public BSTEventSink<KillSDMEvent> {
    public:
        explicit EventSource(KillSDMEventSource* shutdownSource);
        BSEventNotifyControl ProcessEvent(const KillSDMEvent&, BSTEventSource<KillSDMEvent>*) override;

    private:
        void* singletonRegistration;

    public:
        BSTEventSource<Event> source;

    private:
        unsigned char eventSourceStorage[0x57];
    };

    void* singletonState[2];
    KillSDMEventSource shutdownSource;
};

struct ApplyColorUpdateEvent;
extern BSTGlobalEvent* BSTSingletonSDMBase_pinstanceS_8;
extern BSTGlobalEvent::EventSource<ApplyColorUpdateEvent>* BSTSingletonSDMBase_pinstanceS_355;
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_222[];

enum HUDColorTypes { kNoHUDColor };
enum BackgroundColorTypes { kNoBackgroundColor, kShadedBackground };

struct UIShaderColors {
    UIShaderColors()
        : horizontalRange(0), verticalRange(0), backgroundRedGreen(0), backgroundBlueAlpha(0),
          multiplierRedGreen(0), multiplierBlueAlpha(0), alpha(1.0f), flags(0) {}

    uint64_t horizontalRange;
    uint64_t verticalRange;
    uint64_t backgroundRedGreen;
    uint64_t backgroundBlueAlpha;
    uint64_t multiplierRedGreen;
    uint64_t multiplierBlueAlpha;
    float alpha;
    unsigned int flags;
};

class BSGFxShaderFXTarget : public BSGFxDisplayObject, public BSTEventSink<ApplyColorUpdateEvent> {
public:
    explicit BSGFxShaderFXTarget(const Scaleform::GFx::Value& arFlashObject);
    BSGFxShaderFXTarget(const Scaleform::GFx::Value& parent, const char* name);
    BSGFxShaderFXTarget(const Scaleform::GFx::Movie& movie, const char* name);
    BSGFxShaderFXTarget(BSGFxDisplayObject& parent, const DisplayObjectInit& init);
    ~BSGFxShaderFXTarget() override;
    BSEventNotifyControl ProcessEvent(const ApplyColorUpdateEvent&, BSTEventSource<ApplyColorUpdateEvent>*) override;
    void EnableShadedBackground(BackgroundColorTypes type, float alpha);

private:
    UIShaderColors ShaderFX;
    BSTArray<BSGFxShaderFXTarget*> ShaderFXObjectsA;
    HUDColorTypes eHUDColorType;
    BackgroundColorTypes eBackgroundColorType;
};

// src: PC_PDB_2019 0x1420f1ad0
BSGFxShaderFXTarget::BSGFxShaderFXTarget(BSGFxDisplayObject& parent, const DisplayObjectInit& init)
    : BSGFxDisplayObject(parent, init), eHUDColorType(kNoHUDColor), eBackgroundColorType(kNoBackgroundColor) {
    if (FlashObject.IsDisplayObject() && FlashObject.HasMember("bUseShadedBackground") &&
        FlashObject.GetMemberBool("bUseShadedBackground")) {
        EnableShadedBackground(kShadedBackground, 1.0f);
    }

    typedef BSTGlobalEvent::EventSource<ApplyColorUpdateEvent> ColorUpdateSource;
    if (!BSTSingletonSDMBase_pinstanceS_355) {
        BSTSingletonSDMBase_pinstanceS_355 = new (BSTSingletonSDMOpStaticBuffer_cBuffer_222) ColorUpdateSource(&BSTSingletonSDMBase_pinstanceS_8->shutdownSource);
    }
    BSTSingletonSDMBase_pinstanceS_355->source.RegisterSink(this);
}
}   // namespace ns_BSGFxShaderFXTarget_ctor_BSGFxDisplayObject_BSGFxDisplayObject_DisplayObjectInit

// @f4 0x1420f1f40
namespace ns_BSGFxShaderFXTarget_SetGameColors {
struct ColorSettings {
    float values[24];
};

struct SendFlag {
    uint8_t value;
};

struct EventSinkList {
    uint8_t state[0x10];
};

namespace BSTGlobalEvent {
template <class Event>
struct EventSource {
    EventSource(void* owner);
    void* operator new(size_t, void* where) { return where; }
    void operator delete(void*, void*) {}
    uint8_t unk00[0x10];
    EventSinkList sinks;        // +0x10
};
}

struct ApplyColorUpdateEvent;

extern __declspec(align(16)) ColorSettings BSGFxShaderFXTarget_GameColors;
extern BSTGlobalEvent::EventSource<ApplyColorUpdateEvent>* BSTSingletonSDMBase_pinstanceS_355;
extern uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_222[];
extern uint8_t* BSTSingletonSDMBase_pinstanceS_8;
void BSTEventSource_ApplyColorUpdateEvent_Notify(EventSinkList* sinks, SendFlag* flag);


void BSGFxShaderFXTarget_SetGameColors(const ColorSettings* settings)
{
    SendFlag flag = SendFlag();
    BSGFxShaderFXTarget_GameColors = *settings;
    BSTGlobalEvent::EventSource<ApplyColorUpdateEvent>* source = BSTSingletonSDMBase_pinstanceS_355;
    if (!source) {
        source = new (BSTSingletonSDMOpStaticBuffer_cBuffer_222) BSTGlobalEvent::EventSource<ApplyColorUpdateEvent>(BSTSingletonSDMBase_pinstanceS_8 + 0x10);
        BSTSingletonSDMBase_pinstanceS_355 = source;
    }
    BSTEventSource_ApplyColorUpdateEvent_Notify(&source->sinks, &flag);
}
}   // namespace ns_BSGFxShaderFXTarget_SetGameColors

// @f4 0x1420f33c0
namespace ns_BSTGlobalEvent_EventSource_ApplyColorUpdateEvent_ctor {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
struct ApplyColorUpdateEvent;

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual int ProcessEvent(const Event& event, void* source);
};

struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<ApplyColorUpdateEvent>* BSTSingletonSDMBase_pinstanceS_355;

struct EventSinkArray {
    EventSinkArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct EventSourceLock {
    EventSourceLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

template <class Event>
struct BSTEventSource {
    BSTEventSource() : notifying(false) {}

    EventSourceLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

namespace BSTGlobalEvent {
    template <>
    class EventSource<ApplyColorUpdateEvent> : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<ApplyColorUpdateEvent> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_355 = static_cast<BSTGlobalEvent::EventSource<ApplyColorUpdateEvent>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<ApplyColorUpdateEvent>::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_ApplyColorUpdateEvent_ctor
