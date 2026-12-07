#pragma once

#include <compare>
#include <iosfwd>
#include <optional>

using namespace std;

using Byte = unsigned char;

class Money {
    long* rubles_ = nullptr;
    Byte* kopecks_ = nullptr;
    long long total() const;
    static optional<Money> fromTotal(long long total);

public:
    Money() = default;
    Money(long rubles, Byte kopecks);
    Money(const Money& other);
    Money(Money&& other) noexcept;
    ~Money();
    Money& operator=(const Money& other);
    Money& operator=(Money&& other) noexcept;
    optional<Money> operator+(const Money& other) const;
    optional<Money> operator-(const Money& other) const;
    optional<Money> operator*(int factor) const;
    optional<Money> operator/(int divisor) const;
    bool operator==(const Money& other) const;
    strong_ordering operator<=>(const Money& other) const;
    friend istream& operator>>(istream& input, Money& money);
    friend ostream& operator<<(ostream& output, const Money& money);
};
