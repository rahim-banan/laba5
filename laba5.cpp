#include <iostream>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <stdexcept>
#include <algorithm> // для std::swap

// ================================ Point ================================
class Point {
private:
    double x, y;
public:
    // Конструкторы
    Point() : x(0.0), y(0.0) {}
    Point(double x, double y) : x(x), y(y) {}

    // Геттеры
    double getX() const { return x; }
    double getY() const { return y; }

    // Сеттеры
    void setX(double newX) { x = newX; }
    void setY(double newY) { y = newY; }

    // Перемещение
    void moveUp(double delta)    { y += delta; }
    void moveDown(double delta)  { y -= delta; }
    void moveLeft(double delta)  { x -= delta; }
    void moveRight(double delta) { x += delta; }
    void move(double dx, double dy) { x += dx; y += dy; }

    // Вывод
    void print() const {
        std::cout << "(" << x << ", " << y << ")";
    }
};

//  Fraction 
class Fraction {
private:
    int num, den; // числитель, знаменатель

    // Вспомогательная функция сокращения дроби
    void reduce() {
        if (den == 0) return; 
        // знаменатель всегда положительный
        if (den < 0) {
            num = -num;
            den = -den;
        }
        int g = gcd(std::abs(num), den);
        num /= g;
        den /= g;
    }

    static int gcd(int a, int b) {
        while (b) {
            int t = b;
            b = a % b;
            a = t;
        }
        return a;
    }

public:
    // Конструктор по умолчанию
    Fraction() : num(0), den(1) {}

    // Конструктор из десятичной дроби (double)
    // Преобразует с точностью до 1e-9 (без бесконечного цикла)
    explicit Fraction(double value) {
        if (value == 0.0) {
            num = 0; den = 1;
            return;
        }
        // Используем умножение на 10^9 и округление для получения целого числителя
        const long long scale = 1000000000LL;
        long long n = (long long)std::round(value * scale);
        long long d = scale;
        // сокращаем
        long long g = gcd(std::llabs(n), d);
        n /= g; d /= g;
        // проверяем влезает ли в int
        if (n > INT_MAX || n < INT_MIN || d > INT_MAX) {
            throw std::overflow_error("Fraction: value too large to represent");
        }
        num = (int)n;
        den = (int)d;
        reduce(); // дополнительно уберёт знак в знаменателе
    }

    // Конструктор с двумя параметрами
    Fraction(int numerator, int denominator) : num(numerator), den(denominator) {
        if (den == 0)
            throw std::invalid_argument("Denominator cannot be zero.");
        reduce();
    }

    // Сеттеры
    void setNumerator(int n) { num = n; reduce(); }
    void setDenominator(int d) {
        if (d == 0) throw std::invalid_argument("Denominator cannot be zero.");
        den = d;
        reduce();
    }

    // Геттеры
    int getNumerator()   const { return num; }
    int getDenominator() const { return den; }

    // Показ дроби
    void print() const {
        if (den == 1) std::cout << num;
        else         std::cout << num << "/" << den;
    }

    // Возврат значения double
    double toDouble() const {
        return (double)num / den;
    }

    // Сокращение (доступно извне при необходимости)
    void simplify() { reduce(); }

    // Сравнение
    bool equals(const Fraction& other) const {
        return num == other.num && den == other.den; // после сокращения дроби уникальны
    }
    // операторы сравнения
    bool operator==(const Fraction& other) const { return equals(other); }
    bool operator!=(const Fraction& other) const { return !equals(other); }
    bool operator<(const Fraction& other)  const { return toDouble() < other.toDouble(); }
    bool operator>(const Fraction& other)  const { return toDouble() > other.toDouble(); }
    bool operator<=(const Fraction& other) const { return !(*this > other); }
    bool operator>=(const Fraction& other) const { return !(*this < other); }

    // Арифметические операции
    Fraction operator+(const Fraction& other) const {
        return Fraction(num * other.den + other.num * den, den * other.den);
    }
    Fraction operator-(const Fraction& other) const {
        return Fraction(num * other.den - other.num * den, den * other.den);
    }
    Fraction operator*(const Fraction& other) const {
        return Fraction(num * other.num, den * other.den);
    }
    Fraction operator/(const Fraction& other) const {
        if (other.num == 0) throw std::invalid_argument("Division by zero.");
        return Fraction(num * other.den, den * other.num);
    }

    // Составные операторы
    Fraction& operator+=(const Fraction& other) { *this = *this + other; return *this; }
    Fraction& operator-=(const Fraction& other) { *this = *this - other; return *this; }
    Fraction& operator*=(const Fraction& other) { *this = *this * other; return *this; }
    Fraction& operator/=(const Fraction& other) { *this = *this / other; return *this; }
};

