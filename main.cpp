#include <iostream>
#include <iomanip>
#include <cmath>
#include <string>
#include <sstream>
#include <numeric>

using std::cout;
using std::cin;
using std::endl;
using std::string;
using std::stringstream;

using namespace std;

class Complex {
private:
    double re;
    double im;

public:
    // Конструкторы
    Complex() : re(0), im(0) {}

    Complex(double x, double y) : re(x), im(y) {}

    // Сеттеры
    void set_re(double re) {
        this->re = re;
    }

    void set_im(double im) {
        this->im = im;
    }

    // Геттеры
    double get_re() const {
        return re;
    }

    double get_im() const {
        return im;
    }

    // Модуль комплексного числа
    double abs() const {
        return std::sqrt(re * re + im * im);
    }

    // Аргумент комплексного числа
    double arg() const {
        return std::atan2(im, re);
    }

    // Алгебраическая форма
    string to_string() const {
        stringstream ss;
        ss << std::fixed << std::setprecision(2);

        if (re == 0 && im == 0) {
            ss << "0";
        }
        else if (re == 0) {
            ss << im << "i";
        }
        else if (im == 0) {
            ss << re;
        }
        else {
            ss << re;
            ss << ((im > 0) ? " + " : " - ");
            ss << std::fabs(im) << "i";
        }

        return ss.str();
    }

    // Тригонометрическая форма
    string to_string_trig() const {
        stringstream ss;
        ss << std::fixed << std::setprecision(2);

        double r = abs();
        double phi = arg();

        if (r == 0) {
            ss << "0";
        }
        else {
            ss << r << " * (cos(" << phi << ") + i*sin(" << phi << "))";
        }

        return ss.str();
    }

    // Экспоненциальная форма
    string to_string_exp() const {
        stringstream ss;
        ss << std::fixed << std::setprecision(2);

        double r = abs();
        double phi = arg();

        if (r == 0) {
            ss << "0";
        }
        else {
            ss << r << " * e^(";
            ss << ((phi >= 0) ? "i*" : "-i*");
            ss << std::fabs(phi) << ")";
        }

        return ss.str();
    }

    // Арифметические операции
    Complex add(const Complex& z) const {
        return Complex(re + z.re, im + z.im);
    }

    Complex sub(const Complex& z) const {
        return Complex(re - z.re, im - z.im);
    }

    Complex mult(const Complex& z) const {
        return Complex(
            re * z.re - im * z.im,
            re * z.im + im * z.re
        );
    }

    Complex div(const Complex& z) const {
        double denominator = z.re * z.re + z.im * z.im;


        if (denominator == 0) {
            cout << "Ошибка: деление на ноль!" << endl;
            return Complex(0, 0);
        }

        return Complex(
            (re * z.re + im * z.im) / denominator,
            (im * z.re - re * z.im) / denominator
        );
    }

    friend ostream& operator<<(ostream& os, const Complex& z);
    friend istream& operator>>(istream& is, Complex& z);


    // Переопределение операторов
    Complex& operator=(const Complex& z)
    {
        if (this != &z)
        {
            re = z.re;
            im = z.im;
        }
        return *this;
    }

    Complex operator+(const Complex& z) const
    {
        return add(z);
    };

    Complex operator-(const Complex& z) const
    {
        return sub(z);
    }

    Complex operator*(const Complex& z) const
    {
        return mult(z);
    }

    Complex operator/(const Complex& z) const
    {
        return div(z);
    }

    Complex& operator--()
    {
        re = re - 1;
        im = im - 1;
        return *this;
    }

    Complex operator--(int) {
        Complex temp = *this;
        re -= 1;
        im -= 1;
        return temp;
    }

    Complex& operator++()
    {
        re = re + 1;
        im = im + 1;
        return *this;
    }

    Complex operator++(int)
    {
        Complex temp = *this;
        re = re + 1;
        im = im - 1;
        return temp;
    }

    bool operator==(const Complex& z) const
    {
        return this-> abs() == z.abs();
    }

    bool operator!=(const Complex& z) const
    {
        return this-> abs() != z.abs();
    }

