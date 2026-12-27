#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ParityTargetRemovalGame.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ParityTargetRemovalGame.hpp.html
#include <cstdint>
#include <stdexcept>

namespace eez::daily {
inline bool parity_target_removal_game(std::uint32_t odd, std::uint32_t even, std::uint64_t k) {
    std::uint64_t n = std::uint64_t(odd) + even;
    if (k > n)
        throw std::invalid_argument("more remaining than available");
    auto d = n - k;
    if (!d)
        return odd % 2;
    if (!k)
        return false;
    auto h = d / 2;
    if (d % 2)
        return odd > h && (k % 2 || even > h);
    return k % 2 && even <= h;
}
} // namespace eez::daily
