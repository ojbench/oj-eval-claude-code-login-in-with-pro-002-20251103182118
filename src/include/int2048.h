#pragma once
#ifndef SJTU_BIGINTEGER
#define SJTU_BIGINTEGER

// Do not use any header files other than the following
#include <complex>
#include <cstdio>
#include <cstring>
#include <iostream>
#include <vector>
#include <algorithm>

// Do not use "using namespace std;"

namespace sjtu {

// Forward declaration
class int2048;

// Forward declare friend functions
int2048 add(int2048 a, const int2048 &b);
int2048 minus(int2048 a, const int2048 &b);
int2048 karatsuba(const int2048 &a, const int2048 &b);

// Use base 10^9 for efficient storage and operations
const int BASE = 1000000000;
const int BASE_DIGITS = 9;

class int2048 {
private:
    std::vector<int> digits; // Store in base 10^9, least significant digit first
    bool negative; // Sign flag

    // Remove leading zeros
    void normalize() {
        while (digits.size() > 1 && digits.back() == 0) {
            digits.pop_back();
        }
        if (digits.size() == 1 && digits[0] == 0) {
            negative = false;
        }
    }

    // Compare absolute values: return -1 if |a| < |b|, 0 if equal, 1 if |a| > |b|
    static int compareAbs(const int2048 &a, const int2048 &b) {
        if (a.digits.size() != b.digits.size()) {
            return a.digits.size() < b.digits.size() ? -1 : 1;
        }
        for (int i = (int)a.digits.size() - 1; i >= 0; --i) {
            if (a.digits[i] != b.digits[i]) {
                return a.digits[i] < b.digits[i] ? -1 : 1;
            }
        }
        return 0;
    }

    // Add absolute values
    static int2048 addAbs(const int2048 &a, const int2048 &b) {
        int2048 result;
        result.negative = false;
        result.digits.clear();

        int carry = 0;
        size_t maxLen = std::max(a.digits.size(), b.digits.size());

        for (size_t i = 0; i < maxLen || carry; ++i) {
            int sum = carry;
            if (i < a.digits.size()) sum += a.digits[i];
            if (i < b.digits.size()) sum += b.digits[i];

            result.digits.push_back(sum % BASE);
            carry = sum / BASE;
        }

        result.normalize();
        return result;
    }

    // Subtract absolute values (assuming |a| >= |b|)
    static int2048 subAbs(const int2048 &a, const int2048 &b) {
        int2048 result;
        result.negative = false;
        result.digits.clear();

        int borrow = 0;
        for (size_t i = 0; i < a.digits.size(); ++i) {
            int diff = a.digits[i] - borrow;
            if (i < b.digits.size()) diff -= b.digits[i];

            if (diff < 0) {
                diff += BASE;
                borrow = 1;
            } else {
                borrow = 0;
            }

            result.digits.push_back(diff);
        }

        result.normalize();
        return result;
    }

public:
    // Constructors
    int2048() : negative(false) {
        digits.push_back(0);
    }

    int2048(long long val) {
        negative = val < 0;
        if (val == 0) {
            digits.push_back(0);
        } else {
            if (val < 0) val = -val;
            while (val > 0) {
                digits.push_back(val % BASE);
                val /= BASE;
            }
        }
    }

    int2048(const std::string &s) {
        read(s);
    }

    int2048(const int2048 &other) : digits(other.digits), negative(other.negative) {}

    // Read a big integer
    void read(const std::string &s) {
        digits.clear();
        negative = false;

        size_t start = 0;
        if (s[0] == '-') {
            negative = true;
            start = 1;
        } else if (s[0] == '+') {
            start = 1;
        }

        // Parse from right to left in chunks of BASE_DIGITS
        for (int i = (int)s.length(); i > (int)start; i -= BASE_DIGITS) {
            int left = std::max((int)start, i - BASE_DIGITS);
            int num = 0;
            for (int j = left; j < i; ++j) {
                num = num * 10 + (s[j] - '0');
            }
            digits.push_back(num);
        }

        normalize();
    }

    // Output the stored big integer
    void print() {
        if (negative) std::cout << '-';
        std::cout << digits.back();
        for (int i = (int)digits.size() - 2; i >= 0; --i) {
            std::cout.width(BASE_DIGITS);
            std::cout.fill('0');
            std::cout << digits[i];
        }
    }

    // Add a big integer (in-place)
    int2048 &add(const int2048 &other) {
        *this = sjtu::add(*this, other);
        return *this;
    }

    // Return the sum of two big integers
    friend int2048 add(int2048 a, const int2048 &b);

    // Subtract a big integer (in-place)
    int2048 &minus(const int2048 &other) {
        *this = sjtu::minus(*this, other);
        return *this;
    }

    // Return the difference of two big integers
    friend int2048 minus(int2048 a, const int2048 &b);

    // Unary operators
    int2048 operator+() const {
        return *this;
    }

    int2048 operator-() const {
        int2048 result = *this;
        if (!(result.digits.size() == 1 && result.digits[0] == 0)) {
            result.negative = !result.negative;
        }
        return result;
    }

