#ifndef BIG_NUMBER_HPP
#define BIG_NUMBER_HPP

#include <limits>
#include <string>
#include <vector>

typedef unsigned short BASE;
typedef unsigned long long int DBASE;

// typedef unsigned short BASE;
// typedef unsigned int DBASE;
#define BASE_SIZE (sizeof(BASE) * 8)

#define SAFE_MULTIPLY(a, b) (static_cast<DBASE>(a) * static_cast<DBASE>(b))
#define SAFE_ADD(a, b) (static_cast<DBASE>(a) + static_cast<DBASE>(b))
#define SAFE_SUB(a, b) (static_cast<DBASE>(a) - static_cast<DBASE>(b))
#define BASENUM ((DBASE)1 << BASE_SIZE)

constexpr DBASE TB = std::numeric_limits<BASE>::max();

using namespace std;

class BigNumber {
    bool sign;
    vector<BASE> coefficients;

public:
    // Конструктор и деструктор
    BigNumber();
    BigNumber(long long int num, int mode = 1);
    BigNumber(string& str, int mode = 1);
    // Конструктор копирования
    BigNumber(const BigNumber& obj)
        : sign(obj.sign), coefficients(obj.coefficients) {}

    // Конструктор перемещения
    BigNumber(BigNumber&& obj)
        : sign(obj.sign), coefficients(std::move(obj.coefficients)) {}
    
    ~BigNumber() = default;

    // операции сравнения
    bool operator==(BigNumber& BigNumber);
    bool operator!=(BigNumber& BigNumber);
    bool operator>(const BigNumber& BigNumber) const;
    bool operator>=(const BigNumber& BigNumber) const;
    bool operator<(const BigNumber& BigNumber) const;
    bool operator<=(BigNumber& BigNumber);

    // другое
    int getCoefLength() const;
    vector<BASE> getCoefficients() const;
    bool getSign() const;
    void reverseSign();
    void deleteLeadZeros();
    void square();


    // Теоретико числовые методы
    BigNumber fastSquare();
    BigNumber fastPow(DBASE power);
    BigNumber BarrettReduction(BigNumber m, BigNumber z);

    BigNumber getSum(BigNumber& other);
    BigNumber getDifference(BigNumber& other);
    BigNumber getDiv(BigNumber& other);
    BigNumber getBase() {
        BigNumber base;
        base.coefficients.push_back(1);
        base.sign = 0;
        return base;
    }
    // другие операции
    BigNumber operator=(const BigNumber& BigNumber);

    BigNumber operator+(BigNumber& other);
    BigNumber operator+(const BASE& num);
    BigNumber operator+=(const BASE& num);
    BigNumber operator+=(BigNumber& other);

    BigNumber operator-(BigNumber& other);
    BigNumber operator-(const BASE& num);
    BigNumber operator-=(const BASE& num);
    BigNumber operator-=(BigNumber& other);

    BigNumber operator*(const BASE& num);
    BigNumber operator*(const BigNumber& other);
    BigNumber operator*=(const BigNumber& other);

    BigNumber operator/(const BASE& num);
    BigNumber operator/(BigNumber& other);
    BigNumber operator%(BigNumber& other);

    bool operator==(const BigNumber& other) const;
    BigNumber operator/=(const BASE& num);
    BigNumber operator%(const BASE& num);
    // ввод вывод
    string HexString() const;
    void OutputInHex() const;
    string DecString();
    BigNumber OutputInDec(string& str);

    BigNumber shift(int x) {
        BigNumber result;

        if (x > 0) {
            result.coefficients.reserve(coefficients.size() + x);
            result.coefficients.resize(x, 0);
            result.coefficients.insert(result.coefficients.end(),
                                       coefficients.begin(), coefficients.end());
        } else if (x < 0) {
            int shift_size = static_cast<int>(coefficients.size()) + x;
            if (shift_size <= 0) {
                result.coefficients.reserve(1);
                result.coefficients.push_back(0);
            } else {
                result.coefficients.reserve(shift_size);
                result.coefficients.insert(result.coefficients.end(),
                                           coefficients.begin() - x,
                                           coefficients.end());
            }
        } else {
            result.coefficients.reserve(coefficients.size());
            result.coefficients = coefficients;
        }

        result.deleteLeadZeros();
        result.sign = this->sign;
        return result;
    }

    friend ostream& operator<<(ostream&, const BigNumber&);
    friend istream& operator>>(istream&, BigNumber&);
};

#endif