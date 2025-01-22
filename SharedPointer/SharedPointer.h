//
// Created by Emilia on 13.12.2024.
//

#ifndef MYSMARTPOINTER_H
#define MYSMARTPOINTER_H
#include <iostream>
#include <ostream>

#include "RefCounter.h"


template <typename T>
class SharedPointer
{
public:
    SharedPointer(T &value) {
        this->pointer = new T(value);
        counter = new RefCounter();
        counter->add();
    }

    SharedPointer(T *pointer)
    {
        this->pointer = pointer;
        counter = new RefCounter();
        counter->add();
    }

    SharedPointer(const SharedPointer &other)
    {
        pointer = other.pointer;
        counter = other.counter;
        counter->add();
    }

    SharedPointer(SharedPointer &&other) noexcept {
        this->pointer = other.pointer;
        counter = other.counter;
        other.pointer = nullptr;
        other.counter = nullptr;
    }

    ~SharedPointer()
    {
        if (counter != nullptr && counter->dec() == 0)
        {
            delete pointer;
            delete counter;
        }
    }

    T& operator*() { return (*pointer); }
    T* operator->() { return (pointer); }

    SharedPointer& operator=(const SharedPointer &other) {
        if (counter->dec() == 0)
        {
            delete pointer;
            delete counter;
        }
        pointer = other.pointer;
        counter = other.counter;
        counter->add();
        return *this;
    }

    SharedPointer& operator=(SharedPointer &&other)  noexcept {
        if (this != &other) {
            if (counter != nullptr && counter->dec() == 0)
            {
                delete pointer;
                delete counter;
            }
            pointer = other.pointer;
            counter = other.counter;
            other.pointer = nullptr;
            other.counter = nullptr;
        }
        return *this;
    }

private:
    RefCounter *counter;
    T *pointer;
};




#endif //MYSMARTPOINTER_H
