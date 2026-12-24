#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/string/NeighborWordReductions.hpp
// https://28q.github.io/eezCPLibrary/daily/string/NeighborWordReductions.hpp.html
#include <algorithm>
#include <array>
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

// Merge unequal adjacent letters on {a,b,c} to the third one. Return the ends of
// source factors reducing to Q's letters, not a literal sequence of merge indices.
inline std::optional<std::vector<std::size_t>> ternary_neighbor_merge(std::string_view p, std::string_view q,
                                                                      std::size_t max_n = 230) {
    const auto n = p.size(), m = q.size();
    if (p.find_first_not_of("abc") != p.npos || q.find_first_not_of("abc") != q.npos)
        throw std::invalid_argument("ternary alphabet");
    if (m > n || (!m && n))
        return std::nullopt;
    if (n > max_n || n == std::numeric_limits<std::size_t>::max() ||
        n + 1 > std::numeric_limits<std::size_t>::max() / (n + 1))
        throw std::length_error("ternary DP limit");
    const auto w = n + 1;
    std::vector<unsigned char> d(w * w);
    for (std::size_t i = 0; i < n; i++)
        d[i * w + i + 1] = static_cast<unsigned char>(1u << (p[i] - 'a'));
    unsigned char merge[8][8]{};
    for (unsigned a = 0; a < 8; a++)
        for (unsigned b = 0; b < 8; b++)
            for (int i = 0; i < 3; i++)
                for (int j = 0; j < 3; j++)
                    if (i != j && (a >> i & 1) && (b >> j & 1))
                        merge[a][b] |= static_cast<unsigned char>(1u << (3 - i - j));
    for (std::size_t len = 2; len <= n; ++len)
        for (std::size_t l = 0; l + len <= n; l++) {
            auto r = l + len;
            for (auto k = l + 1; k < r && d[l * w + r] != 7; k++)
                d[l * w + r] |= merge[d[l * w + k]][d[k * w + r]];
        }
    std::vector<std::size_t> last((m + 1) * w, w);
    last[0] = 0;
    for (std::size_t j = 0; j < m; j++)
        for (std::size_t l = 0; l < n; l++)
            if (last[j * w + l] != w) {
                for (auto r = l + 1; r <= n; r++)
                    if (d[l * w + r] & (1u << (q[j] - 'a')))
                        last[(j + 1) * w + r] = l;
            }
    if (last[m * w + n] == w)
        return std::nullopt;
    std::vector<std::size_t> ends(m);
    auto r = n;
    for (auto j = m; j; j--) {
        ends[j - 1] = r;
        r = last[j * w + r];
    }
    return ends;
}
// Erase ADJACENT unequal letters until reaching Q. Return surviving original indices.
inline std::optional<std::vector<std::size_t>>
adjacent_unlike_pair_erases(std::string_view p, std::string_view q, std::size_t work = 50'000'000) {
    const auto n = p.size(), m = q.size();
    if (m > n || (n - m) % 2)
        return std::nullopt;
    if (n == std::numeric_limits<std::size_t>::max() || n + 1 > work / (n + 1) / (m + 1))
        throw std::length_error("unlike erase work cap");
    auto w = n + 1;
    std::vector<bool> good(w * w);
    for (std::size_t l = 0; l <= n; l++) {
        good[l * w + l] = true;
        std::array<std::size_t, 256> f{};
        std::size_t hi = 0;
        for (auto r = l; r < n; ++r) {
            hi = std::max(hi, ++f[static_cast<unsigned char>(p[r])]);
            auto len = r - l + 1;
            good[l * w + r + 1] = !(len % 2) && hi <= len / 2;
        }
    }
    std::vector<std::size_t> parent((m + 1) * w, w);
    parent[0] = 0;
    for (std::size_t j = 0; j < m; j++)
        for (std::size_t l = 0; l < n; l++)
            if (parent[j * w + l] != w)
                for (auto i = l; i < n; ++i)
                    if (p[i] == q[j] && good[l * w + i])
                        parent[(j + 1) * w + i + 1] = l;
    std::size_t r = 0;
    while (r <= n && !(parent[m * w + r] != w && good[r * w + n]))
        ++r;
    if (r > n)
        return std::nullopt;
    std::vector<std::size_t> out(m);
    for (auto j = m; j; j--) {
        out[j - 1] = r - 1;
        r = parent[j * w + r];
    }
    return out;
}
struct ErosionRounds {
    std::string remaining;
    std::vector<std::size_t> removed_at;
};
// Simultaneously erase every byte with an unequal present LEFT OR RIGHT neighbor in each round.
// Round numbers are 1-based (zero for survivors). Endpoints have only the actual neighbor.
inline ErosionRounds color_boundary_erosion(std::string_view p) {
    const auto n = p.size();
    ErosionRounds out{{}, std::vector<std::size_t>(n)};
    std::vector<std::size_t> l(n), r(n), layer, next, check;
    for (std::size_t i = 0; i < n; i++) {
        l[i] = i ? i - 1 : n;
        r[i] = i + 1;
    }
    auto unstable = [&](std::size_t i) {
        return (l[i] < n && p[l[i]] != p[i]) || (r[i] < n && p[r[i]] != p[i]);
    };
    for (std::size_t i = 0; i < n; i++)
        if (unstable(i)) {
            layer.push_back(i);
            out.removed_at[i] = 1;
        }
    for (std::size_t step = 1; !layer.empty(); ++step) {
        check.clear();
        next.clear();
        for (auto i : layer) {
            auto a = l[i], b = r[i];
            if (a < n) {
                r[a] = b;
                check.push_back(a);
            }
            if (b < n) {
                l[b] = a;
                check.push_back(b);
            }
        }
        for (auto i : check)
            if (!out.removed_at[i] && unstable(i)) {
                next.push_back(i);
                out.removed_at[i] = step + 1;
            }
        layer.swap(next);
    }
    for (std::size_t i = 0; i < n; i++)
        if (!out.removed_at[i])
            out.remaining += p[i];
    return out;
}
// Partition a binary string into as few ALTERNATING subsequences as possible.
inline std::optional<std::vector<std::size_t>> alternating_subsequence_tracks(std::string_view p) {
    std::array<std::vector<std::size_t>, 2> end;
    std::size_t num = 0;
    std::vector<std::size_t> out;
    for (char c : p) {
        if (c != '0' && c != '1')
            return std::nullopt;
        auto bit = unsigned(c - '0');
        std::size_t id;
        if (end[1 - bit].empty())
            id = num++;
        else {
            id = end[1 - bit].back();
            end[1 - bit].pop_back();
        }
        end[bit].push_back(id);
        out.push_back(id);
    }
    return out;
}
// Five Roman-like ranks A..E have magnitude 1,10,..10000. A term is negative
// iff a strictly larger rank occurs to its right. Maximize value under at most k substitutions.
inline std::int64_t ranom_substitution_value(std::string_view p, std::size_t k,
                                             std::size_t work = 20'000'000) {
    using I = std::int64_t;
    if (p.find_first_not_of("ABCDE") != p.npos)
        throw std::invalid_argument("not A..E");
    if (p.empty())
        return 0;
    k = std::min(k, p.size());
    if (p.size() > std::uint64_t(std::numeric_limits<I>::max() / 10000) || k + 1 > work / p.size())
        throw std::length_error("Ranom DP cap");
    constexpr std::array<I, 5> value{1, 10, 100, 1000, 10000};
    const auto neg = std::numeric_limits<I>::min();
    std::vector<std::array<I, 6>> d(k + 1), nx = d;
    for (auto &a : d)
        a.fill(neg);
    d[0][5] = 0;
    for (auto i = p.size(); i--;) {
        for (auto &a : nx)
            a.fill(neg);
        for (std::size_t t = 0; t <= k; t++)
            for (int high = 0; high < 6; high++) {
                if (d[t][high] == neg)
                    continue;
                for (int c = 0; c < 5; c++) {
                    auto next = t + std::size_t(c != p[i] - 'A');
                    if (next > k)
                        continue;
                    auto h = high == 5 ? c : std::max(c, high);
                    auto &ans = nx[next][h];
                    ans = std::max(ans, d[t][high] + (high != 5 && c < high ? -value[c] : value[c]));
                }
            }
        d.swap(nx);
    }
    I ans = neg;
    for (const auto &a : d)
        ans = std::max(ans, *std::max_element(a.begin(), a.end()));
    return ans;
}
} // namespace eez::daily