    // Assignment operator
    int2048 &operator=(const int2048 &other) {
        if (this != &other) {
            digits = other.digits;
            negative = other.negative;
        }
        return *this;
    }

    // Arithmetic compound assignment operators
    int2048 &operator+=(const int2048 &other) {
        return add(other);
    }

    int2048 &operator-=(const int2048 &other) {
        return minus(other);
    }

    int2048 &operator*=(const int2048 &other) {
        *this = *this * other;
        return *this;
    }

    int2048 &operator/=(const int2048 &other) {
        *this = *this / other;
        return *this;
    }

    int2048 &operator%=(const int2048 &other) {
        *this = *this % other;
        return *this;
    }

    // Arithmetic binary operators
    friend int2048 operator+(int2048 a, const int2048 &b) {
        return sjtu::add(a, b);
    }

    friend int2048 operator-(int2048 a, const int2048 &b) {
        return sjtu::minus(a, b);
    }

    friend int2048 karatsuba(const int2048 &a, const int2048 &b);
    friend int2048 operator*(int2048 a, const int2048 &b);
    friend int2048 operator/(int2048 a, const int2048 &b);
    friend int2048 operator%(int2048 a, const int2048 &b);

    // Stream operators
    friend std::istream &operator>>(std::istream &is, int2048 &num) {
        std::string s;
        is >> s;
        num.read(s);
        return is;
    }

    friend std::ostream &operator<<(std::ostream &os, const int2048 &num) {
        if (num.negative) os << '-';
        os << num.digits.back();
        for (int i = (int)num.digits.size() - 2; i >= 0; --i) {
            os.width(BASE_DIGITS);
            os.fill('0');
            os << num.digits[i];
        }
        return os;
    }

    // Comparison operators
    friend bool operator==(const int2048 &a, const int2048 &b) {
        return a.negative == b.negative && a.digits == b.digits;
    }

    friend bool operator!=(const int2048 &a, const int2048 &b) {
        return !(a == b);
    }

    friend bool operator<(const int2048 &a, const int2048 &b) {
        if (a.negative != b.negative) return a.negative;
        if (a.digits.size() != b.digits.size()) {
            return a.negative ? (a.digits.size() > b.digits.size()) : (a.digits.size() < b.digits.size());
        }
        for (int i = (int)a.digits.size() - 1; i >= 0; --i) {
            if (a.digits[i] != b.digits[i]) {
                return a.negative ? (a.digits[i] > b.digits[i]) : (a.digits[i] < b.digits[i]);
            }
        }
        return false;
    }

    friend bool operator>(const int2048 &a, const int2048 &b) {
        return b < a;
    }

    friend bool operator<=(const int2048 &a, const int2048 &b) {
        return !(a > b);
    }

