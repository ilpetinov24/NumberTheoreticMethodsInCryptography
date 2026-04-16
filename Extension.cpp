#include <iostream>
#include <chrono>

#include "BigNumbers.hpp"

typedef unsigned long long int u64;

BigNumber BigNumber::fastSquare() {
    u64 numSize = this->getCoefLength();
    u64 resultSize = 2 * numSize + 1;
    BigNumber result;

    if (this->getCoefLength() == 0) {
        cout << "Error!: fastSquare()" << endl;
        exit(1);
    }

    if ((*this) == 0 || (*this) == 1) return (*this); 

    // Шаг 1
    result.coefficients.resize(resultSize, 0);

    result.sign = false;

    // Шаг 2
    for (int i = 0; i < numSize; i++) {
        // Шаг 2.1.
        DBASE uv = static_cast<DBASE>(result.coefficients[2 * i]) +
                   static_cast<DBASE>(this->coefficients[i]) *
                   static_cast<DBASE>(this->coefficients[i]);

        // Сохраняем только v
        result.coefficients[2 * i] = (BASE)(uv & (BASENUM - 1));

        // c = 0
        DBASE cu = uv >> BASE_SIZE;

        // Шаг 2.2
        for (int j = i + 1; j < numSize; j++) {
            DBASE xi_xj = static_cast<DBASE>(this->coefficients[i]) *
                          static_cast<DBASE>(this->coefficients[j]);

            uv = static_cast<DBASE>(result.coefficients[i + j]) +
                 static_cast<DBASE>(static_cast<BASE>(xi_xj) * 2) +
                 static_cast<DBASE>(static_cast<BASE>(cu));

            result.coefficients[i + j] = (BASE)(uv & (BASENUM - 1));

            cu = static_cast<DBASE>((static_cast<DBASE>(xi_xj) >> BASE_SIZE) *
                                    static_cast<DBASE>(2)) +
                 static_cast<DBASE>(static_cast<DBASE>(cu) >> BASE_SIZE) +
                 static_cast<DBASE>(static_cast<DBASE>(uv) >> BASE_SIZE);
        }

        // Шаг 2.3
        result.coefficients[i + numSize] += static_cast<BASE>(cu);
        result.coefficients[i + numSize + 1] += static_cast<BASE>(cu >> BASE_SIZE);
    }

    // Удаляю ведущие нули
    result.deleteLeadZeros();

    // Шаг 3
    return result;
}


vector<BASE> getReverseBinary(DBASE num) {
    vector<BASE> bits;

    while (num != 0) {
        bits.push_back(num % 2);
        num /= 2;
    }

    return bits;
}


BigNumber BigNumber::fastPow(DBASE power) {
    string hex = "1";
    BigNumber one(hex);
    BigNumber result = one;

    vector<BASE> binaryPower = getReverseBinary(power);

    if (power < 0 || this->getCoefLength() == 0) {
        cout << "Error!: fastPow()" << endl;
        exit(1);
    }

    
    if (power == 0) return one;

    if ((*this) == 0 || (*this) == 1) {
        result = (*this);
        result.sign = false;
        return result;
    }

    if (this->sign && power % 2 == 0) this->sign = false;

    BigNumber q = *this;

    if (binaryPower[0]) result = q;

    // Справа-налево
    for (int i = 1; i < binaryPower.size(); i++) {
        q = q.fastSquare();

        if (binaryPower[i]) result = result * q;
    }

    return result;
}


BigNumber computeBarrettConstZ(BigNumber mod) {
    if (mod.getCoefLength() == 0) {
        cout << "Error!: in computeBarrettConstZ()\n";
        cout << "m is empty!\n";
        exit(1);
    }

    if (mod == BigNumber()) {
        cout << "Error!: in computeBarrettConstZ()\n";
        cout << "m == 0\n";
        exit(1);
    }

    if (mod.getSign()) mod.reverseSign();

    BigNumber base;
    base = base.getBase();
    u64 k = mod.getCoefLength();

    return base.fastPow(2 * k) / mod;
}


BigNumber BigNumber::BarrettReduction(BigNumber mod, BigNumber constZ) {
    u64 k = mod.getCoefLength();    // к-во цифр в модуле
    u64 n = this->getCoefLength();  // к-во цифр в самом числе

    // Условие для алгоритма
    if (n > 2 * k) {
        cout << "Error!: BarrettReduction()\n";
        cout << "Necessary condition: n <= 2k\n";
        exit(1);
    }

    if (mod.getSign() || this->getSign()) {
        cout << "Error!: BarretReduction()\n";
        cout << "Necessary condition: numbers must be positive\n";
        exit(1);
    }

    // Модуль равен 0
    if (mod == BigNumber()) {
        cout << "Error!: BarrettReduction()\n";
        cout << "m == 0\n";
        exit(1);
    }

    if ((*this) == BigNumber()) {
        return BigNumber();
    }

    // Если модуль больше самого числа 
    if (mod > (*this)) return (*this);

    // Если число и модуль равны
    if (mod == (*this)) return BigNumber();
    
    
    BigNumber base = getBase();
    BigNumber baseInKplus1 = base.fastPow(k + 1);
    BigNumber baseInKminus1 = base.fastPow(k - 1);

    BigNumber tmp1 = (*this) / baseInKminus1;
    BigNumber qhat = (tmp1 * constZ) / baseInKplus1;

    // cout << "qhat " << qhat.DecString() << endl;

    BigNumber r1 = *this % baseInKplus1;
    BigNumber r2 = (qhat * mod) % baseInKplus1;

    BigNumber r = r1 - r2;

    if (r1 < r2) r += baseInKplus1;

    while (r >= mod) r -= mod;

    return r;
}


void TestBarrettReduction() {
    u64 n = 1000;
    u64 m = 750;

    BigNumber num(n, 2);
    BigNumber mod(m, 2);

    BigNumber constZ = BigNumber();

    constZ = computeBarrettConstZ(mod);

    auto start = chrono::high_resolution_clock::now();

    BigNumber result = num.BarrettReduction(mod, constZ);

    cout << result << endl;

    auto end = chrono::high_resolution_clock::now();

    auto duration = chrono::duration_cast<chrono::milliseconds>(end - start);

    cout << "Time: " << duration.count() << "ms" << endl;

    if (result == num % mod) {
        cout << "\n\nOK!\n";
    } else { cout << "\n\nNOT OK!\n"; }

}


int main() {
    BigNumber num;
    BigNumber mod;
    BigNumber constZ;

    cout << "Input number (Positive): ";
    cin >> num;

    cout << "Input mod: ";
    cin >> mod;

    constZ = computeBarrettConstZ(mod);

    cout << num.BarrettReduction(mod, constZ) << endl;


    TestBarrettReduction();

    return 0;
}