#include <iostream>
#include <string>
#include <exception>

using namespace std;

class IndexOutOfBoundsException : public exception {
public:
    const char* what() const noexcept override {
        return "Index out of bounds!";
    }
};

class Vector2D {
private:
    double x, y;
public:
    Vector2D() : x(0), y(0) {}
    Vector2D(double x_val, double y_val) : x(x_val), y(y_val) {}
    
    Vector2D operator+(const Vector2D& other) const {
        return Vector2D(x + other.x, y + other.y);
    }
    
    Vector2D operator-(const Vector2D& other) const {
        return Vector2D(x - other.x, y - other.y);
    }
    
    bool operator==(const Vector2D& other) const {
        return (x == other.x && y == other.y);
    }
    
    bool operator!=(const Vector2D& other) const {
        return !(*this == other);
    }
    
    void display() const {
        cout << "[" << x << ", " << y << "]" << endl;
    }
    
    friend ostream& operator<<(ostream& os, const Vector2D& vec) {
        os << "(" << vec.x << ", " << vec.y << ")";
        return os;
    }
};

template <typename T>
class Box {
private:
    T value;
public:
    Box(T val) : value(val) {}
    T getValue() const {
        return value;
    }
    void setValue(T val) {
        value = val;
    }
};

template <>
class Box<string> {
private:
    string value;
public:
    Box(string val) : value(val) {}
    string getValue() const {
        return "Box contains text: " + value;
    }
    void setValue(string val) {
        value = val;
    }
};

template <typename T, int size>
class StaticArray {
protected:
    T data[size];
public:
    int getSize() const {
        return size;
    }
};

template <typename T, int size>
class SafeArray : public StaticArray<T, size> {
public:
    T& operator[](int index) {
        if (index < 0 || index >= size) {
            throw IndexOutOfBoundsException();
        }
        return this->data[index];
    }
    
    const T& operator[](int index) const {
        if (index < 0 || index >= size) {
            throw IndexOutOfBoundsException();
        }
        return this->data[index];
    }
};

void checkIndex(int index, int max_size) noexcept {
    if (index < 0 || index >= max_size) {
        cout << "Warning: index would be out of bounds!" << endl;
    } else {
        cout << "Index is valid." << endl;
    }
}

int main() {
    cout << "--- Zadanie 1, 2, 3 ---" << endl;
    Vector2D v1(2.5, 4.0);
    Vector2D v2(1.5, 2.0);
    Vector2D v3(2.5, 4.0);
    
    cout << "v1 = " << v1 << endl;
    cout << "v2 = " << v2 << endl;
    
    Vector2D sum = v1 + v2;
    Vector2D diff = v1 - v2;
    
    cout << "v1 + v2 = " << sum << endl;
    cout << "v1 - v2 = " << diff << endl;
    
    cout << boolalpha;
    cout << "v1 == v3: " << (v1 == v3) << endl;
    cout << "v1 != v2: " << (v1 != v2) << endl;

    cout << "\n--- Zadanie 4 & 5 & 7 ---" << endl;
    Box<int> intBox(123);
    cout << "intBox: " << intBox.getValue() << endl;
    
    Box<string> stringBox("Hello C++");
    cout << "stringBox: " << stringBox.getValue() << endl;

    cout << "\n--- Zadanie 6 & 8 & 9 ---" << endl;
    SafeArray<int, 5> arr;
    for (int i = 0; i < arr.getSize(); i++) {
        arr[i] = (i + 1) * 10;
    }
    
    cout << "Array elements:" << endl;
    for (int i = 0; i < arr.getSize(); i++) {
        cout << "arr[" << i << "] = " << arr[i] << endl;
    }
    
    checkIndex(2, arr.getSize());
    checkIndex(5, arr.getSize());
    
    try {
        cout << "Trying to access arr[5]..." << endl;
        cout << arr[5] << endl;
    }
    catch (const exception& e) {
        cout << "Caught exception: " << e.what() << endl;
    }

    return 0;
}
