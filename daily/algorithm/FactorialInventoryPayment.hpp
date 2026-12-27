#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FactorialInventoryPayment.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/FactorialInventoryPayment.hpp.html
#include <cstddef>
#include <cstdint>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline bool factorial_inventory_payment(std::span<const std::uint32_t> a, unsigned x) {
    if (x > 1000000)
        throw std::length_error("factorial target");
    std::vector<std::size_t> cnt(x);
    for (auto i : a)
        if (i < x)
            ++cnt[i];
    std::size_t carry = 0;
    for (unsigned j = 0; j < x; ++j) {
        auto t = cnt[j] + carry;
        if (t % (j + 1))
            return false;
        carry = t / (j + 1);
    }
    return true;
}
} // namespace eez::daily
