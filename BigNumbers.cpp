#include "BigNumbers.hpp"
#include <algorithm>
#include <iostream>
#include <random>
#include <stdexcept>

using namespace std;

// конструкторы и деструкторы
BigNumber::BigNumber() {
    coefficients.push_back(0);
    sign = 0;
}


BigNumber::BigNumber(long long int num, int mode) {
    if (mode == 1) {
        sign = 0;
        coefficients.resize(2 * num, 0);
    } else {
        if (num < 0) {
            exit(-1);
        } else if (num == 0) {
            coefficients.push_back(0);
            sign = 0;
        } else {
            sign = 0;
            coefficients.resize(num);
            // Вихрь Мерсенна
            random_device rd;
            // Использует аппартные шумы
            mt19937_64 gen(rd());

            int i = 0;
            while (i < num - 1) {
                coefficients[i] = (BASE)gen();
                i++;
            }
            do {
                coefficients[num - 1] = (BASE)gen();
            } while (coefficients[num - 1] == 0);
        }
    }
}

BigNumber::BigNumber(string& str, int mode) {
    if (mode == 0) {
        int j = 0;
        BASE tmp;
        int k = 0;
        // cout << "str " << str << endl;
        if (str.size() > 1) {
            if (str[0] == '-') {
                sign = 1;
                str.erase(0, 1);
            } else {
                sign = 0;
            }
        }
        coefficients.push_back(0);
        for (int i = str.length() - 1; i >= 0; i--) {
            if (k >= BASE_SIZE) {
                coefficients.push_back(0);
                k = 0;
                j++;
            }
            if (str[i] == '_') {
                i--;
            }
            // cout << "str = " << str[i] << " = " << (int)str[i] << endl;
            if (str[i] >= '0' && str[i] <= '9') {
                tmp = str[i] - '0';
            } else if (tolower(str[i]) >= 'a' && tolower(str[i]) <= 'f') {
                tmp = str[i] - 'a' + 10;
            } else {
                cerr << "symbol is not correct ";
                exit(-1);
            }
            // cout << "j = " << j << endl;
            // cout << "tmp = " << tmp << endl;
            // cout << "tmp = " << bitset<BASE_SIZE>(tmp) << endl;
            // cout << "tmp << k = " << bitset<BASE_SIZE>(tmp << k)<< endl;
            // cout << "k = " << k << endl;
            coefficients[j] |= tmp << k;
            k += 4;
            // cout << "coefficients = " << bitset<BASE_SIZE>(coefficients[j]) <<
            // endl;
        }
        this->deleteLeadZeros();
    } else (*this) = OutputInDec(str);
}

bool BigNumber::operator==(BigNumber& BigNumber) {
    if (this->getCoefLength() == BigNumber.getCoefLength() &&
            this->sign == BigNumber.sign) {
        for (int i = 0; i < this->getCoefLength(); i++) {
            if (this->coefficients[i] != BigNumber.coefficients[i]) {
                return false;
            }
        }
    } else {
        return false;
    }
    return true;
}

bool BigNumber::operator!=(BigNumber& BigNumber) {
    return this->operator==(BigNumber) ? 0 : 1;
}

bool BigNumber::operator>(const BigNumber& other) const {
    if (this->sign < other.sign) {
        return 1;
    }
    if (this->sign > other.sign) {
        return 0;
    }

    if (this->getCoefLength() > other.getCoefLength()) {
        return !this->sign;
    } else if (this->getCoefLength() < other.getCoefLength()) {
        return this->sign;
    } else {
        for (int i = this->getCoefLength() - 1; i >= 0; i--) {
            if (this->coefficients[i] > other.coefficients[i]) {
                return !this->sign;
            } else if (this->coefficients[i] < other.coefficients[i]) {
                return this->sign;
            }
        }
        return false;
    }
}

