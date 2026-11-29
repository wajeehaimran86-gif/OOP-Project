// Module 8: Templates
// EXCERPT ONLY - not compilable on its own. The full buildable game is in
// ../../OOP_Project_3file/ (heist.h, heist.cpp, main.cpp).

// ---- heist.h lines 97-175: Generic template class DynamicArray<T> ----
template <typename T>
class DynamicArray
{
private:
    T* data;
    int count;
    int capacity;

    void growTo(int newCapacity)
    {
        T* bigger = new T[newCapacity];
        for (int i = 0; i < count; i++)
            bigger[i] = data[i];
        delete[] data;
        data = bigger;
        capacity = newCapacity;
    }

public:
    DynamicArray(int startCapacity = 4) : data(0), count(0), capacity(startCapacity)
    {
        if (capacity < 1) capacity = 1;
        data = new T[capacity];
    }
    DynamicArray(const DynamicArray& other) : data(0), count(other.count), capacity(other.capacity)
    {
        data = new T[capacity];
        for (int i = 0; i < count; i++)
            data[i] = other.data[i];
    }
    DynamicArray& operator=(const DynamicArray& other)
    {
        if (this != &other)
        {
            T* fresh = new T[other.capacity];
            for (int i = 0; i < other.count; i++)
                fresh[i] = other.data[i];
            delete[] data;
            data = fresh;
            count = other.count;
            capacity = other.capacity;
        }
        return *this;
    }
    ~DynamicArray() { delete[] data; }

    void add(const T& item)
    {
        if (count == capacity)
            growTo(capacity * 2);
        data[count++] = item;
    }

    void fill(int n)
    {
        if (n > capacity)
            growTo(n);
        for (int i = 0; i < n; i++)
            data[i] = T();
        count = n;
    }

    void clear() { count = 0; }

    T& operator[](int index)
    {
        if (index < 0 || index >= count)
            throw ArrayIndexException("Array index out of range");
        return data[index];
    }
    const T& operator[](int index) const
    {
        if (index < 0 || index >= count)
            throw ArrayIndexException("Array index out of range");
        return data[index];
    }
    int size() const { return count; }
    bool isEmpty() const { return count == 0; }
};

