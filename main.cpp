#include <iostream>
#include <stdexcept>
#include <string>
#include <typeinfo>
#include <cmath>
#include <type_traits>

using namespace std;

// ==================== ШАБЛОННЫЙ КЛАСС ДЛЯ МАССИВА ====================
template <typename T>
class DynamicArray {
protected:
    T* data;        // Указатель на данные
    int size;       // Размер массива
    
public:
    // Конструктор
    DynamicArray(int arraySize) : size(arraySize) {
        if (size <= 0) {
            throw invalid_argument("Размер массива должен быть положительным");
        }
        data = new T[size];
        for (int i = 0; i < size; i++) {
            data[i] = T();  // Инициализация значением по умолчанию
        }
    }
    
    // Конструктор копирования
    DynamicArray(const DynamicArray& other) : size(other.size) {
        data = new T[size];
        for (int i = 0; i < size; i++) {
            data[i] = other.data[i];
        }
    }
    
    // Деструктор
    virtual ~DynamicArray() {
        delete[] data;
    }
    
    // Операция вывода (<<) - дружественная функция
    friend ostream& operator<<(ostream& os, const DynamicArray<T>& arr) {
        os << "Массив [" << arr.size << "]: ";
        for (int i = 0; i < arr.size; i++) {
            os << arr.data[i];
            if (i < arr.size - 1) os << ", ";
        }
        return os;
    }
    
    // Общий сеттер (без проверки для произвольных типов)
    void setValue(int index, const T& value) {
        // Проверка границ массива
        if (index < 0 || index >= size) {
            throw out_of_range("Индекс " + to_string(index) +
                              " выходит за границы массива [0, " +
                              to_string(size-1) + "]");
        }
        
        data[index] = value;
    }
    
    // Специализированный сеттер для числовых типов с проверкой диапазона
    template<typename U = T>
    typename enable_if<is_arithmetic<U>::value>::type
    setValueWithCheck(int index, const U& value, U minVal, U maxVal) {
        // Проверка границ массива
        if (index < 0 || index >= size) {
            throw out_of_range("Индекс " + to_string(index) +
                              " выходит за границы массива [0, " +
                              to_string(size-1) + "]");
        }
        
        // Проверка диапазона значения
        if (value < minVal || value > maxVal) {
            throw invalid_argument("Значение вне допустимого диапазона");
        }
        
        data[index] = value;
    }
    
    // Перегрузка с проверкой [-100, 100] для числовых типов
    template<typename U = T>
    typename enable_if<is_arithmetic<U>::value>::type
    setValueWithCheck(int index, const U& value) {
        setValueWithCheck(index, value, -100, 100);
    }
    
    // Геттер
    T getValue(int index) const {
        if (index < 0 || index >= size) {
            throw out_of_range("Индекс " + to_string(index) +
                              " выходит за границы массива [0, " +
                              to_string(size-1) + "]");
        }
        return data[index];
    }
    
    // Добавление элемента в конец
    void append(const T& value) {
        int newSize = size + 1;
        T* newData = new T[newSize];
        
        for (int i = 0; i < size; i++) {
            newData[i] = data[i];
        }
        
        newData[size] = value;
        
        delete[] data;
        data = newData;
        size = newSize;
    }
    
    // Получение размера
    int getSize() const {
        return size;
    }
    
    // Нахождение расстояния между массивами (Евклидова метрика)
    template<typename U = T>
    typename enable_if<is_arithmetic<U>::value, double>::type
    distanceTo(const DynamicArray<T>& other) const {
        // Проверка одинакового размера массивов
        if (size != other.size) {
            throw invalid_argument("Размеры массивов должны быть одинаковыми");
        }
        
        double sum = 0.0;
        for (int i = 0; i < size; i++) {
            double diff = static_cast<double>(data[i]) - static_cast<double>(other.data[i]);
            sum += diff * diff;
        }
        
        return sqrt(sum);
    }
    
    // Перегрузка для нечисловых типов (вызывает ошибку компиляции)
    template<typename U = T>
    typename enable_if<!is_arithmetic<U>::value, double>::type
    distanceTo(const DynamicArray<T>& other) const {
        throw bad_typeid();
    }
};

