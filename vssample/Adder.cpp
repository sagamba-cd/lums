#include <iostream>
using namespace std;

class Vector3D {
private:
    float x, y, z;

public:
    // Constructor
    Vector3D(float x = 0, float y = 0, float z = 0) {
        this->x = x;
        this->y = y;
        this->z = z;
    }

    // Overload + operator (vector addition)
    Vector3D operator+(const Vector3D& v) {
        return Vector3D(x + v.x, y + v.y, z + v.z);
    }

    // Overload * operator (vector * scalar)
    Vector3D operator*(float scalar) {
        return Vector3D(x * scalar, y * scalar, z * scalar);
    }

    // Input function
    void input() {
        cout << "Enter x, y, z: ";
        cin >> x >> y >> z;
    }

    // Display function
    void display() {
        cout << "(" << x << ", " << y << ", " << z << ")";
    }
};

int main() {
    Vector3D v1, scaled;
    float scalar;

    cout << "Input a vector:\n";
    v1.input();

    cout << "Enter a scalar value: ";
    cin >> scalar;

    // Multiply vector by scalar
    scaled = v1 * scalar;

    cout << "Result of multiplying ";
    v1.display();
    cout << " by " << scalar << " = ";
    scaled.display();
    cout << endl;

    return 0;
}