// =============================== MyVector ==============================
class MyVector {
private:
    int* data;
    int size;
    int capacity;

    // Приватный метод проверки и расширения памяти
    void EnsureCapacity(int needed) {
        if (needed <= capacity) return;
        // новый capacity: в 1.5 раза больше + 1
        int newCap = capacity + capacity / 2 + 1;
        if (newCap < needed) newCap = needed; // если нужно ещё больше
        int* newData = new int[newCap](); // зануляем
        for (int i = 0; i < size; ++i)
            newData[i] = data[i];
        delete[] data;
        data = newData;
        capacity = newCap;
    }

    // Быстрая сортировка (quick sort) – по возрастанию
    void quickSortAsc(int left, int right) {
        if (left >= right) return;
        int pivot = data[(left + right) / 2];
        int i = left, j = right;
        while (i <= j) {
            while (data[i] < pivot) i++;
            while (data[j] > pivot) j--;
            if (i <= j) {
                std::swap(data[i], data[j]);
                i++; j--;
            }
        }
        if (left < j) quickSortAsc(left, j);
        if (i < right) quickSortAsc(i, right);
    }

    void quickSortDesc(int left, int right) {
        if (left >= right) return;
        int pivot = data[(left + right) / 2];
        int i = left, j = right;
        while (i <= j) {
            while (data[i] > pivot) i++;
            while (data[j] < pivot) j--;
            if (i <= j) {
                std::swap(data[i], data[j]);
                i++; j--;
            }
        }
        if (left < j) quickSortDesc(left, j);
        if (i < right) quickSortDesc(i, right);
    }

public:
    // Конструктор по умолчанию
    MyVector() : size(0), capacity(10) {
        data = new int[capacity](); // заполняем нулями
    }

    // Параметризованный конструктор
    explicit MyVector(int cap) : size(0), capacity(cap > 0 ? cap : 10) {
        if (capacity <= 0) capacity = 10; // подстраховка
        data = new int[capacity]();
    }

    // Деструктор
    ~MyVector() { delete[] data; }

    // Конструктор копирования
    MyVector(const MyVector& other) : size(other.size), capacity(other.capacity) {
        data = new int[capacity];
        for (int i = 0; i < size; ++i)
            data[i] = other.data[i];
        // оставшуюся часть зануляем
        for (int i = size; i < capacity; ++i)
            data[i] = 0;
    }

    // Оператор присваивания
    MyVector& operator=(const MyVector& other) {
        if (this == &other) return *this;
        delete[] data;
        size = other.size;
        capacity = other.capacity;
        data = new int[capacity];
        for (int i = 0; i < size; ++i)
            data[i] = other.data[i];
        for (int i = size; i < capacity; ++i)
            data[i] = 0;
        return *this;
    }

    // Геттеры
    int getSize()     const { return size; }
    int getCapacity() const { return capacity; }

    // Вывод на экран
    void Print() const {
        for (int i = 0; i < size; ++i) {
            std::cout << data[i] << " ";
        }
        std::cout << std::endl;
    }

    // Добавление в конец
    void PushBack(int value) {
        EnsureCapacity(size + 1);
        data[size++] = value;
    }

    // Добавление в начало
    void PushFront(int value) {
        EnsureCapacity(size + 1);
        for (int i = size; i > 0; --i)
            data[i] = data[i - 1];
        data[0] = value;
        size++;
    }

    // Вставка по индексу
    void Insert(int index, int value) {
        if (index < 0 || index > size)
            throw std::out_of_range("Insert index out of range");
        EnsureCapacity(size + 1);
        for (int i = size; i > index; --i)
            data[i] = data[i - 1];
        data[index] = value;
        size++;
    }

    // Удаление по индексу
    void RemoveAt(int index) {
        if (index < 0 || index >= size)
            throw std::out_of_range("RemoveAt index out of range");
        for (int i = index; i < size - 1; ++i)
            data[i] = data[i + 1];
        size--;
    }

    // Удаление одного или всех элементов по значению
    void Remove(int value, bool all = false) {
        if (all) {
            int writeIdx = 0;
            for (int readIdx = 0; readIdx < size; ++readIdx) {
                if (data[readIdx] != value) {
                    if (writeIdx != readIdx)
                        data[writeIdx] = data[readIdx];
                    writeIdx++;
                }
            }
            size = writeIdx;
        } else {
            // удалить только первое вхождение
            for (int i = 0; i < size; ++i) {
                if (data[i] == value) {
                    RemoveAt(i);
                    return;
                }
            }
        }
    }

    // Удаление первого элемента
    void PopFront() {
        if (size > 0) {
            RemoveAt(0);
        }
    }

    // Удаление последнего элемента
    void PopBack() {
        if (size > 0) size--;
    }

