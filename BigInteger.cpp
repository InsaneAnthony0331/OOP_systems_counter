#include "BigInteger.h"

#include <algorithm>
#include <cctype>
#include <cstddef>
#include <stdexcept>

namespace {

    bool is_valid_base(int base) {
        return base >= 2 && base <= 36;
    }

    int char_to_digit(char ch) {
        const unsigned char uch = static_cast<unsigned char>(ch);
        if (std::isdigit(uch)) {
            return ch - '0';
        }
        if (std::isalpha(uch)) {
            return std::toupper(uch) - 'A' + 10;
        }
        return -1;
    }

    char digit_to_char(uint32_t digit) {
        if (digit < 10) {
            return static_cast<char>('0' + digit);
        }
        return static_cast<char>('A' + digit - 10);
    }

}

BigInteger::BigInteger() = default;

BigInteger::BigInteger(uint32_t value) {
    while (value != 0) {
        limbs_.push_back(value % limb_base);
        value /= limb_base;
    }
}

BigInteger BigInteger::from_base_string(const std::string& value, int base) {
    if (!is_valid_base(base)) {
        throw std::invalid_argument("Base must be from 2 to 36");
    }
    if (value.empty()) {
        throw std::invalid_argument("Number is empty");
    }

    BigInteger result;
    for (char ch : value) {
        const int digit = char_to_digit(ch);
        if (digit < 0 || digit >= base) {
            throw std::invalid_argument("Number contains a digit outside its base");
        }
        result.multiply_by(static_cast<uint32_t>(base));
        result.add(static_cast<uint32_t>(digit));
    }
    return result;
}

void BigInteger::multiply_by(uint32_t multiplier) {
    if (multiplier == 0 || is_zero()) {
        limbs_.clear();
        return;
    }

    uint64_t carry = 0;
    for (uint32_t& limb : limbs_) {
        const uint64_t product = static_cast<uint64_t>(limb) * multiplier + carry;
        limb = static_cast<uint32_t>(product % limb_base);
        carry = product / limb_base;
    }
    if (carry != 0) {
        limbs_.push_back(static_cast<uint32_t>(carry));
    }
}

void BigInteger::add(uint32_t value) {
    uint64_t carry = value;
    size_t index = 0;

    while (carry != 0) {
        if (index == limbs_.size()) {
            limbs_.push_back(0);
        }
        const uint64_t sum = static_cast<uint64_t>(limbs_[index]) + carry;
        limbs_[index] = static_cast<uint32_t>(sum % limb_base);
        carry = sum / limb_base;
        ++index;
    }
}

void BigInteger::add(const BigInteger& other) {
    const size_t max_size = std::max(limbs_.size(), other.limbs_.size());
    limbs_.resize(max_size, 0);

    uint64_t carry = 0;
    for (size_t i = 0; i < max_size; ++i) {
        const uint64_t left = limbs_[i];
        const uint64_t right = (i < other.limbs_.size()) ? other.limbs_[i] : 0;
        const uint64_t sum = left + right + carry;
        limbs_[i] = static_cast<uint32_t>(sum % limb_base);
        carry = sum / limb_base;
    }
    if (carry != 0) {
        limbs_.push_back(static_cast<uint32_t>(carry));
    }
}

bool BigInteger::is_zero() const {
    return limbs_.empty();
}

std::string BigInteger::to_base_string(int base) const {
    if (!is_valid_base(base)) {
        throw std::invalid_argument("Base must be from 2 to 36");
    }
    if (is_zero()) {
        return "0";
    }

    BigInteger copy(*this);
    std::string result;

    while (!copy.is_zero()) {
        const uint32_t remainder = copy.divide_by(static_cast<uint32_t>(base));
        result.push_back(digit_to_char(remainder));
    }

    std::reverse(result.begin(), result.end());
    return result;
}

uint32_t BigInteger::divide_by(uint32_t divisor) {
    uint64_t remainder = 0;

    for (size_t i = limbs_.size(); i > 0; --i) {
        const uint64_t current = limbs_[i - 1] + remainder * limb_base;
        limbs_[i - 1] = static_cast<uint32_t>(current / divisor);
        remainder = current % divisor;
    }

    trim();
    return static_cast<uint32_t>(remainder);
}

void BigInteger::trim() {
    while (!limbs_.empty() && limbs_.back() == 0) {
        limbs_.pop_back();
    }
}