    friend bool operator>=(const int2048 &a, const int2048 &b) {
        return !(a < b);
    }
};

// Implement friend functions
inline int2048 add(int2048 a, const int2048 &b) {
    if (a.negative == b.negative) {
        int2048 result = int2048::addAbs(a, b);
        result.negative = a.negative;
        return result;
    } else {
        int cmp = int2048::compareAbs(a, b);
        if (cmp == 0) {
            return int2048(0);
        } else if (cmp > 0) {
            int2048 result = int2048::subAbs(a, b);
            result.negative = a.negative;
            return result;
        } else {
            int2048 result = int2048::subAbs(b, a);
            result.negative = b.negative;
            return result;
        }
    }
}

inline int2048 minus(int2048 a, const int2048 &b) {
    int2048 negB = b;
    negB.negative = !negB.negative;
    if (negB.digits.size() == 1 && negB.digits[0] == 0) negB.negative = false;
    return add(a, negB);
}

// Helper for Karatsuba multiplication (assumes both inputs are positive)
inline int2048 karatsuba(const int2048 &a, const int2048 &b) {
    // Use standard multiplication for small numbers
    const size_t KARATSUBA_THRESHOLD = 64;

    if (a.digits.size() <= KARATSUBA_THRESHOLD || b.digits.size() <= KARATSUBA_THRESHOLD) {
        int2048 result;
        result.negative = false;
        result.digits.resize(a.digits.size() + b.digits.size(), 0);

        for (size_t i = 0; i < a.digits.size(); ++i) {
            long long carry = 0;
            for (size_t j = 0; j < b.digits.size() || carry; ++j) {
                long long cur = result.digits[i + j] +
                               (long long)a.digits[i] * (j < b.digits.size() ? b.digits[j] : 0) + carry;
                result.digits[i + j] = cur % BASE;
                carry = cur / BASE;
            }
        }

        result.normalize();
        return result;
    }

    // Karatsuba algorithm
    size_t n = std::max(a.digits.size(), b.digits.size());
    size_t half = (n + 1) / 2;

    // Split a and b
    int2048 a_low, a_high, b_low, b_high;
    a_low.negative = false;
    a_high.negative = false;
    b_low.negative = false;
    b_high.negative = false;

    a_low.digits = std::vector<int>(a.digits.begin(), a.digits.begin() + std::min(half, a.digits.size()));
    if (a.digits.size() > half) {
        a_high.digits = std::vector<int>(a.digits.begin() + half, a.digits.end());
    } else {
        a_high.digits.push_back(0);
    }

    b_low.digits = std::vector<int>(b.digits.begin(), b.digits.begin() + std::min(half, b.digits.size()));
    if (b.digits.size() > half) {
        b_high.digits = std::vector<int>(b.digits.begin() + half, b.digits.end());
    } else {
        b_high.digits.push_back(0);
    }

    // Three recursive multiplications
    int2048 z0 = karatsuba(a_low, b_low);
    int2048 z2 = karatsuba(a_high, b_high);
    int2048 z1 = karatsuba(a_low + a_high, b_low + b_high) - z2 - z0;

    // Combine results: z2 * BASE^(2*half) + z1 * BASE^half + z0
    int2048 result;
    result.negative = false;
    result.digits.resize(a.digits.size() + b.digits.size(), 0);

    // Add z0
    for (size_t i = 0; i < z0.digits.size(); ++i) {
        result.digits[i] += z0.digits[i];
    }

    // Add z1 * BASE^half
    for (size_t i = 0; i < z1.digits.size(); ++i) {
        size_t pos = i + half;
        if (pos < result.digits.size()) {
            result.digits[pos] += z1.digits[i];
        }
    }

    // Add z2 * BASE^(2*half)
    for (size_t i = 0; i < z2.digits.size(); ++i) {
        size_t pos = i + 2 * half;
        if (pos < result.digits.size()) {
            result.digits[pos] += z2.digits[i];
        }
    }

    // Normalize carries
    for (size_t i = 0; i < result.digits.size(); ++i) {
        if (result.digits[i] >= BASE || result.digits[i] < 0) {
            long long val = result.digits[i];
            result.digits[i] = ((val % BASE) + BASE) % BASE;
            long long carry = (val - result.digits[i]) / BASE;
            if (i + 1 < result.digits.size()) {
                result.digits[i + 1] += carry;
            } else if (carry > 0) {
                result.digits.push_back(carry);
            }
        }
    }

    result.normalize();
    return result;
}

inline int2048 operator*(int2048 a, const int2048 &b) {
    int2048 result = karatsuba(a, b);
    result.negative = (a.negative != b.negative);
    result.normalize();
    return result;
}

inline int2048 operator/(int2048 a, const int2048 &b) {
    // Handle zero dividend
    if (a.digits.size() == 1 && a.digits[0] == 0) {
        return int2048(0);
    }

    // For floor division: if signs differ and there's a remainder, subtract 1 from quotient
    bool resultNegative = (a.negative != b.negative);

    // Work with absolute values
    a.negative = false;
    int2048 absB = b;
    absB.negative = false;

    // If |a| < |b|, result is 0 or -1 depending on floor division
    if (a < absB) {
        return resultNegative ? int2048(-1) : int2048(0);
    }

    int2048 result;
    result.digits.clear();
    result.negative = false;

    int2048 current;
    current.digits.clear();
    current.negative = false;

    // Long division
    for (int i = (int)a.digits.size() - 1; i >= 0; --i) {
        current.digits.insert(current.digits.begin(), a.digits[i]);
        current.normalize();

        // Binary search for quotient digit
        int left = 0, right = BASE - 1;
        while (left < right) {
            int mid = (left + right + 1) / 2;
            int2048 temp = absB;
            temp.negative = false;

            // Multiply temp by mid
            long long carry = 0;
            for (size_t j = 0; j < temp.digits.size() || carry; ++j) {
                if (j >= temp.digits.size()) temp.digits.push_back(0);
                long long val = (long long)temp.digits[j] * mid + carry;
                temp.digits[j] = val % BASE;
                carry = val / BASE;
            }
            temp.normalize();

            if (temp <= current) {
                left = mid;
            } else {
                right = mid - 1;
            }
        }

        result.digits.insert(result.digits.begin(), left);

        // Subtract left * absB from current
        int2048 temp = absB;
        long long carry = 0;
        for (size_t j = 0; j < temp.digits.size() || carry; ++j) {
            if (j >= temp.digits.size()) temp.digits.push_back(0);
            long long val = (long long)temp.digits[j] * left + carry;
            temp.digits[j] = val % BASE;
            carry = val / BASE;
        }
        temp.normalize();

        current = current - temp;
    }

    result.normalize();

    // Check if there's a remainder
    bool hasRemainder = !(current.digits.size() == 1 && current.digits[0] == 0);

    // Apply floor division behavior
    if (resultNegative && hasRemainder) {
        result = result + int2048(1);
    }

    result.negative = resultNegative;
    result.normalize();
    return result;
}

inline int2048 operator%(int2048 a, const int2048 &b) {
    int2048 quotient = a / b;
    return a - quotient * b;
}

} // namespace sjtu

#endif
