#pragma once
// Small helper types of the bnet library
// (src: PC_PDB_2019: members, bases and the names of the methods; of the methods, those that the source uses).
#include "enums/bnet_BNetError.h"
#include "f4_common.h"
#include <algorithm>
#include <atomic>
#include <new>
#include <vector>
#include <windows.h>

namespace bnet {
// The functions the game hands to the library for its memory.
class Allocator
{
public:
    Allocator();
    Allocator(void* (*apAllocate)(size_t), void (*apDeallocate)(void*));
    Allocator(const Allocator& arOther);
    Allocator& operator=(const Allocator& arOther);

    bool IsSet() const { return allocate && deallocate; }
    void* Allocate(size_t auiSize) const { return allocate(auiSize); }
    void Deallocate(void* apMemory) const { deallocate(apMemory); }

private:
    void* (*allocate)(size_t);      // 0x0
    void (*deallocate)(void*);      // 0x8
};

enum class LoggerSeverity
{
    None,
    Trace,
    Debug,
    Info,
    Warning,
    Error,
    Critical,
};
enum class LoggerChannel;

class BdkMemoryLogT;

class Logger
{
public:
    enum class Detail
    {
        Normal,
        High,
    };

    static bool HasLogFct() { return s_logFct != nullptr; }
    template <class Channel> static void Log(LoggerSeverity aSeverity, const char* apFormat, ...);
    template <class Channel> static void Log(LoggerSeverity aSeverity, const wchar_t* apFormat, ...);

    static void Initialize(void (*apLogFct)(LoggerSeverity, LoggerChannel, const char*), LoggerSeverity aMinSeverity)
    {
        s_logFct = apLogFct;
        s_minSeverity = aMinSeverity;
    }

    static LoggerSeverity s_minSeverity;
    static Detail s_maxDetail;

private:
    static void (*s_logFct)(LoggerSeverity, LoggerChannel, const char*);
};

namespace _impl {
class UniquePtrFactory;

// Reports a condition that does not hold; true: stop in the debugger.
bool OnAssertFail(const char* apCondition, const char* apMessage, const char* apFile, int aiLine);

class Memory
{
public:
    enum class ErrorCode
    {
        Success = 0,
        ErrorAlreadyInitialized = 1
    };

    static ErrorCode Initialize(const Allocator& arAllocator)
    {
        if (s_initialized)
            return ErrorCode::ErrorAlreadyInitialized;
        s_allocator = arAllocator;
        s_initialized = true;
        return ErrorCode::Success;
    }

    static void* Allocate(size_t auiSize) { return s_allocator.Allocate(auiSize); }
    static void Deallocate(void* apMemory) { s_allocator.Deallocate(apMemory); }

    template <class T> static void Deleter(T* apObject)
    {
        if (apObject)
        {
            apObject->~T();
            Deallocate(apObject);
        }
    }