bool BigNumber::operator>=(const BigNumber& other) const {
    if (this->sign < other.sign) {
        return 1;
    } else if (this->sign > other.sign) {
        return 0;
    }

    if (this->getCoefLength() > other.getCoefLength()) {
        return !this->sign;  // Если положительное то true иначе false
    } else if (this->getCoefLength() < other.getCoefLength()) {
        return this->sign;  // Если отрицательное то true иначе false
    } else {
        for (int i = this->getCoefLength() - 1; i >= 0; i--) {
            if (this->coefficients[i] > other.coefficients[i]) {
                return !this->sign;  // Если положительное то true иначе false
            } else if (this->coefficients[i] < other.coefficients[i]) {
                return this->sign;  // Если отрицательное то true иначе false
            }
        }
        return true;
    }
}

bool BigNumber::operator<(const BigNumber& other) const {
    if (this->sign < other.sign) {
        return 0;
    } else if (this->sign > other.sign) {
        return 1;
    }
    if (this->getCoefLength() > other.getCoefLength()) {
        return this->sign;
    } else if (this->getCoefLength() < other.getCoefLength()) {
        return !this->sign;
    } else {
        for (int i = this->getCoefLength() - 1; i >= 0; i--) {
            if (this->coefficients[i] < other.coefficients[i]) {
                return !this->sign;
            } else if (this->coefficients[i] > other.coefficients[i]) {
                return this->sign;
            }
        }
        return false;
    }
}

bool BigNumber::operator<=(BigNumber& other) {
    if (this->sign < other.sign) {
        return 0;
    } else if (this->sign > other.sign) {
        return 1;
    }

    if (this->getCoefLength() > other.getCoefLength()) {
        return this->sign;  // Если положительное то true иначе false
    } else if (this->getCoefLength() < other.getCoefLength()) {
        return !this->sign;  // Если отрицательное то true иначе false
    } else {
        for (int i = this->getCoefLength() - 1; i >= 0; i--) {
            if (this->coefficients[i] < other.coefficients[i]) {
                return !this->sign;  // Если положительное то true иначе false
            } else if (this->coefficients[i] > other.coefficients[i]) {
                return this->sign;  // Если отрицательное то true иначе false
            }
        }
        return true;
    }
}

int BigNumber::getCoefLength() const {
    return coefficients.size();
}

vector<BASE> BigNumber::getCoefficients() const {
    return coefficients;
}

bool BigNumber::getSign() const {
    return sign;
}

void BigNumber::reverseSign() {
    this->sign = !sign;
}

void BigNumber::deleteLeadZeros() {
    while (!coefficients.empty() &&
            static_cast<DBASE>(coefficients.back()) == 0) {
        coefficients.pop_back();
    }
    if (coefficients.empty()) {
        coefficients.push_back(0);
        sign = false;
    }
}

void BigNumber::square() {
    this->sign = 0;
    *this = *this * *this;
}

BigNumber BigNumber::getSum(BigNumber& other) {
    // не оптимальная операция %
    int lenMax = max(this->coefficients.size(), other.coefficients.size());
    int lenMin = min(this->coefficients.size(), other.coefficients.size());

    BASE carry = 0;  // перенос
    DBASE getSum;

    BigNumber result;
    result.sign = this->sign;
    result.coefficients.resize(lenMax);
    for (size_t i = 0; i < lenMin; ++i) {
        DBASE getSum =
            SAFE_ADD(SAFE_ADD(this->coefficients[i], other.coefficients[i]), carry);
        if (getSum <
                static_cast<DBASE>(this->coefficients[i])) {  // Проверка переполнения
            throw std::overflow_error("Addition overflow");
        }
        result.coefficients[i] = static_cast<BASE>(getSum);
        carry = getSum >> BASE_SIZE;
    }
    for (size_t i = lenMin; i < this->coefficients.size(); ++i) {
        getSum = (DBASE)this->coefficients[i] + carry;
        result.coefficients[i] = (BASE)getSum;
        carry = getSum >> BASE_SIZE;
    }
    for (size_t i = lenMin; i < other.coefficients.size(); ++i) {
        getSum = (DBASE)other.coefficients[i] + carry;
        result.coefficients[i] = (BASE)getSum;
        carry = getSum >> BASE_SIZE;
    }
    if (carry > 0) {
        result.coefficients.push_back(carry);
    }
    result.deleteLeadZeros();
    return result;
}

