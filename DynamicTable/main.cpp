#pragma once
#include <iostream>
#include <string>
#include <ctime>
#include <iomanip>
#include <sstream>
#include <Windows.h>
#include <cmath>

#pragma execution_character_set( "utf-8" )
using namespace std;

struct Data
{
    int intValue;
    double doubleValue;

    Data(int intVal, double dblVal) : intValue(intVal), doubleValue(dblVal) {}

    friend ostream& operator<<(ostream& os, const Data& data)
    {
        os << "Int: " << data.intValue << ", Double: " << data.doubleValue;
        return os;
    }
};

template <typename T>
class DynamicTable
{
    T* array{};
    size_t size{};
    size_t capacity{};

    void overwrite_array()
    {
        T* temp_array = new T[capacity];
        for (size_t i = 0; i < size; i++)
            temp_array[i] = array[i];
        delete[] array;
        array = temp_array;
    }

public:
    DynamicTable() : capacity(1) { array = new T[capacity]; }
    ~DynamicTable()
    {
        clear();
        delete[] array;
    }

    size_t get_size() const { return size; }
    size_t get_capacity() const { return capacity; }

    void append(T value)
    {
        if (size == capacity) extend_array();
        array[size] = value;
        size++;
    }

    void pop()
    {
        if (size == 0) throw out_of_range("Pop from empty list.");
        size--;
    }

    void extend_array()
    {
        capacity *= 2;
        overwrite_array();
    }

    void shrink_array()
    {
        capacity = size;
        overwrite_array();
    }

    T& operator[](size_t index)
    {
        if (index >= size)
            throw out_of_range("Index out of range.");
        return array[index];
    }

    void clear()
    {
        while (size > 0)
            pop();
    }

    string to_string(string (*get_elem_data)(T))
    {
        ostringstream array_string;
        array_string
            << left << setw(25)
            << "List size" << setw(22) << size << endl << setw(25)
            << "List capacity" << setw(22) << capacity << endl << setw(25)
            << "List address" << setw(22) << this << endl
            << "================================================================================" << endl;

        if (size == 0)
            return array_string.str();

        for (size_t i = 0; i < min(size, 5); i++)
            array_string << setw(26) << (string("\nElement [") + std::to_string(i) + ']') << setw(22) << get_elem_data(array[i]);

        if (size <= 5)
        {
            array_string << "\n================================================================================";
            return array_string.str();
        }

        for (size_t i = size - 5; i < size; i++)
            array_string << setw(26) << (string("\nElement [") + std::to_string(i) + ']') << setw(22) << get_elem_data(array[i]);

        array_string << "\n================================================================================";
        return array_string.str();
    }
};

template <typename T>
string get_data_info(T data)
{
    ostringstream object_info;
    object_info << *data;
    return object_info.str();
}

int main()
{
    SetConsoleOutputCP(65001);
    srand(static_cast<unsigned>(time(nullptr)));

    DynamicTable<Data*> table;
    const int n = 10;

    for (int i = 0; i < n; i++)
    {
        int randomInt = rand() % 100;
        double randomDouble = static_cast<double>(rand()) / RAND_MAX * 100;
        table.append(new Data(randomInt, randomDouble));
    }

    cout << "================================================================================" << endl;
    cout << table.to_string(get_data_info) << endl;

    table.clear();

    return 0;
}