    template <class T> static T* New() { return new (Allocate(sizeof(T))) T(); }
    template <class T, class A1> static T* New(A1&& a1) { return new (Allocate(sizeof(T))) T(std::forward<A1>(a1)); }
    template <class T, class A1, class A2> static T* New(A1&& a1, A2&& a2)
    {
        return new (Allocate(sizeof(T))) T(std::forward<A1>(a1), std::forward<A2>(a2));
    }
    template <class T, class A1, class A2, class A3, class A4> static T* New(A1&& a1, A2&& a2, A3&& a3, A4&& a4)
    {
        return new (Allocate(sizeof(T))) T(std::forward<A1>(a1), std::forward<A2>(a2), std::forward<A3>(a3), std::forward<A4>(a4));
    }
    template <class T, class A1, class A2, class A3, class A4, class A5> static T* New(A1&& a1, A2&& a2, A3&& a3, A4&& a4, A5&& a5)
    {
        return new (Allocate(sizeof(T))) T(std::forward<A1>(a1), std::forward<A2>(a2), std::forward<A3>(a3), std::forward<A4>(a4), std::forward<A5>(a5));
    }
    template <class T, class A1, class A2, class A3, class A4, class A5, class A6, class A7>
    static T* New(A1&& a1, A2&& a2, A3&& a3, A4&& a4, A5&& a5, A6&& a6, A7&& a7)
    {
        return new (Allocate(sizeof(T))) T(std::forward<A1>(a1), std::forward<A2>(a2), std::forward<A3>(a3), std::forward<A4>(a4),
            std::forward<A5>(a5), std::forward<A6>(a6), std::forward<A7>(a7));
    }
    template <class T, class Argument> static T* PlacementNew(void* apPlace, const Argument& arArgument) { return new (apPlace) T(arArgument); }
    template <class T> static void Delete(T* apObject)
    {
        if (apObject)
        {
            apObject->~T();
            Deallocate(apObject);
        }
    }

private:
    static bool s_initialized;
    static Allocator s_allocator;
};
}

// An owning pointer with the function that frees the object.
template <class T> class UniquePtr
{
public:
    UniquePtr() : m_ptr(nullptr), m_deleter(nullptr) {}
    UniquePtr(UniquePtr&& aOther) : m_ptr(nullptr), m_deleter(nullptr) { swap(aOther); }
    // From a pointer to a derived class.
    template <class Other> UniquePtr(UniquePtr<Other>&& aOther)
        : m_ptr(aOther.m_ptr), m_deleter(reinterpret_cast<void (*)(T*)>(aOther.m_deleter))
    {
        aOther.m_ptr = nullptr;
        aOther.m_deleter = nullptr;
    }
    UniquePtr& operator=(UniquePtr&& aOther)
    {
        swap(aOther);
        aOther.reset();
        return *this;
    }
    ~UniquePtr() { reset(); }

    T* get() const { return m_ptr; }
    T* operator->() const { return m_ptr; }
    T& operator*() const { return *m_ptr; }
    void reset()
    {
        if (m_deleter)
            m_deleter(m_ptr);
        m_ptr = nullptr;
    }
    void swap(UniquePtr& arOther)
    {
        std::swap(m_deleter, arOther.m_deleter);
        std::swap(m_ptr, arOther.m_ptr);
    }

private:
    template <class Other> friend class UniquePtr;
    friend class _impl::UniquePtrFactory;

    UniquePtr(T* apObject, void (*apDeleter)(T*)) : m_ptr(apObject), m_deleter(apDeleter) {}
    UniquePtr(const UniquePtr& arOther);    // cannot be copied

    T* m_ptr;                  // 0x0
    void (*m_deleter)(T*);     // 0x8
};

namespace detail {
template <class T> class Optional
{
public:
    Optional() : m_hasData(false) {}
    template <class Value> explicit Optional(const Value& arValue) : m_hasData(true) { _impl::Memory::PlacementNew<T>(&m_data, arValue); }
    Optional(const Optional& arOther) : m_hasData(arOther.m_hasData)
    {
        if (arOther.m_hasData)
            _impl::Memory::PlacementNew<T>(&m_data, arOther.GetData());
    }
    ~Optional() { DestroyData(); }

    template <class Value> Optional& operator=(Value&& arrValue)
    {
        if (m_hasData)
        {
            GetRefData() = std::forward<Value>(arrValue);
        }
        else
        {
            _impl::Memory::PlacementNew<T>(&m_data, std::forward<Value>(arrValue));
            m_hasData = true;
        }
        return *this;
    }

    bool HasData() const { return m_hasData; }
    T& GetData() { return *reinterpret_cast<T*>(&m_data); }
    const T& GetData() const { return *reinterpret_cast<const T*>(&m_data); }

private:
    T& GetRefData()
    {
        if (!HasData() && _impl::OnAssertFail("HasData()", "Optional did not have valid data, fix the implementation!", __FILE__, __LINE__))
            __debugbreak();
        return const_cast<T&>(const_cast<const Optional*>(this)->GetRefData());
    }
    const T& GetRefData() const
    {
        if (!HasData() && _impl::OnAssertFail("HasData()", "Optional did not have valid data, fix the implementation!", __FILE__, __LINE__))
            __debugbreak();
        return *reinterpret_cast<const T*>(&m_data);
    }

    void DestroyData()
    {
        if (m_hasData)
        {
            GetData().~T();
            m_hasData = false;
        }
    }

    typename std::aligned_storage<sizeof(T), std::alignment_of<T>::value>::type m_data;
    bool m_hasData;
};
}

// A value that may be missing.
template <class T, bool> class Optional : public detail::Optional<T>
{
public:
    Optional() {}
    Optional(const T& arValue) : detail::Optional<T>(arValue) {}
    Optional(const Optional& arOther) : detail::Optional<T>(arOther) {}
    template <class Value> explicit Optional(const Value& arValue) : detail::Optional<T>(arValue) {}

    template <class Value> Optional& operator=(Value&& arrValue)
    {
        detail::Optional<T>::operator=(std::forward<Value>(arrValue));
        return *this;
    }
};

namespace _impl {
// The allocator of the library for the standard containers.
template <class T> class StdAllocator
{
public:
    typedef T value_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;
    template <class Other> struct rebind { typedef StdAllocator<Other> other; };

    StdAllocator() {}
    template <class Other> StdAllocator(const StdAllocator<Other>&) {}

    T* allocate(size_t auiCount) { return static_cast<T*>(Memory::Allocate(auiCount * sizeof(T))); }
    void deallocate(T* apMemory, size_t) { Memory::Deallocate(apMemory); }
    void construct(T* apObject, T&& aValue) { new (apObject) T(std::move(aValue)); }
    void destroy(T* apObject) { apObject->~T(); }
    size_t max_size() const { return static_cast<size_t>(-1) / sizeof(T); }
    bool operator==(const StdAllocator&) const { return true; }
    bool operator!=(const StdAllocator&) const { return false; }
};

template <class T> class Vector : public std::vector<T, StdAllocator<T> >
{
};

// A vector with room for Capacity elements of its own; only longer ones use the std::vector.
template <class T, size_t Capacity, bool Overflow, class Alloc> class FixedVector : private std::vector<T, Alloc>
{
    typedef std::vector<T, Alloc> Base;

public:
    FixedVector() : m_size(0) {}
    explicit FixedVector(size_t auiSize) : m_size(0) { resize(auiSize); }
    FixedVector(const FixedVector& arOther) : m_size(0) { *this = arOther; }
    ~FixedVector() { clear(); }

    FixedVector& operator=(const FixedVector& arOther)
    {
        clear();
        GetRefDynamicBuffer() = arOther.GetRefDynamicBuffer();
        if (!arOther.IsUsingDynamicBuffer())
        {
            for (size_t i = 0; i < arOther.m_size; ++i)
                new (StaticBuffer(i)) T(arOther.StaticBuffer()[i]);
        }
        m_size = arOther.m_size;
        return *this;
    }

    size_t size() const { return m_size; }
    size_t capacity() const { return IsUsingDynamicBuffer() ? GetRefDynamicBuffer().capacity() : Capacity; }
    void reserve(size_t auiCapacity)
    {
        if (IsOverflowEnabled() && auiCapacity > capacity())
            GetRefDynamicBuffer().reserve(auiCapacity);
    }
    const T* data() const { return IsUsingDynamicBuffer() ? GetRefDynamicBuffer().data() : StaticBuffer(); }
    T* data() { return IsUsingDynamicBuffer() ? GetRefDynamicBuffer().data() : StaticBuffer(0); }
    T* begin() { return data(); }
    const T* cbegin() const { return IsUsingDynamicBuffer() ? GetRefDynamicBuffer().data() : StaticBuffer(); }
    const T* cend() const;
    T* end() { return IsUsingDynamicBuffer() ? GetRefDynamicBuffer().data() + m_size : StaticBuffer(m_size); }
    T& operator[](size_t auiIndex) { return IsUsingDynamicBuffer() ? GetRefDynamicBuffer()[auiIndex] : *StaticBuffer(auiIndex); }
    void resize(size_t auiSize);
    void push_back(const T& arValue)
    {
        if (IsUsingDynamicBuffer())
        {
            GetRefDynamicBuffer().push_back(arValue);
            m_size = GetRefDynamicBuffer().size();
        }
        else
        {
            const size_t newSize = m_size + 1;
            if (IsOverflowEnabled() && newSize > Capacity)
            {
                CopyStaticToDynamic(newSize);
                GetRefDynamicBuffer().push_back(arValue);
                m_size = GetRefDynamicBuffer().size();
            }
            else
            {
                new (StaticBuffer(newSize - 1)) T(arValue);
                ++m_size;
            }
        }
    }
    void push_back(T&& aValue)
    {
        if (IsUsingDynamicBuffer())
        {
            GetRefDynamicBuffer().push_back(std::move(aValue));
            m_size = GetRefDynamicBuffer().size();
        }
        else
        {
            const size_t newSize = m_size + 1;
            if (IsOverflowEnabled() && newSize > Capacity)
            {
                CopyStaticToDynamic(newSize);
                GetRefDynamicBuffer().push_back(std::move(aValue));
                m_size = GetRefDynamicBuffer().size();
            }
            else
            {
                new (StaticBuffer(newSize - 1)) T(std::move(aValue));
                ++m_size;
            }
        }
    }
    T& back() { return (*this)[m_size - 1]; }
    void clear()
    {
        if (!IsUsingDynamicBuffer())
            ClearStaticBuffer();
        else
            GetRefDynamicBuffer().clear();
        m_size = 0;
    }

private:
    Base& GetRefDynamicBuffer() { return *this; }
    const Base& GetRefDynamicBuffer() const { return *this; }
    static bool IsOverflowEnabled() { return Overflow; }
    bool IsUsingDynamicBuffer() const { return !GetRefDynamicBuffer().empty(); }
    const T* StaticBuffer() const { return reinterpret_cast<const T*>(m_buffer); }
    T* StaticBuffer(size_t auiIndex) { return reinterpret_cast<T*>(m_buffer) + auiIndex; }
    void CopyStaticToDynamic(size_t auiCapacity)
    {
        GetRefDynamicBuffer().reserve(auiCapacity);
        for (size_t i = 0; i < m_size; ++i)
            GetRefDynamicBuffer().push_back(std::move(*StaticBuffer(i)));
        ClearStaticBuffer();
    }
    void ClearStaticBuffer()
    {
        for (size_t i = 0; i < m_size; ++i)
            StaticBuffer(i)->~T();
    }

    size_t m_size;                                 // 0x18
    unsigned char m_buffer[Capacity * sizeof(T)];    // 0x20
};

class StringUtil
{
public:
    static int Compare(const char* apLeft, const char* apRight, size_t auiLength);
    static size_t CodePointLength(const char* apText);
    static size_t CodePointLength(const wchar_t* apText);

