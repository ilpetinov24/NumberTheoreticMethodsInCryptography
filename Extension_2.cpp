#include <boost/multiprecision/cpp_bin_float.hpp>
#include <boost/multiprecision/cpp_int.hpp>
#include <boost/multiprecision/fwd.hpp>
#include <boost/multiprecision/number.hpp>
#include <boost/random.hpp>
#include <boost/random/uniform_int_distribution.hpp>
#include <cryptopp/integer.h>
#include <cryptopp/osrng.h>
#include <cryptopp/nbtheory.h>
#include <chrono>
#include <cmath>
#include <cstdlib>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <set>


typedef long long int i64;

using namespace boost::multiprecision;
using namespace boost::random;

mt19937 gen(static_cast<unsigned int>(std::chrono::steady_clock::now().time_since_epoch().count()));


struct NumberPower {
    cpp_int primeNumber;
    i64 power;
};


// phi(n) = n * (1 - 1/p_1) * (1 - 1/p_2) * ... * (1 - 1/p_n)
cpp_int phi(const cpp_int &number) {
    if (number < 1) return 0;
    if (number == 1) return 1;

    cpp_int result = number;
    cpp_int temp = number;

    // Обрабатываем делитель 2
    if (temp % 2 == 0) {
        while (temp % 2 == 0) temp /= 2;

        result -= result / 2;
    }

    // Обрабатываем нечетные делители
    for (cpp_int i = 3; i * i <= temp; i += 2) {
        if (temp % i == 0) {
            while (temp % i == 0) temp /= i;

            result -= result / i;
        }
    }

    // Если остался множитель
    if (temp > 1) result -= result / temp;

    return result;
}

double fermatTestError(const cpp_int &number, i64 t) {
    cpp_int p = phi(number);

    double probability = static_cast<double>(static_cast<cpp_bin_float_100>(p) /
                         static_cast<cpp_bin_float_100>((number - 3)));
  
    // Если число простое или вычисленная вероятность больше 1.0
    // То ошибки нету
    if (probability > 1.0 || p == number - 1) return 0.0;

    return std::pow(probability, t);
}

bool FermatTest(const cpp_int &number, i64 t) {
    if (number < 3) {
        std::cout << "Error!: FermatTest()\n";
        std::cout << "   n < 3\n";
        exit(1);
    }

    uniform_int_distribution<cpp_int> interval(2, number - 2);

    // Выполнить t раз
    for (i64 i = t; i > 0; i--) {
        // Выбрать случайное a, 2 <= a <= n - 2
        cpp_int a = interval(gen);
    
        // Вычислить r = a^(n-1) mod n
        // Если r != 1, то составное
        if (powm(a, number - 1, number) != 1) return false;
    }

    // Простое
    return true;
}


// Тест Миллера-Рабина
bool MillerRabinTest(const cpp_int &number, i64 t) {
    if (number % 2 == 0 || number <= 3) {
        std::cout << "Error!: MillerRabinTest()\n";
        std::cout << "n <= 3 or number is even\n";
        exit(-1);
    }

    // Представляем число n в виде n = (2^s)*r + 1. (r - нечетное)
    cpp_int s = 0;
    cpp_int r = number - 1;
    
    while (r % 2 == 0) {
        r /= 2;
        s++;
    }

    // std::cout << r << std::endl;
    // std::cout << s << std::endl;

    uniform_int_distribution<cpp_int> interval(2, number - 2);

    // Выполнить t раз
    for (i64 i = 0; i < t; i++) {
        // Выбрать случайное b, 2 <= b <= n-2
        cpp_int b = interval(gen);

        // Вычисляем y = b^r mod n
        cpp_int y = powm(b, r, number);

        // Если y != +-1
        if (y != number - 1 && y != 1) {
            // Положить j = 1
            cpp_int j = 1;

            // Пока j < s и y != -1 (mod n)
            while (j < s && (y % number) != number - 1) {
                // Положить y = y^2 mod n
                y = powm(y, 2, number);

                // Если y == 1, то ответ: составное
                if (y == 1) return false;
                
                // Увеличить j на 1
                j++;
            }

            // Если y != -1 (mod n), то ответ составное
            if ((y % number) != number - 1) return false;
        }
    }

    // Ответ: простое
    return true;
}