BigNumber BigNumber::getDifference(BigNumber& other) {
    // fix
    // ну не оптимальное поиска заемщика то есть надо со сдвигами а не процентом
    //  + написать циклы подобные getSum
    if (this->operator==(other)) {
        return BigNumber();
    }
    bool whoLarger;
    if (this->sign == 1 && other.sign == 1) {
        whoLarger = other > *this;
    } else {
        whoLarger = *this > other;
    }

    BigNumber largBigNumber = whoLarger ? *this : other;
    BigNumber smallBigNumber = !whoLarger ? *this : other;
    size_t minLen = min(this->getCoefLength(), other.getCoefLength());
    size_t maxLen = max(this->getCoefLength(), other.getCoefLength());

    BASE adder = 0;
    BigNumber result;

    result.sign = whoLarger ? this->sign : !this->sign;

    DBASE tmp;
    result.coefficients.resize(maxLen);
    int j = 0;
    BASE k = 0;
    while (j < minLen) {
        tmp = ((DBASE) static_cast<DBASE>(1) << BASE_SIZE);
        tmp |= largBigNumber.coefficients[j];
        tmp = tmp - smallBigNumber.coefficients[j] - k;
        result.coefficients[j] = (BASE)tmp;
        k = !(tmp >> BASE_SIZE);
        j++;
    }
    while (j < maxLen) {
        tmp = ((DBASE) static_cast<DBASE>(1) << BASE_SIZE) |
              largBigNumber.coefficients[j];
        tmp -= k;
        result.coefficients[j] = (BASE)tmp;
        k = !(tmp >> BASE_SIZE);
        j++;
    }
    if (result.coefficients.size() == 1 && result.coefficients.back() == 0) {
        result.sign = false;
    }

    result.deleteLeadZeros();
    return result;
}

inline BigNumber BigNumber::getDiv(BigNumber& other) {
    BigNumber result;
    return BigNumber();
}

BigNumber BigNumber::operator=(const BigNumber& BigNumber) {
    this->coefficients = BigNumber.coefficients;
    this->sign = BigNumber.sign;
    return *this;
}

BigNumber BigNumber::operator+(BigNumber& other) {
    BigNumber maxim;
    BigNumber lox;
    if (this->operator>(other)) {
        maxim = *this;
        lox = other;
    } else {
        maxim = other;
        lox = *this;
    }
    if (this->sign == other.sign) {
        return this->getSum(other);
    } else {
        lox.reverseSign();
        return maxim.getDifference(lox);
    }
}

BigNumber BigNumber::operator+(const BASE& num) {
    BigNumber result = *this;
    DBASE carry = num;  // Используем DBASE для переноса
    for (size_t i = 0; i < result.coefficients.size() && carry > 0; ++i) {
        carry += static_cast<DBASE>(result.coefficients[i]);
        result.coefficients[i] = static_cast<BASE>(carry);
        carry >>= BASE_SIZE;
    }
    if (carry > 0) {
        result.coefficients.push_back(static_cast<BASE>(carry));
    }
    result.deleteLeadZeros();
    return result;
}

BigNumber BigNumber::operator+=(const BASE& num) {
    *this = *this + num;
    return *this;
}

BigNumber BigNumber::operator+=(BigNumber& other) {
    *this = *this + other;
    return *this;
}

BigNumber BigNumber::operator-(BigNumber& other) {
    BigNumber temp = other;
    if (this->sign == other.sign) {
        return this->getDifference(other);
    } else {
        temp.reverseSign();
        return this->getSum(temp);
    }
}

