#include <iostream>
#include <vector>
#include <cmath>
#include <typeinfo>
#include <stdexcept>
#include <type_traits>
#include <limits>

template <typename T>
class MyArray {
private:
    std::vector<T> data;

public:
    // Конструкторы
    MyArray() = default;
    
    explicit MyArray(size_t n) : data(n) {}
    
    MyArray(size_t n, const T& value) : data(n, value) {}
    
    MyArray(const std::initializer_list<T>& init) : data(init) {}
    
    // Получение размера
    size_t getSize() const {
        return data.size();
    }
    
    // Оператор индексации для чтения
    const T& operator[](size_t index) const {
        if (index >= data.size()) {
            throw std::out_of_range("Index out of range");
        }
        return data[index];
    }
    
    // Оператор индексации для записи
    T& operator[](size_t index) {
        if (index >= data.size()) {
            throw std::out_of_range("Index out of range");
        }
        return data[index];
    }
    
    // Сеттер с проверкой данных (базовый шаблон для не-числовых типов)
    template <typename U = T>
    typename std::enable_if<!std::is_arithmetic<U>::value>::type
    setElement(size_t index, const U& value) {
        if (index >= data.size()) {
            throw std::out_of_range("Index out of range");
        }
        data[index] = value;
    }
    
    // Специализация сеттера для целочисленных типов с проверкой диапазона
    template <typename U = T>
    typename std::enable_if<std::is_integral<U>::value>::type
    setElement(size_t index, const U& value) {
        if (index >= data.size()) {
            throw std::out_of_range("Index out of range");
        }
        
        // Проверка диапазона для знаковых целых
        if constexpr (std::is_signed<U>::value) {
            if (value < std::numeric_limits<U>::min() || value > std::numeric_limits<U>::max()) {
                throw std::invalid_argument("Value out of range for signed integer type");
            }
        }
        // Проверка диапазона для беззнаковых целых
        else {
            if (value < std::numeric_limits<U>::min() || value > std::numeric_limits<U>::max()) {
                throw std::invalid_argument("Value out of range for unsigned integer type");
            }
        }
        
        data[index] = value;
    }
    
    // Специализация сеттера для вещественных типов
    template <typename U = T>
    typename std::enable_if<std::is_floating_point<U>::value>::type
    setElement(size_t index, const U& value) {
        if (index >= data.size()) {
            throw std::out_of_range("Index out of range");
        }
        
        // Проверка на NaN и бесконечность
        if (std::isnan(value)) {
            throw std::invalid_argument("Cannot set NaN value");
        }
        if (std::isinf(value)) {
            throw std::invalid_argument("Cannot set infinite value");
        }
        
        data[index] = value;
    }
    
    // Вычисление евклидова расстояния между массивами
    double distance(const MyArray<T>& other) const {
        // Проверка на числовой тип
        if (!std::is_arithmetic<T>::value) {
            throw std::bad_typeid();
        }
        
        // Проверка одинакового размера
        if (data.size() != other.data.size()) {
            throw std::invalid_argument("Arrays must have the same size");
        }
        
        double sum = 0.0;
        for (size_t i = 0; i < data.size(); ++i) {
            double diff = static_cast<double>(data[i]) - static_cast<double>(other.data[i]);
            sum += diff * diff;
        }
        
        return std::sqrt(sum);
    }
    
    // Оператор вывода в поток
    friend std::ostream& operator<<(std::ostream& os, const MyArray<T>& arr) {
        os << "[";
        for (size_t i = 0; i < arr.data.size(); ++i) {
            os << arr.data[i];
            if (i < arr.data.size() - 1) {
                os << ", ";
            }
        }
        os << "]";
        return os;
    }
    
    // Итераторы для удобства
    typename std::vector<T>::iterator begin() { return data.begin(); }
    typename std::vector<T>::iterator end() { return data.end(); }
    typename std::vector<T>::const_iterator begin() const { return data.begin(); }
    typename std::vector<T>::const_iterator end() const { return data.end(); }
    typename std::vector<T>::const_iterator cbegin() const { return data.cbegin(); }
    typename std::vector<T>::const_iterator cend() const { return data.cend(); }
};

