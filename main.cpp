#include <iostream>

/**
 * 重写share_ptr指针
 * share_ptr指针是禁止拷贝与赋值
 * */
template<typename T>
class PointerCount {
private:
    T *ptr{};
    int count{};
public:
    // 禁止拷贝与赋值
    PointerCount(const PointerCount &) = delete;

    PointerCount &operator=(const PointerCount &) = delete;

    explicit PointerCount(T *p) : ptr(p), count(1) {}

    ~PointerCount() {
        delete ptr;
    }

    // 增加引用计数
    void increment() {
        ++count;
    }

    // 减少引用计数
    void decrement() {
        --count;
        if (count == 0) {
            delete this;
        }
    }

    T *get() const {
        return ptr;
    };
};

template<typename T>
class MySharePtr {
private:
    T *ptr;
    PointerCount<T> *countPtr;  // 管理智能指针引用计数类对象
public:
    explicit MySharePtr(T *p = nullptr) : ptr(p) {
        if (p) {
            countPtr = new PointerCount<T>(p);
        }
    }

    MySharePtr(const MySharePtr &other) : ptr(other.ptr), countPtr(other.countPtr) {
        if (countPtr) {
            countPtr->increment();
        }
    }

    MySharePtr(MySharePtr &&other) noexcept: ptr(other.ptr), countPtr(other.countPtr) {
        other.ptr = nullptr;
        other.countPtr = nullptr;
    }

    ~MySharePtr() {
        if (countPtr) {
            countPtr->decrement();
        }
    }

    T *operator->() const {
        return ptr;
    }

    T &operator*() const {
        return *ptr;
    }

    void reset(T *p = nullptr) {
        if (p != ptr) {
            if (countPtr) {
                countPtr->decrement();
            }
        }
        ptr = p;
        if (p) {
            countPtr = new PointerCount<T>(p);
        } else {
            countPtr = nullptr;
        }
    }

    T *get() const {
        return ptr;
    }
};

int main() {
    MySharePtr<int> ptr1(new int(10));
}