BigNumber BigNumber::operator-(const BASE& num) {
    BigNumber result = *this;

    if (result < BigNumber(num)) {
        throw std::invalid_argument("Negative result not supported");
    }

    BASE borrow = num;
    int i = 0;

    while (borrow > 0 && i < result.coefficients.size()) {
        if (result.coefficients[i] >= borrow) {
            result.coefficients[i] -= borrow;
            borrow = 0;
        } else {
            result.coefficients[i] = (BASE)((static_cast<DBASE>(1) << BASE_SIZE) +
                                            result.coefficients[i] - borrow);
            borrow = static_cast<BASE>(1);
        }
        ++i;
    }

    result.deleteLeadZeros();
    return result;
}

BigNumber BigNumber::operator-=(const BASE& num) {
    *this = *this - num;
    return *this;
}

BigNumber BigNumber::operator-=(BigNumber& other) {
    *this = *this - other;
    return *this;
}

BigNumber BigNumber::operator*(const BASE& num) {
    if (num == 0) return BigNumber();
    if (num == 1) return *this;

    BigNumber result;
    result.sign = this->sign;
    result.coefficients.resize(this->coefficients.size() + 1, 0);

    DBASE carry = 0;
    const DBASE base = static_cast<DBASE>(1) << BASE_SIZE;

    for (size_t i = 0; i < this->coefficients.size(); ++i) {
        carry = SAFE_ADD(carry, SAFE_MULTIPLY(this->coefficients[i], num));
        result.coefficients[i] = static_cast<BASE>(carry % base);
        carry /= base;
    }

    if (carry > 0) {
        if (carry > TB) {
            throw std::overflow_error("Multiplication overflow");
        }
        result.coefficients[this->coefficients.size()] = static_cast<BASE>(carry);
    } else {
        result.coefficients.pop_back();
    }

    result.deleteLeadZeros();
    return result;
}

BigNumber BigNumber::operator*(const BigNumber& other) {
    BigNumber result;
    result.coefficients.resize(
        this->coefficients.size() + other.coefficients.size(), 0);
    result.sign = this->sign ^ other.sign;  // XOR для знака

    const DBASE base = static_cast<DBASE>(1) << BASE_SIZE;

    for (size_t i = 0; i < this->coefficients.size(); ++i) {
        DBASE carry = 0;
        for (size_t j = 0; j < other.coefficients.size(); ++j) {
            DBASE product = static_cast<DBASE>(this->coefficients[i]) *
                            static_cast<DBASE>(other.coefficients[j]) +
                            result.coefficients[i + j] + carry;

            result.coefficients[i + j] = static_cast<BASE>(product % base);
            carry = product / base;
        }

        // Добавляем перенос в следующий разряд
        if (carry > 0) {
            result.coefficients[i + other.coefficients.size()] +=
                static_cast<BASE>(carry);
        }
    }

    // Удаляем ведущие нули
    while (result.coefficients.size() > 1 && result.coefficients.back() == 0) {
        result.coefficients.pop_back();
    }

    // Если результат 0, знак должен быть положительным
    if (result.coefficients.size() == 1 && result.coefficients[0] == 0) {
        result.sign = 0;
    }

    return result;
}

BigNumber BigNumber::operator*=(const BigNumber& other) {
    *this = *this * other;
    return *this;
}

BigNumber BigNumber::operator/(const BASE& num) {
    if (num == 0) {
        throw std::runtime_error("LLLLO");
    }
    BigNumber result;
    result.coefficients.resize(this->coefficients.size());
    result.sign = this->sign;

    DBASE remainder = 0;
    for (int i = this->coefficients.size() - 1; i >= 0; --i) {
        remainder =
            (remainder << BASE_SIZE) + static_cast<DBASE>(this->coefficients[i]);
        result.coefficients[i] = remainder / static_cast<DBASE>(num);
        remainder %= num;
    }

    result.deleteLeadZeros();

    if (result.coefficients.size() == 1 && result.coefficients[0] == 0) {
        result.sign = 0;
    }

    return result;
}

