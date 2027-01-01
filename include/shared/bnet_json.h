#pragma once
// The values of a JSON text as a tree of nodes
// (src: PC_PDB_2019: names, methods; layouts from the constructors and the getters, the members' names are guessed).
#include "shared/bnet_types.h"

namespace bnet {
// A piece of a text that belongs to somebody else.
template <class Character> class BasicSubString
{
public:
    BasicSubString() : m_text(nullptr), m_length(0) {}
    BasicSubString(const Character* apText, size_t auiLength) : m_text(apText), m_length(auiLength) {}
    BasicSubString(const BasicSubString& arOther) : m_text(arOther.m_text), m_length(arOther.m_length) {}

    const Character* begin() const { return m_text; }
    size_t size() const { return m_length; }

protected:
    const Character* m_text;
    size_t m_length;
};

class JsonSubString : public BasicSubString<char>
{
public:
    JsonSubString() {}
    explicit JsonSubString(const BasicSubString<char>& arText) : BasicSubString<char>(arText) {}

    void Set(const char* apText, size_t auiLength)
    {
        m_text = apText;
        m_length = auiLength;
    }

    _impl::FixedString<128, true, true, _impl::StdAllocator<char> > str() const
    {
        return _impl::FixedString<128, true, true, _impl::StdAllocator<char> >(m_text, m_length);
    }
    // The text without the escape characters.
    template <class String> String str() const;
    template <class String> void CopyTo(String& arDestination) const;

private:
    static char GetSpecialChar(char aCharacter);
};

// Adds the text without the escape characters.
template <class String> void JsonSubString::CopyTo(String& arDestination) const
{
    bool escaped = false;
    const char* const end = m_text + m_length;
    for (const char* text = m_text; text != end; ++text)
    {
        char character;
        if (escaped)
        {
            if (*text == 'u')
            {
                // \uXXXX, perhaps followed by the second half of a pair
                text = text - 2 + _impl::StringUtil::UTF16toUTF8(text - 1, 6, arDestination);
                escaped = false;
                continue;
            }
            escaped = false;
            character = GetSpecialChar(*text);
        }
        else
        {
            if (*text == '\\')
            {
                escaped = true;
                continue;
            }
            character = *text;
        }
        arDestination.append(&character, 1);
    }
}

template <class String> String JsonSubString::str() const
{
    String text;
    CopyTo(text);
    return text;
}

template <class T> class CustomArrayAllocator
{
public:
    CustomArrayAllocator() : m_heap(nullptr) {}
    CustomArrayAllocator(IHeap* apHeap) : m_heap(apHeap) {}

    T* NewArray(size_t auiCount);
    void DeleteArray(T* apElements, size_t auiCount);

private:
    IHeap* m_heap;
};

namespace _impl {
template <class T, class Allocator> class Array
{
public:
    Array() : m_size(0), m_elements(nullptr) {}
    Array(Array&& aOther) : m_allocator(aOther.m_allocator), m_size(aOther.m_size), m_elements(aOther.m_elements)
    {
        aOther.m_size = 0;
        aOther.m_elements = nullptr;
    }
    ~Array();

    Array& operator=(Array&& aOther)
    {
        m_allocator = aOther.m_allocator;
        m_size = aOther.m_size;
        m_elements = aOther.m_elements;
        aOther.m_size = 0;
        aOther.m_elements = nullptr;
        return *this;
    }

    size_t size() const { return m_size; }
    const T* begin() const { return m_elements; }
    const T* end() const { return m_elements + m_size; }

private:
    Allocator m_allocator;    // 0x00
    size_t m_size;            // 0x08
    T* m_elements;            // 0x10
};
}

class ElementNode
{
public:
    enum ErrorCode
    {
        Success = 0,
        NotAString = 26    // name guessed, the others are not known
    };

    ElementNode(ElementNode&& aOther)
        : m_type(aOther.m_type)
        , m_key(aOther.m_key)
        , m_value(aOther.m_value)
        , m_children(std::move(aOther.m_children))
        , m_allocator(aOther.m_allocator)
    {
    }

    ElementNode& operator=(ElementNode&& aOther)
    {
        m_type = aOther.m_type;
        m_key = aOther.m_key;
        m_value = aOther.m_value;
        m_children = std::move(aOther.m_children);
        m_allocator = aOther.m_allocator;
        return *this;
    }

    const BasicSubString<char>& GetKey() const { return m_key; }
    const _impl::Array<ElementNode, CustomArrayAllocator<ElementNode> >& GetChildren() const { return m_children; }

    ErrorCode GetString(const char* apKey, JsonSubString& arValue) const;
    ErrorCode GetInteger(const char* apKey, int& arValue) const;
    ErrorCode GetSizeType(const char* apKey, size_t& arValue) const;
    ErrorCode GetUnsignedLongLong(const char* apKey, unsigned __int64& arValue) const;
    ErrorCode GetDouble(const char* apKey, double& arValue) const;
    ErrorCode GetBool(const char* apKey, bool& arValue) const;
    ErrorCode GetNode(const char* apKey, const ElementNode** appNode) const;
    // The elements of an array by its key.
    template <class Vector> ErrorCode GetElementNodeArray(const char* apKey, Vector& arNodes) const
    {
        arNodes.clear();
        const ElementNode* array;
        const ErrorCode result = GetNodeReference(apKey, &array, ARRAY);
        if (result == Success)
        {
            const ElementNode* node = array->m_children.begin();
            arNodes.reserve(array->m_children.size());
            for (; node != array->m_children.end(); ++node)
                arNodes.push_back(node);
        }
        return result;
    }

    // The texts of an array by its key.
    template <class Vector> ErrorCode GetSubStringArray(const char* apKey, Vector& arTexts) const
    {
        arTexts.clear();
        const ElementNode* array;
        const ErrorCode result = GetNodeReference(apKey, &array, ARRAY);
        if (result == Success)
        {
            const ElementNode* node = array->m_children.begin();
            arTexts.reserve(array->m_children.size());
            for (; node != array->m_children.end(); ++node)
            {
                if (node->m_type != STRING)
                    return NotAString;
                arTexts.push_back(JsonSubString(node->m_value));
            }
        }
        return result;
    }

private:
    static const int ARRAY = 2;     // the values of m_type, names guessed
    static const int STRING = 3;

    ErrorCode GetNodeReference(const char* apKey, const ElementNode** appNode, int aiType) const;

    int m_type;                                                                // 0x00
    BasicSubString<char> m_key;                                                // 0x08
    BasicSubString<char> m_value;                                              // 0x18
    _impl::Array<ElementNode, CustomArrayAllocator<ElementNode> > m_children;    // 0x28
    CustomArrayAllocator<ElementNode> m_allocator;                             // 0x40
};
}   // namespace bnet