    bool operator<(const Complex& z) const
    {
        return this-> abs() < z.abs();
    }

    bool operator>(const Complex& z) const
    {
        return this-> abs() > z.abs();
    }

};

std::ostream& operator<<(ostream& os, const Complex& z)
{
    if (z.re == 0 && z.im == 0) {
        os << "0";
    }
    else if (z.re == 0) {
        os << z.im << "i";
    }
    else if (z.im == 0) {
        os << z.re;
    }
    else {
        os << z.re;
        os << ((z.im > 0) ? " + " : " - ");
        os << std::fabs(z.im) << "*i";
    }

    return os;
}

std::istream& operator>>(std::istream& is, Complex& z)
{
    is >> z.re;
    is >> z.im;
    return is;
}


class Rational
{
    private:
    int numerator;
    int denominator;

    void simplify()
    {
        if (denominator == 0)
        {
            denominator= 1;
            numerator = 0;
            return;
        }

        if (denominator < 0)
        {
            numerator = -numerator;
            denominator= -denominator;
        }
        int gcd = std::gcd(std::abs(numerator), denominator);
        numerator /= gcd;
        denominator/= gcd;
    }



    public:
    Rational()
    {
        this->numerator = 0;
        this->denominator = 1;
        simplify();
    }

    Rational(const int numerator,const int denominator)
    {
        this->numerator = numerator;
        this->denominator = denominator;
        simplify();
    }


    int Numerator() const
    {
        return numerator;
    }

    int Denominator() const
    {
        return denominator;
    }


    Rational operator+(const Rational& r)
    {
        int newNumerator = this->numerator * r.denominator + r.numerator * this->denominator;
        int newDenominator = this->denominator * r.denominator;
        return Rational(newNumerator, newDenominator);
    }

    Rational operator-(const Rational& r)
    {
        int newNumenator = this->numerator * r.numerator - r.numerator * this->denominator;
        int newDenominator = this->denominator * r.numerator;
        return Rational(newNumenator, newDenominator);
    }

    Rational operator*(const Rational& r)
    {
        int newNumerator = this->numerator * r.numerator;
        int newDenominator = this->denominator * r.denominator;
        return Rational(newNumerator, newDenominator);
    }

    Rational operator/(const Rational& r)
    {
        int newNumerator = this->numerator * r.denominator;
        int newDenominator = this->denominator * r.numerator;
        return Rational(newNumerator, newDenominator);
    }


    Rational operator+(int value) const {
        return Rational(numerator + value * denominator, denominator);
    }


    Rational operator-(int value) const {
        return Rational(numerator - value * denominator, denominator);
    }

    Rational operator*(int value) const {
        return Rational(numerator * value, denominator);
    }

    Rational operator/(int value) const {
        if (value == 0) {
            throw std::invalid_argument("Division by zero");
        }
        return Rational(numerator, denominator * value);
    }

    friend Rational operator+(int value, const Rational& r) {
        return Rational(r.numerator + value * r.denominator, r.denominator);
    }

    friend Rational operator-(int value, const Rational& r) {
        return Rational(r.numerator - value * r.denominator, r.denominator);
    }

    friend Rational operator*(int value, const Rational& r)
    {
        return Rational(r.numerator * value, r.denominator);
    }

    friend Rational operator/(int value, const Rational& r) {
        return Rational(r.numerator, r.denominator*value);
    }

    //Унарные операторы
    Rational operator+() const
    {
        return *this;  // унарный плюс ничего не меняет
    }

    Rational operator-() const
    {
        return Rational(-numerator, denominator);
    }
    // Составные операторы присваивания

    Rational& operator+=(const Rational& r)
    {
        *this = *this + r;
        return *this;
    }

    Rational& operator-=(const Rational& other)
    {
        *this = *this - other;
        return *this;
    }

    Rational& operator*=(const Rational& other)
    {
        *this = *this * other;
        return *this;
    }

    Rational& operator/=(const Rational& r)
    {
        *this = *this / r;
        return *this;
    }

