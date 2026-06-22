#ifndef BASE_ADDITION_BIG_INTEGER_HPP
#define BASE_ADDITION_BIG_INTEGER_HPP

#include <cstdint>
#include <string>
#include <vector>

class BigInteger {
public:
    BigInteger();
    explicit BigInteger(uint32_t value);

    static BigInteger from_base_string(const std::string& value, int base);

    void multiply_by(uint32_t multiplier);
    void add(uint32_t value);
    void add(const BigInteger& other);

    bool is_zero() const;
    std::string to_base_string(int base) const;

private:
    static const uint32_t limb_base = 1000000000U;

    std::vector<uint32_t> limbs_;

    uint32_t divide_by(uint32_t divisor);
    void trim();
};

#endif
