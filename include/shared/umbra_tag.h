#pragma once
// Numbers that are given out and taken back in the order of a stack (src: PC_PDB_2019: names and methods; the names of the members are guessed).
namespace Umbra {
class TagManager
{
public:
    unsigned int get() { return m_next++; }
    void release(unsigned int value) { m_next = value; }

private:
    unsigned int unk0;
    unsigned int m_next;    // 0x4, the next number
};

// Holds a number of its own as long as it lives.
class Tag
{
public:
    Tag() : m_manager(nullptr), m_value(static_cast<unsigned int>(-1)) {}
    Tag(TagManager& manager) { init(manager); }
    ~Tag() { deinit(); }

    void init(TagManager& manager)
    {
        m_manager = &manager;
        m_value = manager.get();
    }
    void deinit()
    {
        if (m_manager)
            m_manager->release(m_value);
    }

    unsigned int getValue() const { return m_value; }

private:
    TagManager* m_manager;    // 0x0
    unsigned int m_value;     // 0x8
};
}