BigNumber BigNumber::operator/=(const BASE& num) {
    *this = *this / num;
    return *this;
}

BigNumber BigNumber::operator%(const BASE& num) {
    // minus
    if (num == 0) {
        printf("Остаток на ноль не допустим\n");
        return BigNumber();
    }

    int n = getCoefLength();
    BASE r = 0;
    int j = 0;

    while (j < n) {
        DBASE tmp = ((static_cast<DBASE>((r)) << BASE_SIZE) +
                     static_cast<DBASE>(coefficients[n - 1 - j]));
        r = tmp % num;
        r = (BASE)r;
        j++;
    }
    if (this->sign == 1) {
        r = num - r;
    }
    BigNumber result;
    result.sign = 0;
    result.coefficients[0] = r;
    result.deleteLeadZeros();

    return result;
}

void BigNumber::OutputInHex() const {
    bool canWrite = true;
    int k = BASE_SIZE - 4;
    // cout << "k=" << k << endl;
    BASE tmp;
    string s = {};
    while (k >= 0) {
        tmp = coefficients[getCoefLength() - 1] >> k & (0xf);
        if (tmp >= 0 && tmp <= 9) {
            if (tmp != 0 && canWrite == false) {
                canWrite = true;
            }
            if (canWrite) {
                s += (char)tmp + '0';
            }
        } else if (tmp >= 10 && tmp <= 15) {
            if (canWrite == false) {
                canWrite = true;
            }
            s += (char)tmp - 10 + 'a';
        }
        k -= 4;
    }
    k = BASE_SIZE - 4;
    if (getCoefLength() - 2 >= 0) {
        s += '_';
    }
    for (int j = getCoefLength() - 2; j >= 0;) {
        // cout <<"coefficients = " << bitset<BASE_SIZE>(coefficients[j]) << endl;
        // cout << "k = " << k << endl;
        tmp = coefficients[j] >> k & (0xf);
        if (tmp >= 0 && tmp <= 9) {
            s += (char)tmp + '0';
        } else if (tmp >= 10 && tmp <= 15) {
            s += (char)tmp - 10 + 'a';
        }
        k -= 4;
        // cout << "string = " << s << endl;
        if (k < 0) {
            k = BASE_SIZE - 4;
            j--;
            if (j != -1) {
                s += '_';
            }
        }
    }
    if (s.size() == 0) {
        s += '0';
    }
    if (sign) {
        cout << "stringHex = " << '-' << s << endl;
    } else {
        cout << "stringHex = " << s << endl;
    }
}

string BigNumber::DecString() {
    BigNumber newNum = *this;
    bool minus = false;
    BigNumber zero;
    string s;
    if (newNum.sign == 1) {
        newNum.sign = 0;
        minus = true;
    }

    while (newNum != zero) {
        BigNumber t = newNum % 10;
        s.push_back(t.coefficients[0] + '0');
        newNum = newNum / 10;
    }
    if (s.empty()) {
        s = "0";
    }
    reverse(s.begin(), s.end());
    if (minus) {
        s = "-" + s;
    }
    return s;
}

BigNumber BigNumber::OutputInDec(string& str) {
    string h = str;
    // провека на минимальные символы
    BigNumber newNum;
    if (h[0] == '-') {
        newNum.sign = 1;
        h.erase(0, 1);
    } else {
        newNum.sign = 0;
    }

    int k = h.length();

    for (int j = 0; j < k; ++j) {
        if (isalnum(h[j])) {
            BASE t = h[j] - '0';
            newNum = newNum * 10 + t;
        } else {
            cerr << "Ошибка номер 13";
            return BigNumber();
        }
    }
    newNum.deleteLeadZeros();
    return newNum;
}