// ==================== ТЕСТИРОВАНИЕ ====================
int main() {
    try {
        cout << "1. Тестирование с целыми числами (int):" << endl;
        DynamicArray<int> intArr(3);
        
        // Использование сеттера с проверкой для числовых типов
        intArr.setValueWithCheck(0, 10);
        intArr.setValueWithCheck(1, -50);
        intArr.setValueWithCheck(2, 100);
        
        cout << "Массив int: " << intArr << endl;
        
        // Попытка установить значение вне диапазона
        try {
            cout << "\nПопытка установить значение 150:" << endl;
            intArr.setValueWithCheck(1, 150);
        } catch (const invalid_argument& e) {
            cout << "Поймано исключение: " << e.what() << endl;
        }
        
        cout << "\n2. Тестирование с числами с плавающей точкой (double):" << endl;
        DynamicArray<double> doubleArr(3);
        
        doubleArr.setValueWithCheck(0, 10.5, -200.0, 200.0);  // Свой диапазон
        doubleArr.setValueWithCheck(1, -50.3, -200.0, 200.0);
        doubleArr.setValueWithCheck(2, 100.7, -200.0, 200.0);
        
        cout << "Массив double: " << doubleArr << endl;
        
        cout << "\n3. Тестирование с символами (char):" << endl;
        DynamicArray<char> charArr(3);
        
        // Для нечисловых типов используем обычный сеттер
        charArr.setValue(0, 'A');
        charArr.setValue(1, 'B');
        charArr.setValue(2, 'C');
        
        cout << "Массив char: " << charArr << endl;
        
        cout << "\n4. Тестирование со строками (string):" << endl;
        DynamicArray<string> stringArr(2);
        
        stringArr.setValue(0, "Hello");
        stringArr.setValue(1, "World");
        
        cout << "Массив string: " << stringArr << endl;
        
        cout << "\n5. Тестирование расстояния между массивами (Евклидова метрика):" << endl;
        
        // Создаем два числовых массива одинакового размера
        DynamicArray<int> arr1(3);
        DynamicArray<int> arr2(3);
        
        arr1.setValueWithCheck(0, 1);
        arr1.setValueWithCheck(1, 2);
        arr1.setValueWithCheck(2, 3);
        
        arr2.setValueWithCheck(0, 4);
        arr2.setValueWithCheck(1, 5);
        arr2.setValueWithCheck(2, 6);
        
        cout << "Массив 1: " << arr1 << endl;
        cout << "Массив 2: " << arr2 << endl;
        
        double dist = arr1.distanceTo(arr2);
        cout << "Расстояние между массивами: " << dist << endl;
        
        // Проверка расчета: sqrt((1-4)² + (2-5)² + (3-6)²) = sqrt(9 + 9 + 9) = sqrt(27) ≈ 5.196
        
        cout << "\n6. Тестирование ошибок при вычислении расстояния:" << endl;
        
        // Попытка вычислить расстояние для разных размеров
        DynamicArray<int> arr3(2);
        arr3.setValueWithCheck(0, 1);
        arr3.setValueWithCheck(1, 2);
        
        try {
            cout << "Попытка вычислить расстояние для массивов разного размера:" << endl;
            dist = arr1.distanceTo(arr3);
        } catch (const invalid_argument& e) {
            cout << "Поймано исключение invalid_argument: " << e.what() << endl;
        }
        
        cout << "\n7. Тестирование операций добавления и копирования:" << endl;
        DynamicArray<int> originalArr(2);
        originalArr.setValueWithCheck(0, 10);
        originalArr.setValueWithCheck(1, 20);
        
        cout << "Исходный массив: " << originalArr << endl;
        
        originalArr.append(30);
        cout << "После добавления 30: " << originalArr << endl;
        
        DynamicArray<int> copiedArr(originalArr);  // Конструктор копирования
        cout << "Копия массива: " << copiedArr << endl;
        
    } catch (const exception& e) {
        cout << "Непредвиденное исключение: " << e.what() << endl;
    }
    
    return 0;
}
