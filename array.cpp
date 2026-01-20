#include <iostream>
#include "array.h"
using namespace std;

ArrayString::ArrayString(int initialCapacity) {
    capacity = initialCapacity;
    size = 0;
    data = new string[capacity];
}

ArrayString::~ArrayString() {
    delete[] data;
}

void ArrayString::resize() {
    capacity *= 2;
    string* newData = new string[capacity];
    for (int i = 0; i < size; i++) {
        newData[i] = data[i];
    }
    delete[] data;
    data = newData;
}

void ArrayString::add(const string& value) {
    if (size == capacity) {
        resize();
    }
    data[size++] = value;
}

void ArrayString::addAt(int index, const string& value) {
    if (size == capacity) {
        resize();
    }
    for (int i = size; i > index; i--) {
        data[i] = data[i - 1];
    }
    data[index] = value;
    size++;
}

string ArrayString::get(int index) const {
    return data[index];
}

void ArrayString::remove(int index) {
    for (int i = index; i < size - 1; i++) {
        data[i] = data[i + 1];
    }
    size--;
}

void ArrayString::set(int index, const string& value) {
    data[index] = value;
}

int ArrayString::length() const {
    return size;
}

void ArrayString::print() const {
    for (int i = 0; i < size; i++) {
        cout << data[i] << " ";
    }
    cout << endl;
}

int ArrayString::find(const string& value) const {
    for (int i = 0; i < size; i++) {
        if (data[i] == value) {
            return i;
        }
    }
    return -1;
}