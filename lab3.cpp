#include <iostream>
#include <cmath>
#include <stdexcept>
#include <utility>

using namespace std;

class Polynomial {
private:
    double* coeff_;   // коэффициенты: coeff_[i] — коэффициент при x^i
    int degree_;      // степень полинома

    static constexpr double EPS = 1e-9;

    // Удаление незначащих старших нулей
    void normalize() {
        while (degree_ > 0 && abs(coeff_[degree_]) < EPS) {
            --degree_;
        }
        if (degree_ == 0 && abs(coeff_[0]) < EPS) {
            coeff_[0] = 0.0;
        }
    }

    double getCoeff(int i) const {
        return (i >= 0 && i <= degree_) ? coeff_[i] : 0.0;
    }

    bool isZero() const {
        for (int i = 0; i <= degree_; ++i) {
            if (abs(coeff_[i]) >= EPS) return false;
        }
        return true;
    }

public:
    // Конструктор по умолчанию: нулевой полином
    Polynomial() : coeff_(new double[1]()), degree_(0) {
        coeff_[0] = 0.0;
    }

    // Деструктор
    ~Polynomial() {
        delete[] coeff_;
    }

    // Конструктор копирования
    Polynomial(const Polynomial& other) : coeff_(nullptr), degree_(0) {
        double* newCoeff = new double[other.degree_ + 1];
        for (int i = 0; i <= other.degree_; ++i) {
            newCoeff[i] = other.coeff_[i];
        }
        coeff_ = newCoeff;
        degree_ = other.degree_;
    }

    // Конструктор перемещения
    Polynomial(Polynomial&& other) noexcept : coeff_(other.coeff_), degree_(other.degree_) {
        other.coeff_ = nullptr;
        other.degree_ = 0;
    }

    // Оператор присваивания копированием
    Polynomial& operator=(const Polynomial& other) {
        if (this != &other) {
            double* newCoeff = new double[other.degree_ + 1];
            for (int i = 0; i <= other.degree_; ++i) {
                newCoeff[i] = other.coeff_[i];
            }
            delete[] coeff_;
            coeff_ = newCoeff;
            degree_ = other.degree_;
        }
        return *this;
    }

    // Оператор присваивания перемещением
    Polynomial& operator=(Polynomial&& other) noexcept {
        if (this != &other) {
            delete[] coeff_;
            coeff_ = other.coeff_;
            degree_ = other.degree_;
            other.coeff_ = nullptr;
            other.degree_ = 0;
        }
        return *this;
    }

    // Доступ к коэффициенту при x^i
    double& operator[](int i) {
        if (i < 0 || i > degree_) {
            throw out_of_range("Polynomial index out of range");
        }
        return coeff_[i];
    }

    double operator[](int i) const {
        if (i < 0 || i > degree_) {
            throw out_of_range("Polynomial index out of range");
        }
        return coeff_[i];
    }

    // Вычисление значения полинома в точке x
    double operator()(double x) const {
        double result = 0.0;
        for (int i = degree_; i >= 0; --i) {
            result = result * x + coeff_[i];
        }
        return result;
    }

    // Сложение полиномов
    Polynomial operator+(const Polynomial& other) const {
        int maxDeg = degree_ > other.degree_ ? degree_ : other.degree_;
        Polynomial result;
        delete[] result.coeff_;
        result.coeff_ = new double[maxDeg + 1]();
        result.degree_ = maxDeg;

        for (int i = 0; i <= maxDeg; ++i) {
            result.coeff_[i] = getCoeff(i) + other.getCoeff(i);
        }
        result.normalize();
        return result;
    }

    // Вычитание полиномов
    Polynomial operator-(const Polynomial& other) const {
        int maxDeg = degree_ > other.degree_ ? degree_ : other.degree_;
        Polynomial result;
        delete[] result.coeff_;
        result.coeff_ = new double[maxDeg + 1]();
        result.degree_ = maxDeg;

        for (int i = 0; i <= maxDeg; ++i) {
            result.coeff_[i] = getCoeff(i) - other.getCoeff(i);
        }
        result.normalize();
        return result;
    }

