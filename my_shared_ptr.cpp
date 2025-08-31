#include <iostream>
#include <cstdint>

template<typename T>
class PointerCount {
private:
    T *ptr{};
    uint64_t count{};
public:
    // 禁止拷贝构造函数
    PointerCount(const PointerCount &) = delete;

    // 禁止赋值构造函数
    PointerCount &operator=(const PointerCount &) = delete;

    explicit PointerCount(T *p) : ptr(p), count{1} {}

    ~PointerCount() {
        delete this;
    }

    // 增加引用计数
    void increment() {
        ++count;
    }

    // 减少引用计数
    void decrement() {
        --count;
        if (count == 0) {
            delete ptr;
        }
    }

    // 获取指针内容
    T *get() {
        return *ptr;
    }
};

template<typename T>
class my_shared_ptr {
private:
    T *ptr{};
    PointerCount<T> *countPtr{};
public:
    explicit my_shared_ptr(T *p = nullptr) : ptr(p) {
        if (p) {
            countPtr = new PointerCount<T>(p);
        }
    }

    my_shared_ptr(const my_shared_ptr &other) : ptr(other.ptr), countPtr(other.countPtr) {
        if (countPtr) {
            countPtr->increment();
        }
    }

    my_shared_ptr(my_shared_ptr &&other) noexcept: ptr(other.ptr), countPtr(other.countPtr) {
        other.ptr = nullptr;
        other.countPtr = nullptr;
    }

    ~my_shared_ptr() {
        if (countPtr) {
            countPtr->decrement();
        }
    }

    T &operator*() const {
        return ptr;
    }

    T operator->() const {
        return ptr;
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

    T *get() {
        return ptr;
    }
    
};

int main() {
    my_shared_ptr<int> p(new int(10));
    return 0;
}