    // Очистка (обнуление элементов, size = 0)
    void Clear() {
        for (int i = 0; i < size; ++i)
            data[i] = 0;
        size = 0;
    }

    // Проверка на пустоту
    bool IsEmpty() const {
        return size == 0;
    }

    // Уменьшение capacity до size
    void TrimToSize() {
        if (size == capacity) return;
        if (size == 0) {
            delete[] data;
            data = nullptr;
            capacity = 0;
        } else {
            int* newData = new int[size];
            for (int i = 0; i < size; ++i)
                newData[i] = data[i];
            delete[] data;
            data = newData;
            capacity = size;
        }
    }

    // Линейный поиск слева направо
    int IndexOf(int value) const {
        for (int i = 0; i < size; ++i)
            if (data[i] == value) return i;
        return -1;
    }

    // Линейный поиск справа налево
    int LastIndexOf(int value) const {
        for (int i = size - 1; i >= 0; --i)
            if (data[i] == value) return i;
        return -1;
    }

    // Разворот массива
    void Reverse() {
        for (int i = 0; i < size / 2; ++i) {
            std::swap(data[i], data[size - 1 - i]);
        }
    }

    // Сортировка по возрастанию
    void SortAsc() {
        if (size > 0) quickSortAsc(0, size - 1);
    }

    // Сортировка по убыванию
    void SortDesc() {
        if (size > 0) quickSortDesc(0, size - 1);
    }

    // Случайное перемешивание
    void Shuffle() {
        // инициализация генератора случайных чисел (один раз)
        static bool seeded = false;
        if (!seeded) {
            srand((unsigned)time(nullptr));
            seeded = true;
        }
        for (int i = size - 1; i > 0; --i) {
            int j = rand() % (i + 1);
            std::swap(data[i], data[j]);
        }
    }

    // Заполнение случайными числами (текущих элементов)
    void RandomFill() {
        static bool seeded = false;
        if (!seeded) {
            srand((unsigned)time(nullptr));
            seeded = true;
        }
        for (int i = 0; i < size; ++i)
            data[i] = rand();
    }

    // Сравнение векторов
    bool Equals(const MyVector* other) const {
        if (!other) return false;
        if (size != other->size) return false;
        for (int i = 0; i < size; ++i)
            if (data[i] != other->data[i]) return false;
        return true;
    }

    // Оператор ==
    bool operator==(const MyVector& other) const {
        return Equals(&other);
    }
    bool operator!=(const MyVector& other) const {
        return !(*this == other);
    }

    // Получение элемента по индексу (копия)
    int GetElementAt(int index) const {
        if (index < 0 || index >= size)
            throw std::out_of_range("Index out of range");
        return data[index];
    }

    // Клонирование
    MyVector* Clone() const {
        return new MyVector(*this);
    }

    // Оператор [] (с проверкой границ)
    int& operator[](int index) {
        if (index < 0 || index >= size)
            throw std::out_of_range("Index out of range");
        return data[index];
    }
    const int& operator[](int index) const {
        if (index < 0 || index >= size)
            throw std::out_of_range("Index out of range");
        return data[index];
    }

    // Друзья для перегрузки потоков
    friend std::ostream& operator<<(std::ostream& os, const MyVector& vec) {
        for (int i = 0; i < vec.size; ++i)
            os << vec.data[i] << " ";
        return os;
    }
    friend std::istream& operator>>(std::istream& is, MyVector& vec) {
        int count;
        is >> count;
        if (!is) return is; // ошибка чтения
        vec.Clear();        // начинаем с чистого вектора
        for (int i = 0; i < count; ++i) {
            int val;
            is >> val;
            if (!is) break;
            vec.PushBack(val);
        }
        return is;
    }
};



int main() {
    // Point
    Point p1;
    Point p2(3.5, -2.1);
    p1.moveRight(5);
    p2.moveUp(1.2);
    p1.print(); std::cout << std::endl;
    p2.print(); std::cout << std::endl;

    // Fraction
    Fraction f1;
    Fraction f2(0.5);
    Fraction f3(3, 4);
    f1.print(); std::cout << " = " << f1.toDouble() << std::endl;
    f2.print(); std::cout << " = " << f2.toDouble() << std::endl;
    f3.print(); std::cout << " = " << f3.toDouble() << std::endl;
    Fraction sum = f2 + f3;
    sum.print(); std::cout << std::endl;
    
    // MyVector
    MyVector v;
    v.PushBack(10);
    v.PushBack(20);
    v.PushFront(5);
    v.Print();
    v.Insert(1, 7);
    v.Print();
    v.Remove(20);
    v.Print();
    v.SortAsc();
    v.Print();
    std::cout << "Element at 1: " << v[1] << std::endl;
    MyVector v2 = v; // копирование
    std::cout << "v == v2: " << (v == v2) << std::endl;
    
    return 0;
}