    static size_t CharToWChar(wchar_t* apDestination, size_t auiCapacity, const char* apText, size_t auiLength);

    // Adds a character written as \uXXXX, perhaps in two halves; gives the number of characters read.
    template <class String> static size_t UTF16toUTF8(const char* const apText, size_t auiLength, String& arDestination);
};

namespace _detail {
// A string with room for Capacity characters of its own; only longer ones use the vector, if it has one (Dynamic).
template <class Character, size_t Capacity, bool Dynamic, bool, class Alloc> class FixedString
{
    struct FakeVector
    {
        void clear() {}
        void resize(size_t) {}
        size_t capacity() const { return 0; }
        Character* data() { return nullptr; }
        const Character* data() const { return nullptr; }
    };

public:
    FixedString() : m_length(0) { Reset(); }
    explicit FixedString(const Character* apText) : m_length(0)
    {
        Reset();
        Append(apText);
    }
    FixedString(const Character* apText, size_t auiLength) : m_length(0)
    {
        Reset();
        Append(apText, auiLength);
    }
    FixedString(const FixedString& arOther) : m_length(0)
    {
        Reset();
        Append(arOther.c_str(), arOther.m_length);
    }
    FixedString(FixedString&& arOther) : m_length(0)
    {
        Reset();
        if (arOther.IsUsingDynamicBuffer())
        {
            m_dynamicBuffer = std::move(arOther.m_dynamicBuffer);
            m_length = arOther.m_length;
        }
        else
        {
            Append(arOther.m_buffer, arOther.m_length);
        }
        arOther.clear();
    }

    FixedString& append(const Character* apText)
    {
        Append(apText);
        return *this;
    }
    FixedString& append(const Character* apText, size_t auiLength)
    {
        Append(apText, auiLength);
        return *this;
    }

    FixedString& format(const Character* apFormat, ...);

    void clear()
    {
        m_length = 0;
        Reset();
    }

    FixedString& operator=(FixedString&& arOther)
    {
        clear();
        if (arOther.IsUsingDynamicBuffer())
        {
            m_dynamicBuffer = std::move(arOther.m_dynamicBuffer);
            m_length = arOther.m_length;
        }
        else
        {
            Append(arOther.m_buffer, arOther.m_length);
        }
        arOther.clear();
        return *this;
    }

    FixedString& operator=(const Character* apText)
    {
        clear();
        Append(apText);
        return *this;
    }

    FixedString& operator+=(const Character* apText) { return append(apText); }
    FixedString& operator+=(const FixedString& arOther)
    {
        Append(arOther.c_str(), arOther.m_length);
        return *this;
    }

    // The longest text that has room now.
    size_t capacity() const { return IsUsingDynamicBuffer() ? m_dynamicBuffer.capacity() - 1 : Capacity - 1; }
    void resize(size_t auiLength)
    {
        if (IsUsingDynamicBuffer())
        {
            m_dynamicBuffer.resize(auiLength + 1);
            m_length = auiLength;
        }
        else if (auiLength > capacity())
        {
            m_dynamicBuffer.resize(auiLength + 1);
            memcpy(m_dynamicBuffer.data(), m_buffer, m_length + 1);    // for wide characters this is only the half
            m_length = auiLength;
        }
        else if (auiLength > m_length)
        {
            memset(m_buffer + m_length, 0, auiLength - m_length + 1);    // the same
            m_length = auiLength;
        }
        else
        {
            m_buffer[auiLength] = 0;
            m_length = auiLength;
        }
    }

    size_t length() const { return m_length; }
    Character* data() { return IsUsingDynamicBuffer() ? m_dynamicBuffer.data() : m_buffer; }
    const Character* c_str() const { return IsUsingDynamicBuffer() ? m_dynamicBuffer.data() : m_buffer; }

protected:
    void Reset()
    {
        m_buffer[0] = 0;
        m_dynamicBuffer.clear();
    }

    typename std::conditional<Dynamic, std::vector<Character, Alloc>, FakeVector>::type m_dynamicBuffer;
    size_t m_length;
    Character m_buffer[Capacity];

private:
    bool IsUsingDynamicBuffer() const { return m_dynamicBuffer.capacity() > 0; }
    void Append(const Character* apText)
    {
        Assert(apText != nullptr, "Appending FixedString with nullptr");
        if (apText)
            Append(apText, StringUtil::CodePointLength(apText));
    }
    void Append(const Character* apText, size_t auiLength)
    {
        if (apText)
        {
            if (auiLength)
            {
                const size_t newLength = m_length + auiLength;
                const bool wasUsingDynamicBuffer = IsUsingDynamicBuffer();
                if (wasUsingDynamicBuffer || newLength > capacity())
                {
                    m_dynamicBuffer.resize(newLength + 1);
                    if (!wasUsingDynamicBuffer)
                    {
                        Assert(false, "FixedString size exceeded original capacity, memory will be allocated");
                        memcpy(m_dynamicBuffer.data(), m_buffer, (m_length + 1) * sizeof(Character));
                        m_buffer[0] = 0;
                    }
                    memcpy(m_dynamicBuffer.data() + m_length, apText, auiLength * sizeof(Character));
                    m_dynamicBuffer.data()[newLength] = 0;
                    m_length = newLength;
                }
                else
                {
                    Assert(capacity() >= newLength, "Source is bigger than available space on buffer");
                    const size_t count = (std::min)(capacity() - m_length, auiLength);
                    memcpy(m_buffer + m_length, apText, count * sizeof(Character));
                    m_length += count;
                    m_buffer[m_length] = 0;
                }
            }
        }
        else
        {
            Assert(auiLength == 0, "Appending FixedString with nullptr");
        }
    }
    void Assert(bool abCondition, const char* apMessage)
    {
        if (!abCondition && Logger::HasLogFct() && Logger::s_minSeverity <= LoggerSeverity::Warning && Logger::s_maxDetail >= Logger::Detail::Normal)
            Logger::Log<BdkMemoryLogT>(LoggerSeverity::Warning,
                "FixedString Warning: %s\nAdd BNET_FIXED_STRING_ASSERTS preprocessor flag to trigger assert.", apMessage);
    }
};
}

template <size_t Capacity, bool A, bool B, class Alloc> class FixedString : public _detail::FixedString<char, Capacity, A, B, Alloc>
{
public:
    FixedString() {}
    FixedString(const char* apText) : _detail::FixedString<char, Capacity, A, B, Alloc>(apText) {}
    FixedString(const char* apText, size_t auiLength) : _detail::FixedString<char, Capacity, A, B, Alloc>(apText, auiLength) {}
    explicit FixedString(const wchar_t* apText) { Set(apText, StringUtil::CodePointLength(apText) + 1); }

    FixedString(FixedString&& arOther) : _detail::FixedString<char, Capacity, A, B, Alloc>(std::move(arOther)) {}
    FixedString(const FixedString& arOther) : _detail::FixedString<char, Capacity, A, B, Alloc>(arOther) {}

    FixedString& operator=(FixedString&& arOther)
    {
        _detail::FixedString<char, Capacity, A, B, Alloc>::operator=(std::move(arOther));
        return *this;
    }
    FixedString& operator=(const char* apText)
    {
        _detail::FixedString<char, Capacity, A, B, Alloc>::operator=(apText);
        return *this;
    }
    void Set(const wchar_t* apText, size_t auiLength);
};

template <size_t Capacity, bool A, bool B, class Alloc> class FixedWString : public _detail::FixedString<wchar_t, Capacity, A, B, Alloc>
{
public:
    FixedWString() {}
    explicit FixedWString(const char* apText) { Set(apText, StringUtil::CodePointLength(apText) + 1); }
    explicit FixedWString(const wchar_t* apText) : _detail::FixedString<wchar_t, Capacity, A, B, Alloc>(apText) {}
    FixedWString(FixedWString&& arOther) : _detail::FixedString<wchar_t, Capacity, A, B, Alloc>(std::move(arOther)) {}

    void Set(const char* apText, size_t auiLength)
    {
        clear();
        if (auiLength == 0)
            return;

        const _impl::FixedString<Capacity, A, B, StdAllocator<char> > text(apText, auiLength);
        const size_t length = StringUtil::CharToWChar(nullptr, 0, text.c_str(), auiLength);
        if (length == static_cast<size_t>(-1))
        {
            if (Logger::HasLogFct() && Logger::s_minSeverity <= LoggerSeverity::Error)
            {
                if (Logger::s_maxDetail >= Logger::Detail::High)
                    Logger::Log<BdkMemoryLogT>(LoggerSeverity::Error, "FixedString Error: StringUtil::CharToWChar() failed: Dump: %s", text.c_str());
                else
                    Logger::Log<BdkMemoryLogT>(LoggerSeverity::Error, "FixedString Error: StringUtil::CharToWChar() count failed");
            }
            return;
        }
        resize(length);
        if (StringUtil::CharToWChar(data(), length + 1, text.c_str(), auiLength) == static_cast<size_t>(-1))
        {
            if (Logger::HasLogFct() && Logger::s_minSeverity <= LoggerSeverity::Error)
            {
                if (Logger::s_maxDetail >= Logger::Detail::High)
                    Logger::Log<BdkMemoryLogT>(LoggerSeverity::Error, "FixedString Error: StringUtil::CharToWChar() failed: Dump: %s", text.c_str());
                else
                    Logger::Log<BdkMemoryLogT>(LoggerSeverity::Error, "FixedString Error: StringUtil::CharToWChar() failed");
            }
        }
    }
};

class Mutex
{
public:
    Mutex();
    ~Mutex();
    void lock();
    void unlock();

private:
    CRITICAL_SECTION m_criticalSection;
};

class RefCount
{
public:
    void AddRef() { ++m_counter; }
    void Release()
    {
        if (--m_counter <= 0)
            Memory::Delete(this);
    }

protected:
    friend class Memory;
    RefCount() { m_counter = 1; }
    virtual ~RefCount() {}

private:
    std::atomic<int> m_counter;    // 0x8
};

// A mutex that several objects keep alive together.
class SharedMutex : public RefCount
{
public:
    static SharedMutex* Create() { return Memory::New<SharedMutex>(); }