string BigNumber::HexString() const {
    bool canWrite = false;
    int k = BASE_SIZE - 4;
    // cout << "k=" << k << endl;
    BASE tmp;
    string s = {};
    while (k >= 0) {
        tmp = coefficients[getCoefLength() - 1] >> k & (0xf);
        if (tmp >= 0 && tmp <= 9) {
            if (tmp != 0 && canWrite == false) {
                canWrite = true;
            }
            if (canWrite) {
                s += (char)tmp + '0';
            }
        } else if (tmp >= 10 && tmp <= 15) {
            if (canWrite == false) {
                canWrite = true;
            }
            s += (char)tmp - 10 + 'a';
        }
        k -= 4;
    }
    k = BASE_SIZE - 4;

    if (getCoefLength() - 2 >= 0) {
        s += '_';
    }
    for (int j = getCoefLength() - 2; j >= 0;) {
        // cout <<"coefficients = " << bitset<BASE_SIZE>(coefficients[j]) << endl;
        // cout << "k = " << k << endl;
        tmp = coefficients[j] >> k & (0xf);

        if (tmp >= 0 && tmp <= 9) {
            s += (char)tmp + '0';
        } else if (tmp >= 10 && tmp <= 15) {
            s += (char)tmp - 10 + 'a';
        }
        k -= 4;
        // cout << "string = " << s << endl;
        if (k < 0) {
            k = BASE_SIZE - 4;
            j--;
            if (j != -1) {
                s += '_';
            }
        }
    }
    if (s.size() == 0) {
        s += '0';
    }
    return s;
}

BigNumber BigNumber::operator/(BigNumber& other) {
    // Handle special cases
    if (other == BigNumber()) {
        throw std::runtime_error("Division by zero");
    }
    if (*this < other) {
        return BigNumber();
    }
    if (*this == other) {
        BigNumber res;
        res.coefficients.back() = 1;
        return res;
    }
    if (other.coefficients.size() == 1) {
        return *this / other.coefficients[0];
    }

    const int n = other.coefficients.size();
    const int m = coefficients.size() - n;

    // Нормализация
    BASE d =
        static_cast<BASE>((static_cast<DBASE>(1) << BASE_SIZE) /
                          (static_cast<DBASE>(other.coefficients.back()) + 1));
    // гарнатируем что старшая цифра >= BASE/2
    BigNumber u = *this * d;  // делимое
    BigNumber v = other * d;  // делитель
    BigNumber q;

    q.coefficients.resize(m + 1, 0);
    q.sign = this->sign ^ other.sign;
    if (q.coefficients.size() == 1 && q.coefficients[0] == 0) q.sign = 0;
    if (coefficients.size() == u.coefficients.size()) {
        u.coefficients.push_back(0);
    }
    // cout << "1" << endl;
    for (int j = m; j >= 0; --j) {
        if (j + n >= u.coefficients.size()) {
            // cout << "2" << " j + n = " << j + n << " u = " << u.coefficients.size()
            // << " " << this->coefficients.size() << " j + n - 1 " << j + n - 1 << "u
            // = " << u.coefficients.size() << endl;
            while (j + n >= u.coefficients.size()) {
                // cout << "WAAAAAAA" << endl;
                u.coefficients.push_back(0);
            }
            // cout << "2" << " j + n = " << j + n << " u = " << u.coefficients.size()
            // << " " << this->coefficients.size() << " j + n - 1 " << j + n - 1 << "u
            // = " << u.coefficients.size() << endl;
        }
        // Подсчетт пробного частного
        DBASE qhat = (static_cast<DBASE>(u.coefficients[j + n]) << BASE_SIZE) +
                     u.coefficients[j + n - 1];
        /*cout << "31" << endl;*/
        qhat /= v.coefficients[n - 1];

        DBASE rhat = (static_cast<DBASE>(u.coefficients[j + n]) << BASE_SIZE) +
                     u.coefficients[j + n - 1];
        rhat %= v.coefficients[n - 1];
        // cout << "112" << endl;
        if ((qhat == BASENUM) ||
                (qhat * v.coefficients[n - 2] >
                 ((rhat << BASE_SIZE) + u.coefficients[j + n - 2]))) {
            qhat--;
            rhat += v.coefficients[n - 1];
        }
        if (rhat < BASENUM) {
            if ((qhat == BASENUM) ||
                    (qhat * v.coefficients[n - 2] >
                     ((rhat << BASE_SIZE) + u.coefficients[j + n - 2]))) {
                qhat--;
                rhat += v.coefficients[n - 1];
            }
        }
        // cout << "11233333333" << endl;
        BigNumber temp = v * static_cast<BASE>(qhat);
        temp = temp.shift(j);

        if (u < temp) {
            qhat--;
            temp = v * static_cast<BASE>(qhat);
            // cout << "11233333333555555555555558888888888888" << endl;
            temp = temp.shift(j);
        }
        // cout << "1123333333355555555555555" << endl;
        u = u - temp;
        q.coefficients[j] = static_cast<BASE>(qhat);
        // cout << "-00000000000000000000000" << endl;
    }

    q.deleteLeadZeros();
    return q;
}

