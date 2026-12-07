#pragma once

#include <compare>
#include <iosfwd>
#include <optional>

using Byte = unsigned char;

class Money {
    long* rubles_ = nullptr;
    Byte* kopecks_ = nullptr;
    long long total() const;
    static std::optional<Money> fromTotal(long long total);

public:
    Money() = default;
    Money(long rubles, Byte kopecks);
    Money(const Money& other);
    Money(Money&& other) noexcept;
    ~Money();
    Money& operator=(const Money& other);
    Money& operator=(Money&& other) noexcept;
    std::optional<Money> operator+(const Money& other) const;
    std::optional<Money> operator-(const Money& other) const;
    std::optional<Money> operator*(int factor) const;
    std::optional<Money> operator/(int divisor) const;
    bool operator==(const Money& other) const;
    std::strong_ordering operator<=>(const Money& other) const;
    friend std::istream& operator>>(std::istream& input, Money& money);
    friend std::ostream& operator<<(std::ostream& output, const Money& money);
};