    // Умножение полиномов
    Polynomial operator*(const Polynomial& other) const {
        int newDeg = degree_ + other.degree_;
        Polynomial result;
        delete[] result.coeff_;
        result.coeff_ = new double[newDeg + 1]();
        result.degree_ = newDeg;

        for (int i = 0; i <= degree_; ++i) {
            if (abs(coeff_[i]) < EPS) continue;
            for (int j = 0; j <= other.degree_; ++j) {
                result.coeff_[i + j] += coeff_[i] * other.coeff_[j];
            }
        }
        result.normalize();
        return result;
    }

    // Умножение полинома на скаляр
    Polynomial operator*(double scalar) const {
        Polynomial result;
        delete[] result.coeff_;
        result.coeff_ = new double[degree_ + 1];
        result.degree_ = degree_;

        for (int i = 0; i <= degree_; ++i) {
            result.coeff_[i] = coeff_[i] * scalar;
        }
        result.normalize();
        return result;
    }

    friend Polynomial operator*(double scalar, const Polynomial& p) {
        return p * scalar;
    }

    // Сравнение с учётом погрешности
    bool operator==(const Polynomial& other) const {
        int maxDeg = degree_ > other.degree_ ? degree_ : other.degree_;
        for (int i = 0; i <= maxDeg; ++i) {
            if (abs(getCoeff(i) - other.getCoeff(i)) > EPS) {
                return false;
            }
        }
        return true;
    }

    bool operator!=(const Polynomial& other) const {
        return !(*this == other);
    }

    // Префиксный ++: взятие первообразной с нулевой константой
    Polynomial& operator++() {
        int newDeg = degree_ + 1;
        double* newCoeff = new double[newDeg + 1]();
        newCoeff[0] = 0.0;

        for (int i = 0; i <= degree_; ++i) {
            newCoeff[i + 1] = coeff_[i] / (i + 1);
        }

        delete[] coeff_;
        coeff_ = newCoeff;
        degree_ = newDeg;
        normalize();
        return *this;
    }

    // Постфиксный ++: увеличение степени на 1 (добавление нулевого старшего коэффициента)
    Polynomial operator++(int) {
        Polynomial old(*this);

        int newDeg = degree_ + 1;
        double* newCoeff = new double[newDeg + 1]();
        for (int i = 0; i <= degree_; ++i) {
            newCoeff[i] = coeff_[i];
        }
        newCoeff[newDeg] = 0.0;

        delete[] coeff_;
        coeff_ = newCoeff;
        degree_ = newDeg;
        return old;
    }

    // Префиксный --: взятие производной, возврат копии исходного полинома
    Polynomial operator--() {
        Polynomial old(*this);

        if (degree_ == 0) {
            delete[] coeff_;
            coeff_ = new double[1]();
            coeff_[0] = 0.0;
            degree_ = 0;
        } else {
            double* newCoeff = new double[degree_]; // размер = old degree
            for (int i = 1; i <= degree_; ++i) {
                newCoeff[i - 1] = coeff_[i] * i;
            }
            delete[] coeff_;
            coeff_ = newCoeff;
            --degree_;
            normalize();
        }
        return old;
    }

    // Постфиксный --: уменьшение степени на 1 (удаление старшего коэффициента)
    Polynomial operator--(int) {
        Polynomial old(*this);

        if (degree_ > 0) {
            double* newCoeff = new double[degree_]; // размер = old degree
            for (int i = 0; i < degree_; ++i) {
                newCoeff[i] = coeff_[i];
            }
            delete[] coeff_;
            coeff_ = newCoeff;
            --degree_;
        } else {
            delete[] coeff_;
            coeff_ = new double[1]();
            coeff_[0] = 0.0;
            degree_ = 0;
        }
        return old;
    }