BigNumber BigNumber::operator%(BigNumber& other) {
    if (other == BigNumber()) {
        throw std::runtime_error("Modulo by zero");
    }
    if (*this < other) {
        return *this;
    }
    if (*this == other) {
        return BigNumber();
    }
    if (other.coefficients.size() == 1) {
        return *this % other.coefficients[0];
    }

    const int n = other.coefficients.size();
    const int m = coefficients.size() - n;

    BASE d =
        static_cast<BASE>((static_cast<DBASE>(1) << BASE_SIZE) /
                          (static_cast<DBASE>(other.coefficients.back()) + 1));

    BigNumber u = *this * d;
    u.sign = this->sign;
    if (u.coefficients.size() == 1 && u.coefficients[0] == 0) u.sign = 0;

    BigNumber v = other * d;
    if (coefficients.size() == u.coefficients.size()) {
        u.coefficients.push_back(0);
    }

    for (int j = m; j >= 0; --j) {
        if (j + n >= u.coefficients.size()) {
            // cout << "2" << " j + n = " << j + n << " u = " << u.coefficients.size()
            // << " " << this->coefficients.size() << " j + n - 1 " << j + n - 1 << "u
            // = " << u.coefficients.size() << endl;
            while (j + n >= u.coefficients.size()) {
                // cout << "WAAAAAAA" << endl; // Skip if out of bounds (shouldn't
                // happen with proper normalization)
                u.coefficients.push_back(0);
            }
            // cout << "2" << " j + n = " << j + n << " u = " << u.coefficients.size()
            // << " " << this->coefficients.size() << " j + n - 1 " << j + n - 1 << "u
            // = " << u.coefficients.size() << endl;
        }
        DBASE qhat = (static_cast<DBASE>(u.coefficients[j + n]) << BASE_SIZE) +
                     u.coefficients[j + n - 1];
        qhat /= v.coefficients[n - 1];

        DBASE rhat = (static_cast<DBASE>(u.coefficients[j + n]) << BASE_SIZE) +
                     u.coefficients[j + n - 1];
        rhat %= v.coefficients[n - 1];

        if ((qhat == BASENUM) ||
                (qhat * v.coefficients[n - 2] >
                 ((rhat << BASE_SIZE) + u.coefficients[j + n - 2]))) {
            qhat--;
            rhat += v.coefficients[n - 1];
        }
        if (rhat < BASENUM) {
            if ((qhat == BASENUM) ||
                    (qhat * v.coefficients[n - 2] >
                     ((rhat << BASE_SIZE) + u.coefficients[j + n - 2]))) {
                qhat--;
                rhat += v.coefficients[n - 1];
            }
        }

        BigNumber temp = v * static_cast<BASE>(qhat);
        temp = temp.shift(j);

        if (u < temp) {
            qhat--;
            temp = v * static_cast<BASE>(qhat);
            temp = temp.shift(j);
        }

        u = u - temp;
    }

    u = u / d;
    u.deleteLeadZeros();

    return u;
}