// Пример использования
int main() {
    try {
        // Тест с целыми числами
        std::cout << "=== Integer arrays ===" << std::endl;
        MyArray<int> arr1 = {1, 2, 3, 4, 5};
        MyArray<int> arr2 = {2, 3, 4, 5, 6};
        
        std::cout << "Array 1: " << arr1 << std::endl;
        std::cout << "Array 2: " << arr2 << std::endl;
        
        // Использование сеттера
        arr1.setElement(0, 10);
        std::cout << "After setElement(0, 10): " << arr1 << std::endl;
        
        // Использование оператора []
        arr1[1] = 20;
        std::cout << "After arr1[1] = 20: " << arr1 << std::endl;
        
        // Вычисление расстояния
        double dist = arr1.distance(arr2);
        std::cout << "Distance: " << dist << std::endl;
        
        // Тест с вещественными числами
        std::cout << "\n=== Double arrays ===" << std::endl;
        MyArray<double> arr3 = {1.5, 2.5, 3.5};
        MyArray<double> arr4 = {2.5, 3.5, 4.5};
        
        std::cout << "Array 3: " << arr3 << std::endl;
        std::cout << "Array 4: " << arr4 << std::endl;
        
        // Проверка сеттера с некорректными значениями
        try {
            arr3.setElement(0, std::numeric_limits<double>::quiet_NaN());
        } catch (const std::invalid_argument& e) {
            std::cout << "Caught expected error: " << e.what() << std::endl;
        }
        
        try {
            arr3.setElement(1, std::numeric_limits<double>::infinity());
        } catch (const std::invalid_argument& e) {
            std::cout << "Caught expected error: " << e.what() << std::endl;
        }
        
        dist = arr3.distance(arr4);
        std::cout << "Distance: " << dist << std::endl;
        
        // Тест с беззнаковыми целыми
        std::cout << "\n=== Unsigned integer arrays ===" << std::endl;
        MyArray<unsigned int> arr9 = {10, 20, 30};
        std::cout << "Array 9: " << arr9 << std::endl;
        
        // Тест сеттера для беззнаковых целых
        arr9.setElement(1, 25);
        std::cout << "After setElement(1, 25): " << arr9 << std::endl;
        
        // Тест с неподдерживаемым типом
        std::cout << "\n=== String arrays ===" << std::endl;
        MyArray<std::string> arr5 = {"hello", "world"};
        MyArray<std::string> arr6 = {"foo", "bar"};
        
        std::cout << "Array 5: " << arr5 << std::endl;
        std::cout << "Array 6: " << arr6 << std::endl;
        
        // Использование сеттера для строк
        arr5.setElement(0, "test");
        std::cout << "After setElement: " << arr5 << std::endl;
        
        // Попытка вычислить расстояние для строк
        try {
            dist = arr5.distance(arr6);
        } catch (const std::bad_typeid&) {
            std::cout << "Caught expected bad_typeid for string arrays" << std::endl;
        }
        
        // Проверка ошибки при разных размерах
        std::cout << "\n=== Different sizes ===" << std::endl;
        MyArray<int> arr7 = {1, 2, 3};
        MyArray<int> arr8 = {1, 2};
        
        try {
            dist = arr7.distance(arr8);
        } catch (const std::invalid_argument& e) {
            std::cout << "Caught expected error: " << e.what() << std::endl;
        }
        
        // Тест с использованием итераторов
        std::cout << "\n=== Iterator test ===" << std::endl;
        MyArray<int> arr10 = {100, 200, 300};
        std::cout << "Array 10: ";
        for (const auto& elem : arr10) {
            std::cout << elem << " ";
        }
        std::cout << std::endl;
        
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
    }
    
    return 0;
}