    // Возведение в неотрицательную целую степень
    Polynomial operator^(int n) const {
        if (n < 0) {
            throw invalid_argument("Negative power is not allowed");
        }

        Polynomial result;
        result.coeff_[0] = 1.0; // 1
        if (n == 0) return result;

        Polynomial base(*this);
        for (int i = 0; i < n; ++i) {
            result = result * base;
        }
        return result;
    }

    // Остаток от деления полинома на полином
    Polynomial operator%(const Polynomial& divisor) const {
        Polynomial remainder(*this);
        remainder.normalize();

        Polynomial div(divisor);
        div.normalize();

        if (div.isZero()) {
            throw invalid_argument("Division by zero polynomial");
        }

        while (!remainder.isZero() && remainder.degree_ >= div.degree_) {
            int shift = remainder.degree_ - div.degree_;
            double factor = remainder.coeff_[remainder.degree_] / div.coeff_[div.degree_];

            for (int i = 0; i <= div.degree_; ++i) {
                remainder.coeff_[i + shift] -= factor * div.coeff_[i];
            }
            remainder.normalize();
        }

        return remainder;
    }

    // Степень полинома
    int Degree() const {
        return degree_;
    }

    // Ввод: степень, затем коэффициенты a0, a1, ..., an
    friend istream& operator>>(istream& is, Polynomial& p) {
        int n;
        is >> n;
        if (!is) return is;

        if (n < 0) {
            is.setstate(ios::failbit);
            return is;
        }

        Polynomial temp;
        delete[] temp.coeff_;
        temp.coeff_ = new double[n + 1]();
        temp.degree_ = n;

        for (int i = 0; i <= n; ++i) {
            is >> temp.coeff_[i];
        }

        if (is) {
            temp.normalize();
            p = move(temp);
        }
        return is;
    }

    // Вывод: a0 + a1x + a2x^2 + ...
    friend ostream& operator<<(ostream& os, const Polynomial& p) {
        bool first = true;

        for (int i = 0; i <= p.degree_; ++i) {
            double c = p.coeff_[i];
            if (abs(c) < Polynomial::EPS) continue;

            if (!first) {
                if (c > 0) {
                    os << " + ";
                } else {
                    os << " - ";
                    c = -c;
                }
            } else {
                if (c < 0) {
                    os << "-";
                    c = -c;
                }
            }

            if (i == 0) {
                os << c;
            } else {
                if (abs(c - 1.0) > Polynomial::EPS) {
                    os << c;
                }
                os << "x";
                if (i > 1) {
                    os << "^" << i;
                }
            }
            first = false;
        }

        if (first) {
            os << "0";
        }
        return os;
    }
};

// Пример использования
int main() {
    Polynomial p, q;

    cout << "Enter polynomial p (degree then coefficients): ";
    cin >> p;
    cout << "p = " << p << "\n";

    cout << "Enter polynomial q (degree then coefficients): ";
    cin >> q;
    cout << "q = " << q << "\n";

    cout << "p + q = " << p + q << "\n";
    cout << "p - q = " << p - q << "\n";
    cout << "p * q = " << p * q << "\n";
    cout << "p * 2.5 = " << p * 2.5 << "\n";
    cout << "p == q: " << (p == q) << "\n";
    cout << "p(2) = " << p(2.0) << "\n";

    Polynomial r = p;
    ++r;
    cout << "++p = " << r << "\n";

    Polynomial s = p;
    s++;
    cout << "p++ = " << s << "\n";

    Polynomial t = p;
    Polynomial old1 = --t;
    cout << "--p = " << t << " (old = " << old1 << ")\n";

    Polynomial u = p;
    Polynomial old2 = u--;
    cout << "p-- = " << u << " (old = " << old2 << ")\n";

    cout << "p^3 = " << (p ^ 3) << "\n";
    cout << "p % q = " << (p % q) << "\n";

    return 0;
}//rvalue lvalue, explicit, [],конструктор polynom(double value), 5 + polynom, friend почему без него не работает оператор умножения?