void TEST() {
    int max_L = 1000;
    int Nam = 1000;
    BigNumber A, D, Q, R;
    bool f1 = 0;
    bool f2 = 0;
    bool f3 = 0;
    srand(time(NULL));
    do {
        std::cout << "n = " << Nam << endl;

        int len_A = rand() % max_L + 1;
        int len_D = rand() % max_L + 1;
        BigNumber M(len_A);
        BigNumber N(len_D);
        BigNumber B = M / N;
        BigNumber V = M % N;
        A = M;
        D = N;
        Q = B;
        R = V;

        BigNumber U = Q * D + R;
        BigNumber U2 = A - R;
        BigNumber U3 = Q * D;

        f1 = 0;
        f2 = 0;
        f3 = 0;
        if (A == ((Q * D) + R)) {
            f1 = 1;
        }
        if (A - R == (Q * D)) {
            f2 = 1;
        }
        if (R < D) {
            f3 = 1;
        }
        if (f1 != 1 || f2 != 1 || f3 != 1) {
            cout << len_A << " " << len_D << endl;
            cout << "A" << endl;
            A.deleteLeadZeros();
            D.deleteLeadZeros();
            Q.deleteLeadZeros();
            R.deleteLeadZeros();
            U3.deleteLeadZeros();
            U.deleteLeadZeros();
            U2.deleteLeadZeros();
            cout << A.DecString() << endl;
            cout << "D" << endl;
            cout << D.DecString() << endl;
            cout << "Q" << endl;
            cout << Q.DecString() << endl;
            cout << "R" << endl;
            cout << R.DecString() << endl;
            cout << "A" << endl;
            cout << A.DecString() << endl;
            cout << "D" << endl;
            cout << D.DecString() << endl;
            cout << "U3" << endl;
            cout << U3.DecString() << endl;
            cout << "1" << endl;
            cout << A.DecString() << endl << " == " << endl << U.DecString() << endl;
            cout << "2" << endl;
            cout << U2.DecString() << endl
                 << " == " << endl
                 << U3.DecString() << endl;
            cout << R.DecString() << " < " << D.DecString() << endl;
            cout << "Q" << endl;
            cout << Q.DecString() << endl;

            cout << "R" << endl;
            cout << R.DecString() << endl;
        }
    } while (f1 && f2 && f3 && --Nam);
}

bool BigNumber::operator==(const BigNumber& other) const {
    if (coefficients.size() != other.coefficients.size()) {
        return false;
    }
    for (int i = 0; i < coefficients.size(); i++) {
        if (coefficients[i] != other.coefficients[i]) {
            return false;
        }
    }
    return true;
}

ostream& operator<<(ostream& out, const BigNumber& obj) {
    BigNumber temp = obj;

    out << temp.DecString();
    return out;
}

istream& operator>>(istream& in, BigNumber& obj) {
    string tmp;
    in >> tmp;

    bool isNegative = false;
    if (tmp[0] == '-') {
        isNegative = true;
        tmp = tmp.substr(1);
    }

    if (tmp.empty()) {
        cerr << "Input error! Empty string.\n";
        exit(-4);
    }

    for (char c : tmp) {
        if (!isdigit(c)) {
            cerr << "Input error! Only digits allowed.\n";
            exit(-4);
        }
    }

    bool isZero = true;
    for (char c : tmp) {
        if (c != '0') {
            isZero = false;
            break;
        }
    }

    if (isZero) {
        obj = BigNumber();
        return in;
    }

    obj = BigNumber();

    for (char c : tmp) {
        int digit = c - '0';
        obj = obj * 10 + digit;
    }

    if (isNegative &&
        !(obj.coefficients.size() == 1 && obj.coefficients[0] == 0)) {
        obj.sign = 1;
    }

    obj.deleteLeadZeros();
    return in;
}