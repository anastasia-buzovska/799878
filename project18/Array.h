#pragma once

#include <iostream>
#include <stdexcept>

template <typename T>
class Array
{
private:
    T* data;
    int size;
    int count;
    int grow;

    void Expand(int required)
    {
        if (required <= size)
            return;

        int newSize = size;

        while (newSize < required)
            newSize += grow;

        T* newData = new T[newSize];

        for (int i = 0; i < count; i++)
            newData[i] = data[i];

        delete[] data;
        data = newData;
        size = newSize;
    }

    void CheckIndex(int index) const
    {
        if (index < 0 || index >= count)
            throw std::out_of_range("Array index is out of range.");
    }

public:
    explicit Array(int initialSize = 0, int growValue = 1)
        : data(nullptr), size(0), count(0), grow(growValue)
    {
        if (initialSize < 0 || growValue <= 0)
            throw std::invalid_argument("Invalid array size or grow value.");

        if (initialSize > 0)
        {
            data = new T[initialSize];
            size = initialSize;
        }
    }

    Array(const Array& other)
        : data(nullptr), size(other.size), count(other.count), grow(other.grow)
    {
        if (size > 0)
        {
            data = new T[size];

            for (int i = 0; i < count; i++)
                data[i] = other.data[i];
        }
    }

    ~Array()
    {
        delete[] data;
    }

    int GetSize() const
    {
        return size;
    }

    int GetUpperBound() const
    {
        return count - 1;
    }

    bool IsEmpty() const
    {
        return count == 0;
    }

    void SetSize(int newSize, int growValue = 1)
    {
        if (newSize < 0 || growValue <= 0)
            throw std::invalid_argument("Invalid array size or grow value.");

        if (newSize == size)
        {
            grow = growValue;
            return;
        }

        T* newData = nullptr;

        if (newSize > 0)
        {
            newData = new T[newSize];

            int elementsToCopy = count < newSize ? count : newSize;

            for (int i = 0; i < elementsToCopy; i++)
                newData[i] = data[i];
        }

        delete[] data;
        data = newData;
        size = newSize;

        if (count > size)
            count = size;

        grow = growValue;
    }

    void FreeExtra()
    {
        if (count == size)
            return;

        T* newData = nullptr;

        if (count > 0)
        {
            newData = new T[count];

            for (int i = 0; i < count; i++)
                newData[i] = data[i];
        }

        delete[] data;
        data = newData;
        size = count;
    }

    void RemoveAll()
    {
        delete[] data;
        data = nullptr;
        size = 0;
        count = 0;
    }

    T& GetAt(int index)
    {
        CheckIndex(index);
        return data[index];
    }

    const T& GetAt(int index) const
    {
        CheckIndex(index);
        return data[index];
    }

    void SetAt(int index, const T& value)
    {
        CheckIndex(index);
        data[index] = value;
    }

    T& operator[](int index)
    {
        return GetAt(index);
    }

    const T& operator[](int index) const
    {
        return GetAt(index);
    }

    void Add(const T& value)
    {
        Expand(count + 1);
        data[count] = value;
        count++;
    }

    void Append(const Array<T>& other)
    {
        if (this == &other)
        {
            Array<T> copy(other);
            Append(copy);
            return;
        }

        Expand(count + other.count);

        for (int i = 0; i < other.count; i++)
            data[count + i] = other.data[i];

        count += other.count;
    }

    Array<T>& operator=(const Array<T>& other)
    {
        if (this == &other)
            return *this;

        T* newData = nullptr;

        if (other.size > 0)
        {
            newData = new T[other.size];

            for (int i = 0; i < other.count; i++)
                newData[i] = other.data[i];
        }

        delete[] data;

        data = newData;
        size = other.size;
        count = other.count;
        grow = other.grow;

        return *this;
    }

    T* GetData()
    {
        return data;
    }

    const T* GetData() const
    {
        return data;
    }

    void InsertAt(int index, const T& value)
    {
        if (index < 0 || index > count)
            throw std::out_of_range("Insert position is out of range.");

        Expand(count + 1);

        for (int i = count; i > index; i--)
            data[i] = data[i - 1];

        data[index] = value;
        count++;
    }

    void RemoveAt(int index)
    {
        CheckIndex(index);

        for (int i = index; i < count - 1; i++)
            data[i] = data[i + 1];

        count--;
    }

    void Display() const
    {
        for (int i = 0; i < count; i++)
            std::cout << data[i] << " ";

        std::cout << std::endl;
    }
};
