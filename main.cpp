#include <charconv>
#include <compare>
#include <iostream>
#include <limits>
#include <optional>
#include <string>
#include <string_view>
#include <utility>

using Byte = unsigned char;
using std::cin;
using std::cout;
using std::istream;
using std::optional;
using std::ostream;
using std::string;
using std::string_view;

class Money {
    static constexpr long long maxWhole = std::numeric_limits<long>::max();
    static constexpr long long safeWhole = std::numeric_limits<long long>::max() / 200;
    static constexpr long long limit = (maxWhole < safeWhole ? maxWhole : safeWhole) * 100;

    long* rubles_ = nullptr;
    Byte* kopecks_ = nullptr;

    long long total() const {
        return rubles_ ? *rubles_ * 100LL + *kopecks_ : 0;
    }

    static optional<Money> fromTotal(long long total) {
        if (total < -limit || total > limit) {
            return std::nullopt;
        }

        long long rubles = total / 100;
        int kopecks = static_cast<int>(total % 100);
        if (kopecks < 0) {
            --rubles;
            kopecks += 100;
        }
        Money result;
        result.rubles_ = new long(static_cast<long>(rubles));
        result.kopecks_ = new Byte(static_cast<Byte>(kopecks));
        return result;
    }

public:
    Money() = default;

    Money(long rubles, Byte kopecks) : Money() {
        if (rubles < -limit / 100 || rubles > limit / 100 || kopecks > 99) {
            return;
        }
        const long long amount = rubles * 100LL + (rubles < 0 ? -kopecks : kopecks);
        if (auto result = fromTotal(amount)) {
            *this = std::move(*result);
        }
    }

    Money(const Money& other) : Money() {
        if (other.rubles_) {
            rubles_ = new long(*other.rubles_);
            kopecks_ = new Byte(*other.kopecks_);
        }
    }

    Money(Money&& other) noexcept
        : rubles_(std::exchange(other.rubles_, nullptr)),
          kopecks_(std::exchange(other.kopecks_, nullptr)) {}

    ~Money() {
        delete rubles_;
        delete kopecks_;
    }

    Money& operator=(const Money& other) {
        return *this = Money(other);
    }

    Money& operator=(Money&& other) noexcept {
        std::swap(rubles_, other.rubles_);
        std::swap(kopecks_, other.kopecks_);
        return *this;
    }

    optional<Money> operator+(const Money& other) const {
        return fromTotal(total() + other.total());
    }

    optional<Money> operator-(const Money& other) const {
        return fromTotal(total() - other.total());
    }

    optional<Money> operator*(int factor) const {
        const long long amount = total();
        const long long magnitude = factor < 0 ? -1LL * factor : factor;
        if (magnitude != 0 && (amount > limit / magnitude || amount < -limit / magnitude)) {
            return std::nullopt;
        }
        return fromTotal(amount * factor);
    }

    optional<Money> operator/(int divisor) const {
        if (divisor == 0) {
            return std::nullopt;
        }
        const long long amount = total();
        const long long magnitude = divisor < 0 ? -1LL * divisor : divisor;
        const long long absolute = amount < 0 ? -amount : amount;
        const long long rounded = (absolute + magnitude / 2) / magnitude;
        return fromTotal((amount < 0) != (divisor < 0) ? -rounded : rounded);
    }

    bool operator==(const Money& other) const {
        return total() == other.total();
    }

    auto operator<=>(const Money& other) const {
        return total() <=> other.total();
    }

    friend istream& operator>>(istream& input, Money& money) {
        string token;
        if (!(input >> token)) {
            return input;
        }

        string_view number = token;
        const bool negative = number.front() == '-';
        if (negative || number.front() == '+') {
            number.remove_prefix(1);
        }

        const auto dot = number.find('.');
        const auto whole = number.substr(0, dot);
        const auto fraction = dot == string_view::npos ? string_view{} : number.substr(dot + 1);
        long long rubles{};
        int kopecks{};

        const auto parse = [](string_view digits, auto& value) {
            if (digits.empty() || digits.front() < '0' || digits.front() > '9') {
                return false;
            }
            const auto end = digits.data() + digits.size();
            const auto result = std::from_chars(digits.data(), end, value);
            return result.ec == std::errc{} && result.ptr == end;
        };

        if (!parse(whole, rubles) || rubles > limit / 100
            || (dot != string_view::npos && (fraction.size() > 2 || !parse(fraction, kopecks)))) {
            input.setstate(std::ios::failbit);
            return input;
        }
        if (fraction.size() == 1) {
            kopecks *= 10;
        }

        const long long amount = rubles * 100 + kopecks;
        if (auto result = fromTotal(negative ? -amount : amount)) {
            money = std::move(*result);
        } else {
            input.setstate(std::ios::failbit);
        }
        return input;
    }

    friend ostream& operator<<(ostream& output, const Money& money) {
        long long amount = money.total();
        if (amount < 0) {
            output << '-';
            amount = -amount;
        }
        return output << amount / 100 << '.' << amount / 10 % 10 << amount % 10;
    }
};

void printResult(const char* label, const optional<Money>& result) {
    cout << label;
    if (result) {
        cout << *result;
    } else {
        cout << "Invalid operation";
    }
    cout << '\n';
}

int main() {
    Money first;
    Money second;
    int factor{};
    cout << "Enter two amounts and an integer factor: ";
    if (!(cin >> first >> second >> factor)) {
        return 1;
    }

    printResult("Sum: ", first + second);
    printResult("Difference: ", first - second);
    printResult("Product: ", first * factor);
    printResult("Quotient: ", first / factor);
    cout << "First " << (first == second ? "=" : first < second ? "<" : ">")
         << " second\n";
}