// Нахождение ошибки для маленьких чисел
void MillerRabinTestError(const cpp_int &number, i64 t) {
    cpp_int p = phi(number);

    // Вероятность ошибки на одной итерации e <= phi(n) / (4n) < 1/4
    cpp_bin_float_100 probability = static_cast<cpp_bin_float_100>(p) /
                                    static_cast<cpp_bin_float_100>(4 * (number - 3));
  
    // Если число простое или вычисленная вероятность больше 1.0
    // То ошибки нету
    if (probability > 1.0 || p == number - 1) {
        std::cout << "0.0" << std::endl;
        return;
    }   

    std::cout << pow(probability, t) << std::endl;
}


void MillerRabinTestErrorBigN(const cpp_int &number, i64 t) {
    // Вероятность ошибки на одной итерации e <= phi(n) / (4n) < 1/4
    cpp_bin_float_100 p = 0.25;

    std::cout << pow(p, t) << std::endl;
}


// Якоби (рекурсивный)
i64 Jacobi(cpp_int a, cpp_int n) {
    // (0/n) = 0, (1/n) = 1
    if (a == 0 || a == 1) return static_cast<i64>(a);

    // Представить a = 2^k * a_1, где a_1 -- нечетное
    cpp_int k = 0;
    i64 s = 1;

    while (a % 2 == 0) {
        a /= 2;
        k++;
    }

    // (2/n) = 1, если n = 1 (mod 8) или n = 7 (mod 8)
    // (2/n) = -1, иначе
    if (k % 2 == 0) s = 1;
    else {
        if (n % 8 == 1 || n % 8 == 7) s = 1;
        else s = -1;
    }

    // Закон взаимности
    // Если n = 3 (mod 4) и a_1 = 3 (mod 4), положить s = -s
    if (n % 4 == 3 && a % 4 == 3) s = -s;
    
    // (ab/n) = (a/n) * (b/n)
    // (a/n) = ( (a mod n) / n )
    // Если a_1 = 1, то ответ: s. Иначе ответ: s * Jacobi(n mod a_1, a_1)
    if (a == 1) return s;
    else return s * Jacobi(n % a, a);
}


// Тест Соловея-Штрассена
bool SolovayStrassenTest(const cpp_int &number, i64 t) {
    if (number % 2 == 0 || number <= 3) {
        std::cout << "Error!: SolovayStrassenTest()\n";
        std::cout << "n <= 3 or number is even\n";
        exit(-1);
    }
    
    uniform_int_distribution<cpp_int> interval(2, number - 2);
    
    // Выполнить t раз
    for (i64 i = 0; i < t; i++) {
        // Выбрать случайное a, 2 <= a <= n-2
        cpp_int a = interval(gen);

        // Вычислить r = a^(n-1) / 2 mod n
        cpp_int r = powm(a, (number - 1) / 2, number);
        
        // Если r != +-1, то ответ: составное
        if (r != 1 && r != number - 1) return false;

        // Вычислить якоби s = (a/n)
        cpp_int s = Jacobi(a, number);

        // Если r != s (mod n), то ответ: составное
        if (r % number != s) return false;
    }

    // Ответ: простое
    return true;
}

// Нахождение ошибки для маленьких чисел
void SolovayStrassenTestError(const cpp_int &number, i64 t) {
    cpp_int p = phi(number);
    
    // Вероятность ошибки на одной итерации e <= phi(n) / (2n) < 1/2
    cpp_bin_float_100 probability = static_cast<double>(static_cast<cpp_bin_float_100>(p) /
                                    static_cast<cpp_bin_float_100>(2 * (number - 3)));
  
    // Если число простое или вычисленная вероятность больше 1.0
    // То ошибки нету
    if (probability > 1.0 || p == number - 1) {
        std::cout << "0.0" << std::endl;
        return;
    }   

    std::cout << pow(probability, t) << std::endl;
}

