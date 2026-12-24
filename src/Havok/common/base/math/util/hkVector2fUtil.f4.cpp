// Functions of Havok/common/base/math/util/hkVector2fUtil in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141a846d0
namespace ns_hkVector2Util_convexHullSimplePolyline {
template <class T> class hkFixedArray {
  protected:
    hkPadSpu<T *> m_data;
    hkPadSpu<int> m_size;

  public:
    T *begin() { return m_data; }
    const T *begin() const { return m_data; }
    T &operator[](int i) { return m_data.val()[i]; }
    const T &operator[](int i) const { return m_data.val()[i]; }
};
template <class T> class hkLocalBuffer : public hkFixedArray<T> {
  public:
    explicit hkLocalBuffer(int count) {
        this->m_data = hkAllocateStack<T>(count);
        this->m_size = count;
    }
    ~hkLocalBuffer() { hkDeallocateStack(this->m_data.val(), this->m_size.val()); }
};

namespace hkVector2Util {
namespace {
template <class T> struct Deque {
    hkLocalBuffer<T> storage;
    hkPadSpu<int> first, end;
    explicit Deque(int capacity) : storage(capacity) {
        end = capacity / 2 + 1;
        first = end.val();
    }
    void pushFront(const T &value) {
        int head = first - 1;
        first = head;
        storage[head] = value;
    }
    void pushBack(const T &value) { storage[end++] = value; }
    void popFront() { ++first; }
    void popBack() { --end; }
    const T &front(int offset) const { return storage[first + offset]; }
    const T &back(int offset) const { return storage[end - 1 - offset]; }
};
}
}
// @f4-second-body 0x141a86000
void hkVector2Util_Deque_int_get(hkVector2Util::Deque<int> *deque, hkArray<int> &out) {
    int size = deque->end - deque->first;
    hkArray<int> contents(deque->storage.begin() + deque->first, size, size);
    out = contents;
}

namespace hkVector2Util {
// src: PC_PDB_2019 0x141a846d0
void convexHullSimplePolyline(const hkArrayBase<hkVector2f> &line, hkArray<int> &indicesOut) {
    int count = line.getSize();
    Deque<int> hull(count * 2 - 2);
    if (line[2].leftOfLine(line[0], line[1])) {
        hull.pushFront(0);
        hull.pushBack(1);
    } else {
        hull.pushFront(1);
        hull.pushBack(0);
    }
    hull.pushFront(2);
    hull.pushBack(2);
    hkVector2f front = line[hull.front(0)];
    hkVector2f next = line[hull.front(1)];
    hkVector2f back = line[hull.back(0)];
    hkVector2f previous = line[hull.back(1)];
    for (int i = 3; i < count; ++i) {
        if (line[i].leftOfLine(front, next) && line[i].leftOfLine(previous, back))
            continue;
        while (!line[i].leftOfLine(front, next)) {
            hull.popFront();
            front = next;
            const int &frontIndex = hull.front(1);
            next = line[frontIndex];
        }
        hull.pushFront(i);
        next = front;
        front = line[hull.front(0)];
        while (!line[i].leftOfLine(previous, back)) {
            hull.popBack();
            back = previous;
            const int &backIndex = hull.back(1);
            previous = line[backIndex];
        }
        hull.pushBack(i);
        previous = back;
        back = line[hull.back(0)];
    }
    hkVector2Util_Deque_int_get(&hull, indicesOut);
}
}
}   // namespace ns_hkVector2Util_convexHullSimplePolyline

// @f4 0x141a84b70
namespace ns_hkVector2Util_convexHullVertices {
namespace hkVector2Util {
    hkResult convexHullIndices(const hkArrayBase<hkVector2f>& points, hkArrayBase<int>& indicesOut);
}

void hkVector2Util_convexHullVertices(const hkArrayBase<hkVector2f>& points, hkArray<hkVector2f>& hullOut) {
    hkArray<int, hkContainerTempAllocator> indices;
    indices.setSize(points.getSize());
    hkVector2Util::convexHullIndices(points, indices);
    hullOut.reserveExactly(indices.getSize());
    for (int i = 0; i < indices.getSize(); ++i) {
        hullOut.pushBackUnchecked(points[indices[i]]);
    }
}
}   // namespace ns_hkVector2Util_convexHullVertices
