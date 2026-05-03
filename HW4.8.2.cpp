#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

class big_integer 
{
private:
    std::vector<int> digits;

    void trim() 
    {
        while (digits.size() > 1 && digits.back() == 0)
            digits.pop_back();
    }

public:
    big_integer(const std::string& str) 
    {
        for (auto it = str.rbegin(); it != str.rend(); ++it) {
            digits.push_back(*it - '0');
        }
        trim();
    }

    big_integer(big_integer&& other) noexcept
        : digits(std::move(other.digits)) {}

    big_integer& operator=(big_integer&& other) noexcept 
    {
        if (this != &other) 
        {
            digits = std::move(other.digits);
        }
        return *this;
    }

    big_integer operator+(const big_integer& other) const 
    {
        big_integer result("0");
        result.digits.clear();

        int carry = 0;
        size_t n = std::max(digits.size(), other.digits.size());

        for (size_t i = 0; i < n || carry; ++i) 
        {
            int sum = carry;
            if (i < digits.size()) sum += digits[i];
            if (i < other.digits.size()) sum += other.digits[i];

            result.digits.push_back(sum % 10);
            carry = sum / 10;
        }

        return result;
    }

    big_integer operator*(int num) const 
    {
        big_integer result("0");
        result.digits.clear();

        int carry = 0;

        for (size_t i = 0; i < digits.size() || carry; ++i) 
        {
            long long cur = carry;
            if (i < digits.size())
                cur += 1LL * digits[i] * num;

            result.digits.push_back(cur % 10);
            carry = cur / 10;
        }

        result.trim();
        return result;
    }

    friend std::ostream& operator<<(std::ostream& os, const big_integer& num) 
    {
        for (auto it = num.digits.rbegin(); it != num.digits.rend(); ++it) {
            os << *it;

        }
        return os;
    }
};

int main() 
{
    auto number1 = big_integer("114575");
    auto number2 = big_integer("78524");
    auto result = number1 + number2;

    std::cout << result << std::endl; 

    auto mul = number1 * 3;
    std::cout << mul << std::endl;

    return EXIT_SUCCESS;
}