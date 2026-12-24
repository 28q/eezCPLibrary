#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/string/RecursiveWordEdits.hpp
// https://28q.github.io/eezCPLibrary/daily/string/RecursiveWordEdits.hpp.html
#include <algorithm>
#include <array>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace eez::daily {

// Actions 'A': append A, 'B': append B THEN reverse the whole current word.
inline std::optional<std::string> append_ab_and_reverse_plan(std::string_view p, std::string_view q,
                                                             std::size_t cells = 12'000'000) {
    if (p.find_first_not_of("AB") != p.npos || q.find_first_not_of("AB") != q.npos)
        throw std::invalid_argument("not an AB word");
    const auto n = q.size(), m = p.size();
    if (m > n)
        return std::nullopt;
    if (p == q)
        return std::string{};
    if (n == std::numeric_limits<std::size_t>::max() || n + 1 > cells / (n + 1) / 2)
        throw std::length_error("AB table limit");
    const auto w = n + 1;
    std::vector<std::array<char, 2>> d(w * w);
    for (std::size_t l = 0; l + m <= n; l++)
        for (unsigned rev = 0; rev < 2; rev++) {
            bool ok = true;
            for (std::size_t j = 0; j < m; ++j) {
                if (p[j] != q[rev ? l + m - 1 - j : l + j]) {
                    ok = false;
                    break;
                }
            }
            if (ok)
                d[m * w + l][rev] = '.';
        }
    for (auto len = m + 1; len <= n; len++)
        for (std::size_t l = 0; l + len <= n; l++)
            for (unsigned v = 0; v < 2; v++) {
                auto r = l + len;
                char last = q[v ? l : r - 1], first = q[v ? r - 1 : l];
                if (last == 'A' && d[(len - 1) * w + l + v][v])
                    d[len * w + l][v] = 'A';
                else if (first == 'B' && d[(len - 1) * w + l + 1 - v][1 - v])
                    d[len * w + l][v] = 'B';
            }
    if (!d[n * w][0])
        return std::nullopt;
    std::string out;
    std::size_t l = 0;
    unsigned v = 0;
    for (auto len = n; len > m; --len) {
        auto c = d[len * w + l][v];
        out += c;
        if (c == 'A')
            l += v;
        else {
            l += 1 - v;
            v = 1 - v;
        }
    }
    std::reverse(out.begin(), out.end());
    return out;
}
// Recursively split into two nonempty parts, optionally exchange them, then
// apply the same construction inside each; count exchanged internal nodes.
inline std::optional<std::size_t> minimum_scramble_swaps(std::string_view p, std::string_view q,
                                                         std::size_t max_n = 55) {
    const auto n = p.size();
    if (n != q.size())
        return std::nullopt;
    if (p == q)
        return 0;
    if (n > max_n || n == std::numeric_limits<std::size_t>::max() ||
        n + 1 > std::numeric_limits<std::size_t>::max() / n / n)
        throw std::length_error("scramble table limit");
    const auto inf = n + 1;
    std::vector<std::size_t> d((n + 1) * n * n, inf);
    auto at = [&](std::size_t len, std::size_t i, std::size_t j) -> std::size_t & {
        return d[(len * n + i) * n + j];
    };
    for (std::size_t i = 0; i < n; i++)
        for (std::size_t j = 0; j < n; j++)
            if (p[i] == q[j])
                at(1, i, j) = 0;
    for (std::size_t len = 2; len <= n; len++)
        for (std::size_t i = 0; i <= n - len; i++)
            for (std::size_t j = 0; j <= n - len; j++) {
                auto &best = at(len, i, j);
                for (std::size_t k = 1; k < len && best; k++) {
                    best = std::min({best, at(k, i, j) + at(len - k, i + k, j + k),
                                     1 + at(k, i, j + len - k) + at(len - k, i + k, j)});
                }
            }
    if (at(n, 0, 0) >= inf)
        return std::nullopt;
    return at(n, 0, 0);
}
struct GoodWordEdits {
    std::size_t substitutions;
    std::string word;
};
// Level d: singleton is levels[d]; otherwise one half is all levels[d] and the other is good at d+1.
inline GoodWordEdits good_halves_substitutions(std::string_view p,
                                               std::string_view levels = "abcdefghijklmnopqrstuvwxyz") {
    auto n = p.size();
    if (!std::has_single_bit(n) || levels.size() < std::size_t(std::bit_width(n)))
        throw std::invalid_argument("power-of-two length and enough levels required");
    std::vector<bool> solid_left(n);
    std::string word(p);
    auto solve = [&](auto &&self, std::size_t u, std::size_t l, std::size_t r, unsigned h) -> std::size_t {
        if (r - l == 1)
            return p[l] != levels[h];
        auto mid = l + (r - l) / 2;
        auto a = self(self, 2 * u, l, mid, h + 1), b = self(self, 2 * u + 1, mid, r, h + 1);
        auto mismatch = [&](std::size_t l0, std::size_t r0) {
            return std::size_t(
                std::count_if(p.begin() + l0, p.begin() + r0, [&](char c) { return c != levels[h]; }));
        };
        auto left = mismatch(l, mid) + b, right = mismatch(mid, r) + a;
        solid_left[u] = left <= right;
        return std::min(left, right);
    };
    auto write = [&](auto &&self, std::size_t u, std::size_t l, std::size_t r, unsigned h) -> void {
        if (r - l == 1) {
            word[l] = levels[h];
            return;
        }
        auto mid = l + (r - l) / 2;
        if (solid_left[u]) {
            std::fill(word.begin() + l, word.begin() + mid, levels[h]);
            self(self, 2 * u + 1, mid, r, h + 1);
        } else {
            self(self, 2 * u, l, mid, h + 1);
            std::fill(word.begin() + mid, word.begin() + r, levels[h]);
        }
    };
    auto cost = solve(solve, 1, 0, n, 0);
    write(write, 1, 0, n, 0);
    return {cost, std::move(word)};
}
// Shortest subsequence of P that is NOT a subsequence of Q. Return original P positions.
inline std::optional<std::vector<std::size_t>>
shortest_uncommon_selection(std::string_view p, std::string_view q, std::size_t cap = 20'000'000) {
    const auto n = p.size(), m = q.size(), lim = std::numeric_limits<std::size_t>::max();
    if (!n)
        return std::nullopt;
    if (n == lim || m == lim || (n + 1) > cap / (m + 1))
        throw std::length_error("uncommon DP limit");
    const auto w = m + 1, inf = n + 1;
    std::vector<std::size_t> d((n + 1) * w, inf);
    for (auto i = n; i--;) {
        auto next = m;
        for (auto j = m + 1; j--;) {
            if (j < m && q[j] == p[i])
                next = j;
            auto take = next == m ? 1 : std::min(inf, 1 + d[(i + 1) * w + next + 1]);
            d[i * w + j] = std::min(take, d[(i + 1) * w + j]);
        }
    }
    if (d[0] == inf)
        return std::nullopt;
    std::vector<std::size_t> out;
    std::size_t j = 0;
    for (std::size_t i = 0; i < n; i++)
        if (d[i * w + j] != d[(i + 1) * w + j]) {
            out.push_back(i);
            auto k = q.find(p[i], j);
            if (k == q.npos)
                break;
            j = k + 1;
        }
    return out;
}
// Each position may be changed into a new distinct symbol outside the original byte alphabet.
// Minimize changes so equal labels are always farther apart than k.
inline std::vector<std::size_t> fresh_label_spacing(std::string_view p, std::size_t k) {
    std::array<std::size_t, 256> last;
    last.fill(p.size());
    std::vector<std::size_t> changed;
    for (std::size_t i = 0; i < p.size(); i++) {
        auto c = static_cast<unsigned char>(p[i]);
        if (last[c] != p.size() && i - last[c] <= k)
            changed.push_back(i);
        else
            last[c] = i;
    }
    return changed;
}
} // namespace eez::daily