// Для больших чисел
void SolovayStrassenTestErrorBigN(const cpp_int &number, i64 t) {
    // Вероятность ошибки на одной итерации e <= phi(n) / (2n) < 1/2
    cpp_bin_float_100 p = 0.5;

    std::cout << pow(p, t) << std::endl;
}


std::vector<NumberPower> FactorizeNumber(cpp_int number) {
    std::vector<NumberPower> result;

    // Степень 2
    if (number % 2 == 0) {
        i64 power = 0;
        
        while (number % 2 == 0) {
            number /= 2;
            power++;
        }

        result.push_back({2, power});
    }


    // Нечетные делители
    for (cpp_int i = 3; i <= sqrt(number); i += 2) {
        if (number % i == 0) {
            i64 power = 0;

            while (number % i == 0) {
                number /= i;
                power++;
            }

            result.push_back({i, power});
        }
    }

    // Если число простое
    if (number > 1) result.push_back({number, 1});

    return result;
}


void FactorizationPrint(const std::vector<NumberPower>& factor) {
    if (factor.size() == 0) {
        std::cout << "Null\n";
        return;
    }


    for (int i = 0; i < factor.size() - 1; i++) {
        std::cout << factor[i].primeNumber << "^" << factor[i].power << " * ";
    }

    std::cout << factor[factor.size() - 1].primeNumber << "^" << factor[factor.size() - 1].power;
} 


bool LukeTest(const cpp_int& number, std::vector<NumberPower> factor, i64 t) {
    if (number <= 2) {
        std::cout << "Err!: LukeTest()\n";
        std::cout << "  number <= 2\n";
        exit(1);
    }

    if (number % 2 == 0) {
        std::cout << "Number is even!\n";
        return false;
    }

    uniform_int_distribution<cpp_int> interval(2, number - 2);

    // Выполнить t раз
    for (i64 i = 0; i < t; i++) {
        // Выбрать случайное a, 2 <= a <= n - 2
        cpp_int a = interval(gen);

        // Если a^(n - 1) != 1 (mod n), то ответ: составное
        if (powm(a, number - 1, number) != 1) continue;
        
        bool flag = true;
        // Если a^( (n - 1)/p_i ) != 1 (mod n) для всех i = 1..k, то ответ: простое
        for (const auto& p : factor) {
            if (powm(a, (number - 1) / p.primeNumber, number) != 1) continue;
            else {
                flag = false;
                break;
            }
        }
        
        if (flag) return true;
    }

    // Ответ: составное
    return false;
}


void LukeTestError(const std::vector<NumberPower>& factor, i64 t) {
    cpp_bin_float_100 p = 1;

    for (const auto& it : factor) {
        p *= static_cast<cpp_bin_float_100>((cpp_bin_float_100(1.0) - cpp_bin_float_100(1.0) 
            / static_cast<cpp_bin_float_100>(it.primeNumber)));
    }

    std::cout << "Вероятность ошибки: " << pow((1 - p), t) << std::endl; 
}


void LukeTestErrorBigN(i64 t) {
    cpp_bin_float_100 p = pow(2, t);

    std::cout << "Нижняя граница ошибки: " << cpp_bin_float_100(1.0) / p << std::endl;
}


CryptoPP::Integer GordonFreemanMethod(i64 numberOfBits) {
    if (numberOfBits <= 8) {
        std::cout << "Err!: GordonFreemanMethod()\n";
        std::cout << "  numberOfBits <= 8\n";
        exit(1);
    }
    
    // 1. Генерируем s и t - большие простые числа примерно одинакого размера

    CryptoPP::AutoSeededRandomPool genRnd;

    CryptoPP::PrimeAndGenerator prime1(1, genRnd, numberOfBits);
    CryptoPP::Integer s = prime1.Prime();

    CryptoPP::PrimeAndGenerator prime2(1, genRnd, numberOfBits);
    CryptoPP::Integer t = prime2.Prime();

    // 2. Выбираем случайное i_0 и находим простое число в прогрессии r = 2 * i * t + 1
    CryptoPP::Integer i(genRnd, 1, 2 * t * s);
    
    CryptoPP::Integer r = 2 * i * t + 1;

    while (!CryptoPP::IsPrime(r)) {
        i++;
        r = 2 * i * t + 1;
    }

    // 3. Вычисляем p_0 = 2 * (s^(r-2) mod r) * s - 1
    CryptoPP::Integer p_0 = 2 * ((s ^ (r - 2)) % r) * s - 1;
    
    // 4. Выбираем целое случайное j_0 и находим первое простое числов в прогрессии p = 2*j*r*s + p_0 
    CryptoPP::Integer j(genRnd, 1, 2 * s * t);

    CryptoPP::Integer p = 2 * j * r * s + p_0;

    while(!CryptoPP::IsPrime(p)) {
        j++;
        p = 2 * j * r * s + p_0;
    }

    // 5. Ответ: p
    return p;
}