    void lock() { m_mutex.lock(); }
    void unlock() { m_mutex.unlock(); }

protected:
    friend class Memory;
    SharedMutex() {}
    virtual ~SharedMutex() {}

private:
    Mutex m_mutex;    // 0x10
};

// Holds a mutex, if there is one, until the end of the block.
template <class T> class ScopedMutex
{
public:
    explicit ScopedMutex(T* apMutex) : m_mutex(apMutex)
    {
        if (m_mutex)
            m_mutex->lock();
    }
    ~ScopedMutex()
    {
        if (m_mutex)
            m_mutex->unlock();
    }

private:
    T* m_mutex;
};


// Makes owning pointers.
class UniquePtrFactory
{
public:
    template <class T> static UniquePtr<T> Create(T* apObject) { return UniquePtr<T>(apObject, &Memory::Deleter<T>); }
    template <class To, class From> static UniquePtr<To> StaticCast(UniquePtr<From>&& aFrom);
};

class AsyncOperation
{
public:
    AsyncOperation();
    virtual void Cancel() = 0;
    virtual float GetProgress() const = 0;
    unsigned __int64 GetOperationId() const { return m_operationId; }

protected:
    virtual ~AsyncOperation() {}

private:
    unsigned __int64 m_operationId;    // 0x8
};

// Looks at an operation that may have ended already.
template <class T> class Observer
{
public:
    Observer() : m_observable(nullptr), m_mutex(nullptr) {}
    ~Observer() { Release(); }

    void Release();

private:
    T* m_observable;                     // 0x0
    unsigned __int64 m_terminationState;    // 0x8, a BNetError
    SharedMutex* m_mutex;                // 0x10
};

// An object that tells its observer when it ends.
template <class T, class Result> class Observable : public T
{
protected:
    Observable();
    virtual ~Observable() { Destroy(); }
    void SetTerminationState(Result aState) { m_terminationState = aState; }
    void StartDestruction() { Destroy(); }

private:
    void Destroy();

    Observer<Observable>* m_observer;    // 0x10
    SharedMutex* m_mutex;                // 0x18
    Result m_terminationState;           // 0x20
};
}

// Memory for objects that the library frees all at once.
class IHeap
{
public:
    virtual void* Allocate(size_t auiSize) = 0;
    virtual void Deallocate(void* apMemory) = 0;
};

// The elements of an array that belongs to somebody else.
template <class T> class ArrayView
{
public:
    ArrayView() : m_array(nullptr), m_size(0) {}
    ArrayView(const T* apArray, size_t auiSize) : m_array(apArray), m_size(auiSize) {}

    const T* begin() const { return m_array; }
    const T* end() const { return m_array + m_size; }
    size_t size() const { return m_size; }

private:
    const T* m_array;    // 0x0
    size_t m_size;       // 0x8
};

// What the caller keeps of an operation that runs in the background.
class AsyncOperationProxy
{
public:
    AsyncOperationProxy();
    AsyncOperationProxy(const AsyncOperationProxy& arOther);
    AsyncOperationProxy(AsyncOperationProxy&& arrOther);

    unsigned __int64 GetOperationId() const { return m_operationId; }

private:
    _impl::Observer<_impl::Observable<_impl::AsyncOperation, BNetError> > m_observer;    // 0x0
    unsigned __int64 m_operationId;                                                      // 0x18
};

// Text for the functions of the operating system, which are given wide characters.
template <size_t Capacity, bool A, bool B> class NetString : public _impl::FixedWString<Capacity, A, B, _impl::StdAllocator<wchar_t> >
{
public:
    NetString() {}
    NetString(const char* apText) : _impl::FixedWString<Capacity, A, B, _impl::StdAllocator<wchar_t> >(apText) {}
    NetString(const wchar_t* apText) : _impl::FixedWString<Capacity, A, B, _impl::StdAllocator<wchar_t> >(apText) {}
    NetString(NetString&& arOther) : _impl::FixedWString<Capacity, A, B, _impl::StdAllocator<wchar_t> >(std::move(arOther)) {}
};
}   // namespace bnet
