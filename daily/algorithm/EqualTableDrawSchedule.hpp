#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EqualTableDrawSchedule.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/EqualTableDrawSchedule.hpp.html
#include <cstdint>
#include <stdexcept>

namespace eez::daily {
class EqualTableDrawSchedule {
    std::uint32_t n_;

  public:
    explicit EqualTableDrawSchedule(std::uint32_t n) : n_(n) {
        if (!n)
            throw std::invalid_argument("positive team count");
    }
    std::uint32_t draws() const { return n_ % 2 ? 0 : n_ / 2; }
    int result(std::uint32_t i, std::uint32_t j) const {
        if (i >= n_ || j >= n_ || i == j)
            throw std::out_of_range("distinct teams");
        std::uint64_t d = (std::uint64_t(j) + n_ - i) % n_;
        return 2 * d < n_ ? 1 : 2 * d == n_ ? 0 : -1;
    }
};
} // namespace eez::daily
