#include <iostream>
#include <cmath>

using namespace std;

class Fraction {
private:
    int numerator;
    int denominator;

  
    int gcd(int a, int b) {
        a = abs(a);
        b = abs(b);
        while (b != 0) {
            int temp = b;
            b = a % b;
            a = temp;
        }
        return a == 0 ? 1 : a;
    }

    void reduce() {
        if (denominator == 0) {
            denominator = 1; 
        }

        int gcd_val = gcd(numerator, denominator);
        numerator /= gcd_val;
        denominator /= gcd_val;

       
        if (denominator < 0) {
            numerator = -numerator;
            denominator = -denominator;
        }
    }

public:
    
    Fraction(int num = 0, int den = 1) : numerator(num), denominator(den) {
        reduce();
    }

    
    Fraction operator+(const Fraction& other) const {
        return Fraction(numerator * other.denominator + other.numerator * denominator,
            denominator * other.denominator);
    }

   
    Fraction operator-(const Fraction& other) const {
        return Fraction(numerator * other.denominator - other.numerator * denominator,
            denominator * other.denominator);
    }

    
    Fraction operator*(const Fraction& other) const {
        return Fraction(numerator * other.numerator,
            denominator * other.denominator);
    }

    Fraction operator/(const Fraction& other) const {
        return Fraction(numerator * other.denominator,
            denominator * other.numerator);
    }

   
    Fraction operator-() const {
        return Fraction(-numerator, denominator);
    }

   
    Fraction& operator++() {
        numerator += denominator; 
        reduce();
        return *this;
    }

    
    Fraction operator++(int) {
        Fraction temp = *this;    
        numerator += denominator;
        reduce();
        return temp;              
    }
    Fraction& operator--() {
        numerator -= denominator;
        reduce();
        return *this;
    }

   
    Fraction operator--(int) {
        Fraction temp = *this;
        numerator -= denominator;
        reduce();
        return temp;
    }

    
    friend ostream& operator<<(ostream& os, const Fraction& f) {
        os << f.numerator << "/" << f.denominator;
        return os;
    }
};

int main() {
    setlocale(LC_ALL, "Russian");

    int n1, d1, n2, d2;

    cout << "Введите числитель дроби 1: ";
    cin >> n1;
    cout << "Введите знаменатель дроби 1: ";
    cin >> d1;

    cout << "Введите числитель дроби 2: ";
    cin >> n2;
    cout << "Введите знаменатель дроби 2: ";
    cin >> d2;

    Fraction f1(n1, d1);
    Fraction f2(n2, d2);

   
    cout << f1 << " - " << f2 << " = " << (f1 - f2) << endl;
    cout << f1 << " * " << f2 << " = " << (f1 * f2) << endl;
    cout << f1 << " / " << f2 << " = " << (f1 / f2) << endl;

   
    Fraction orig_f1 = f1;

    
    cout << "++" << orig_f1 << " * " << f2 << " = " << (++f1 * f2) << endl;
    cout << "Значение дроби 1 = " << f1 << endl;

    
    Fraction f1_before_dec = f1;

    
    cout << f1_before_dec << "-- * " << f2 << " = " << (f1-- * f2) << endl;
    cout << "Значение дроби 1 = " << f1 << endl;

    return 0;
}