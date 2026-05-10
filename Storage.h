#ifndef STORAGE_H
#define STORAGE_H

#include <iostream>

template <typename T>
class Storage {
private:
    T data[100];
    int count;

public:
    Storage() : count(0) {}

    bool add(const T& item) {
        if (count >= 100) return false;
        data[count++] = item;
        return true;
    }

    bool removeById(int id) {
        for (int i = 0; i < count; ++i) {
            if (data[i].getId() == id) {
                for (int j = i; j < count - 1; ++j)
                    data[j] = data[j + 1];
                --count;
                return true;
            }
        }
        return false;
    }

    T* findById(int id) {
        for (int i = 0; i < count; ++i)
            if (data[i].getId() == id) return &data[i];
        return nullptr;
    }

    const T* findById(int id) const {
        for (int i = 0; i < count; ++i)
            if (data[i].getId() == id) return &data[i];
        return nullptr;
    }

    T& get(int index) { 
        return data[index]; 
    }
    const T& get(int index) const { 
        return data[index]; 
    }

    int size() const { 
        return count;
    }
    void clear() { 
        count = 0; 
    }

    int maxId() const {
        int mx = 0;
        for (int i = 0; i < count; ++i)
            if (data[i].getId() > mx) mx = data[i].getId();
        return mx;
    }
};

#endif