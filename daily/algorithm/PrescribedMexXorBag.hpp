#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PrescribedMexXorBag.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/PrescribedMexXorBag.hpp.html
#include <cstdint>
#include <vector>

namespace eez::daily {
struct PrescribedMexXorBag {
    std::uint32_t prefix_size;
    std::vector<std::uint64_t> extra;
    std::uint64_t size() const { return std::uint64_t(prefix_size) + extra.size(); }
};
inline PrescribedMexXorBag prescribed_mex_xor_bag(std::uint32_t a, std::uint32_t b) {
    std::uint32_t p = 0;
    if (a) {
        auto v = a - 1;
        switch (v % 4) {
        case 0:
            p = v;
            break;
        case 1:
            p = 1;
            break;
        case 2:
            p = v + 1;
            break;
        default:
            break;
        }
    }
    auto d = p ^ b;
    if (!d)
        return {a, {}};
    if (d != a)
        return {a, {d}};
    std::uint64_t tag = std::uint64_t{1} << 32;
    return {a, {tag, tag ^ d}};
}
} // namespace eez::daily
