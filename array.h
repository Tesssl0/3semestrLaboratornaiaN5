#ifndef ARRAY_H
#define ARRAY_H

#include <string>

class ArrayString {
private:
    std::string* data;
    int size;
    int capacity;

    void resize();

public:
    ArrayString(int initialCapacity = 10);
    ~ArrayString();

    // Запрещаем копирование для простоты
    ArrayString(const ArrayString&) = delete;
    ArrayString& operator=(const ArrayString&) = delete;

    void add(const std::string& value);
    void addAt(int index, const std::string& value);
    std::string get(int index) const;
    void remove(int index);
    void set(int index, const std::string& value);
    int length() const;
    void print() const;
    int find(const std::string& value) const;
};

#endif