    // Операторы сравнения
    bool operator<(const Rational& r) const {
        return numerator * r.denominator < r.numerator * denominator;
    }

    bool operator>(const Rational& r) const {
        return r < *this;
    }

    bool operator<=(const Rational& r) const {
        return !(*this > r);
    }

    bool operator>=(const Rational& r) const {
        return !(*this < r);
    }

    bool operator==(const Rational& r) const
    {
        return numerator == r.numerator && denominator == r.denominator;
    }

    bool operator!=(const Rational& r) const
    {
        return !(*this == r);
    }

    friend std::ostream& operator<<(std::ostream& os, const Rational& r)
    {
        if (r.denominator == 1) {
            os << r.numerator;
        } else {
            os << r.numerator << "/" << r.denominator;
        }
        return os;
    }

    friend std::istream& operator>>(std::istream& is, Rational& r)
    {
        int num, den;
        char slash;
        is >> num >> slash >> den;
        if (slash == '/') {
            r = Rational(num, den);
        } else {
            is.setstate(std::ios::failbit);
        }
        return is;
    }


    void print()
    {
        cout << numerator << "/" << denominator << endl;
    }

    ~Rational() = default;
};



int main()
{
    // 1. Constructors
    cout << "1. Testing constructors:\n";
    Complex c1;
    Complex c2(3, 4);
    Complex c3(c2);
    cout << endl;

    // 2. Assignment operator
    cout << "2. Testing assignment operator:\n";
    Complex c4;
    c4 = c2;
    cout << "c4 = " << c4 << endl << endl;

    // 3. Arithmetic operations
    cout << "3. Testing arithmetic operations:\n";
    cout << "c2 = " << c2 << endl;
    cout << "c3 = " << c3 << endl;

    Complex complex_sum = c2 + c3;
    cout << "c2 + c3 = " << complex_sum << endl;

    Complex complex_diff = c2 - c3;
    cout << "c2 - c3 = " << complex_diff << endl;

    Complex complex_prod = c2 * c3;
    cout << "c2 * c3 = " << complex_prod << endl;

    Complex complex_quot = c2 / c3;
    cout << "c2 / c3 = " << complex_quot << endl << endl;

    // 4. Increment and decrement
    cout << "4. Testing increment and decrement:\n";
    Complex c5(1, 2);
    cout << "Initial c5 = " << c5 << endl;

    cout << "Prefix ++c5 = " << ++c5 << endl;
    cout << "After prefix: c5 = " << c5 << endl;

    cout << "Postfix c5++ = " << c5++ << endl;
    cout << "After postfix: c5 = " << c5 << endl;

    cout << "Prefix --c5 = " << --c5 << endl;
    cout << "After prefix: c5 = " << c5 << endl;

    cout << "Postfix c5-- = " << c5-- << endl;
    cout << "After postfix: c5 = " << c5 << endl << endl;

    // 5. Logical operations (comparison by modulus)
    cout << "5. Testing logical operations:\n";
    Complex c6(3, 4);   // |5|
    Complex c7(5, 0);   // |5|
    Complex c8(1, 2);   // |2.236|

    cout << "c6 > c8: " << (c6 > c8 ? "true" : "false") << endl;
    cout << "c6 < c8: " << (c6 < c8 ? "true" : "false") << endl;
    cout << "c6 == c7: " << (c6 == c7 ? "true" : "false") << endl;
    cout << "c6 != c8: " << (c6 != c8 ? "true" : "false") << endl << endl;

    // 6. Input/Output
    cout << "6. Testing input/output:\n";
    Complex c9;
    cout << "Enter complex number (real and imaginary parts):\n";
    cin >> c9;
    cout << "You entered: " << c9 << endl << endl;

    // 7. Demonstration of copy constructor
    cout << "7. Demonstration of copy constructor:\n";
    Complex c10 = c2;  // Copy constructor called
    cout << "c10 = " << c10 << endl;

    cout << "\n========== Rational Class Demonstration ==========\n\n";


    // 1. Constructors and fraction reduction
    cout << "1. Testing constructors and fraction reduction:\n";
    Rational r1;                    // 0/1
    Rational r2(2, 4);              // 1/2
    Rational r3(3, 6);              // 1/2
    Rational r4(-2, -4);            // 1/2
    Rational r5(6, -8);             // -3/4
    cout << endl;

    // 2. Copy constructor and assignment operator
    cout << "2. Testing copy constructor and assignment operator:\n";
    Rational r6(r2);                // Copy constructor
    Rational r7;
    r7 = r2;                        // Assignment operator
    cout << endl;

    // 3. Arithmetic operations
    cout << "3. Testing arithmetic operations:\n";
    Rational a(1, 2);   // 1/2
    Rational b(1, 3);   // 1/3

    cout << "a = " << a << endl;
    cout << "b = " << b << endl;

    Rational rational_sum = a + b;
    cout << "a + b = " << rational_sum << " (should be 5/6)" << endl;

    Rational rational_diff = a - b;
    cout << "a - b = " << rational_diff << " (should be 1/6)" << endl;

    Rational rational_prod = a * b;
    cout << "a * b = " << rational_prod << " (should be 1/6)" << endl;

    Rational rational_quot = a / b;
    cout << "a / b = " << rational_quot << " (should be 3/2)" << endl << endl;

    // 4. Operations with int
    cout << "4. Testing operations with int:\n";
    cout << "a = " << a << endl;
    cout << "a + 2 = " << (a + 2) << " (should be 5/2)" << endl;
    cout << "2 + a = " << (2 + a) << " (should be 5/2)" << endl;
    cout << "a - 1 = " << (a - 1) << " (should be -1/2)" << endl;
    cout << "a * 3 = " << (a * 3) << " (should be 3/2)" << endl;
    cout << "a / 2 = " << (a / 2) << " (should be 1/4)" << endl;


    // 5. Unary operators
    cout << "5. Testing unary operators:\n";
    cout << "a = " << a << endl;
    cout << "+a = " << (+a) << endl;
    cout << "-a = " << (-a) << endl << endl;

    // 6. Compound assignment operators
    cout << "6. Testing compound assignment operators:\n";
    Rational c(1, 2);
    cout << "c = " << c << endl;

    c += Rational(1, 3);
    cout << "c += 1/3: c = " << c << endl;

    c -= Rational(1, 6);
    cout << "c -= 1/6: c = " << c << endl;

    c *= Rational(2, 1);
    cout << "c *= 2: c = " << c << endl;

    c /= Rational(3, 1);
    cout << "c /= 3: c = " << c << endl << endl;

    // 7. Comparison operators
    cout << "7. Testing comparison operators:\n";
    Rational r10(1, 2);   // 1/2
    Rational r11(2, 4);   // 1/2
    Rational r12(2, 3);   // 2/3

    cout << "r10 = " << r10 << endl;
    cout << "r11 = " << r11 << endl;
    cout << "r12 = " << r12 << endl;

    cout << "r10 == r11: " << (r10 == r11 ? "true" : "false") << endl;
    cout << "r10 != r12: " << (r10 != r12 ? "true" : "false") << endl;
    cout << "r10 < r12: " << (r10 < r12 ? "true" : "false") << endl;
    cout << "r10 > r12: " << (r10 > r12 ? "true" : "false") << endl << endl;

    // 8. Input/Output
    cout << "8. Testing input/output:\n";
    Rational r13;
    cout << "Enter rational number in format numerator/denominator: ";
    cin >> r13;
    cout << "You entered: " << r13 << endl << endl;

    // 9. Additional tests
    cout << "9. Additional tests:\n";
    cout << "Creating fraction 8/12: ";
    Rational r14(8, 12);  // Should reduce to 2/3
    cout << "result: " << r14 << endl;

    cout << "Creating fraction -6/9: ";
    Rational r15(-6, 9);  // Should become -2/3
    cout << "result: " << r15 << endl;

    cout << "Chain operation: 1/2 + 1/3 * 2 = ";
    Rational r16 = a + b * 2;
    cout << r16 << " (should be 7/6)" << endl;

    return  0;
}