std::vector<CryptoPP::Integer> GenerateStrongPrimeNumbers() {
    std::cout << "Генерации сильных простых чисел методом Гордона:\n\n";
    std::cout << "Введите кол-во чисел:\n";

    i64 j;
    std::cin >> j;

    std::cout << "Введите кол-во бит для генерации простых чисел:\n";
    i64 bits;
    std::cin >> bits;

    std::vector<CryptoPP::Integer> numbers = {};

    for (int i = 0; i < j; i++) {
        CryptoPP::Integer number = GordonFreemanMethod(bits);
        std::cout << "Число: " << number << std::endl;
        numbers.push_back(number);
    }

    return numbers;
}


void TestForLuke() {
    // Параметр надежности
    i64 t = 8;
    
    std::vector<cpp_int> primeNumbers = {
        620417012779, 540851744761,
        881500114217, 456342626141,
        640851954947, 970868657741,
        556156515293, 106104805691,
        467760593567, 509059699321
    };

    std::vector<cpp_int> numbers = {
        222222222,  333333333,
        444444444,  123456789,
        999999999, 1111111111 
    };

    std::vector<cpp_int> falseNumbers = {
        24569, 402509, 418079,
        402509, 201601, 194041
    };

    std::cout << "Проверка простых чисел:\n";
    
    for (const auto& it : primeNumbers) {
        std::cout << "Число: " << it << std::endl;
        std::vector<NumberPower> factor = FactorizeNumber(it - 1);
        std::cout << "Разложение числа " << it - 1 << ": ";
        FactorizationPrint(factor);
        
        if (LukeTest(it, factor, t)) {
            std::cout << "\nПростое!\n";
        } else {
            std::cout << "\nСоставное!\n";
            LukeTestError(factor, t);
            LukeTestErrorBigN(t);
        }

        std::cout << std::endl;
    }

    std::cout << "\nПроверка составных чисел:\n";

    for (const auto& it : numbers) {
        std::cout << "Число: " << it << std::endl;
        std::vector<NumberPower> factor = FactorizeNumber(it - 1);
        std::cout << "Разложение числа " << it - 1 << ": ";
        FactorizationPrint(factor);
        
        if (LukeTest(it, factor, t)) {
            std::cout << "\nПростое!\n";
        } else {
            std::cout << "\nСоставное!\n";
            LukeTestError(factor, t);
            LukeTestErrorBigN(t);
        }

        std::cout << std::endl;
    }


    std::cout << "\nПроверка спец. чисел:\n";
    
    for (const auto& it : falseNumbers) {
        std::cout << "Число: " << it << std::endl;
        std::vector<NumberPower> factor = FactorizeNumber(it - 1);
        std::cout << "Разложение числа " << it - 1 << ": ";
        FactorizationPrint(factor);
        
        if (LukeTest(it, factor, t)) {
            std::cout << "\nПростое!\n";
        } else {
            std::cout << "\nСоставное!\n";
            LukeTestError(factor, t);
            LukeTestErrorBigN(t);
        }

        std::cout << std::endl;
    }
}


int main() {
    // cpp_int num;

    // std::cout << "Input number: " << std::endl;
    // std::cin >> num;
    
    // std::vector<NumberPower> factor = FactorizeNumber(num);

    // for (const auto& it : factor)
    //     std::cout << it.primeNumber << " to the power " << it.power << std::endl;

    // TestForLuke();
    
    GenerateStrongPrimeNumbers();

    return 0;
}