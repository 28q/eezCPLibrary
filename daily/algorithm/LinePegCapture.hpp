#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LinePegCapture.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/LinePegCapture.hpp.html
#include "detail/TransportTree.hpp"
#include <bit>
#include <optional>
#include <utility>
namespace eez::daily {
// Jump over an adjacent peg into an empty slot; remove the jumped peg.
inline std::optional<std::vector<std::pair<int, int>>> line_peg_capture(std::span<const int> p,
                                                                        std::span<const int> q) {
    using namespace transport_detail;
    check(p.size() == q.size());
    bits(p);
    bits(q);
    if (p.size() > 22)
        throw std::length_error("peg capture: N > 22");
    const auto n = static_cast<int>(p.size());
    unsigned a = 0, b = 0;
    for (int i = 0; i < n; ++i) {
        a |= unsigned(p[i]) << i;
        b |= unsigned(q[i]) << i;
    }
    const int want = std::popcount(b);
    std::vector<std::pair<int, int>> moves;
    if (a == b)
        return moves;
    if (std::popcount(a) <= want)
        return std::nullopt;
    std::vector<bool> dead(1U << n);
    auto rec = [&](auto &&self, unsigned s, int left) -> bool {
        if (left == want)
            return s == b;
        if (dead[s])
            return false;
        for (int i = 0; i + 2 < n; ++i) {
            const unsigned k = (s >> i) & 7;
            if (k != 3 && k != 6)
                continue;
            moves.emplace_back(k == 3 ? i : i + 2, k == 3 ? i + 2 : i);
            if (self(self, s ^ (7U << i), left - 1))
                return true;
            moves.pop_back();
        }
        dead[s] = true;
        return false;
    };
    if (rec(rec, a, std::popcount(a)))
        return moves;
    return std::nullopt;
}
} // namespace eez::daily
