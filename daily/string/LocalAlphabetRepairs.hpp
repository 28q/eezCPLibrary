#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/string/LocalAlphabetRepairs.hpp
// https://28q.github.io/eezCPLibrary/daily/string/LocalAlphabetRepairs.hpp.html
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

struct BinaryRunRepair {
    std::size_t max_run;
    std::vector<std::size_t> flips;
};
inline BinaryRunRepair minimize_binary_max_run(std::string_view p, std::size_t k) {
    for (char c : p)
        if (c != '0' && c != '1')
            throw std::invalid_argument("binary string required");
    const auto n = p.size();
    if (!n)
        return {0, {}};
    std::size_t even = 0;
    for (std::size_t i = 0; i < n; ++i)
        even += p[i] != char('0' + int(i % 2));
    if (std::min(even, n - even) <= k) {
        BinaryRunRepair out{1, {}};
        int first = even > n - even;
        for (std::size_t i = 0; i < n; ++i)
            if (p[i] != char('0' + (first ^ int(i % 2))))
                out.flips.push_back(i);
        return out;
    }
    auto runs = [&](auto visit) {
        for (std::size_t l = 0; l < n;) {
            auto r = l + 1;
            while (r < n && p[r] == p[l])
                ++r;
            visit(l, r);
            l = r;
        }
    };
    auto needed = [&](std::size_t b) {
        std::size_t z = 0;
        runs([&](auto l, auto r) { z += (r - l) / (b + 1); });
        return z;
    };
    std::size_t lo = 2, hi = n;
    while (lo < hi) {
        auto mid = lo + (hi - lo) / 2;
        if (needed(mid) <= k)
            hi = mid;
        else
            lo = mid + 1;
    }
    BinaryRunRepair out{lo, {}};
    runs([&](auto l, auto r) {
        auto num = (r - l) / (lo + 1);
        for (std::size_t t = 1; t <= num; ++t) {
            auto at = l + t * (lo + 1) - 1;
            out.flips.push_back(at - (at == r - 1));
        }
    });
    return out;
}
// Take bytes only from the two ends. Quota is a bag, e.g. "aab" means at least 2 a's and 1 b.
struct EndQuotaPlan {
    std::size_t left, right;
};
inline std::optional<EndQuotaPlan> minimum_end_quota(std::string_view p, std::string_view quota) {
    std::array<std::size_t, 256> limit{}, now{};
    for (unsigned char c : p)
        ++limit[c];
    for (unsigned char c : quota) {
        if (!limit[c])
            return std::nullopt;
        --limit[c];
    }
    const auto n = p.size();
    EndQuotaPlan best{0, n};
    std::size_t l = 0;
    for (std::size_t r = 0; r < n; ++r) {
        auto c = static_cast<unsigned char>(p[r]);
        ++now[c];
        while (now[c] > limit[c])
            --now[static_cast<unsigned char>(p[l++])];
        if (r + 1 - l > n - best.left - best.right)
            best = {l, n - 1 - r};
    }
    return best;
}
struct TransitionFill {
    std::int64_t cost;
    std::string word;
};
inline TransitionFill fill_directional_transitions(std::string_view p, std::int32_t cj, std::int32_t jc) {
    if (p.size() > std::size_t(INT32_MAX))
        throw std::length_error("transition length");
    auto n = p.size();
    if (!n)
        return {0, {}};
    std::vector<std::array<unsigned char, 2>> par(n);
    constexpr auto inf = INT64_MAX;
    std::array<std::int64_t, 2> d{0, 0};
    for (std::size_t i = 0; i < n; ++i) {
        if (p[i] != 'C' && p[i] != 'J' && p[i] != '?')
            throw std::invalid_argument("C,J,? required");
        std::array<std::int64_t, 2> g{inf, inf};
        for (int z = 0; z < 2; ++z)
            if (p[i] == '?' || p[i] == (z ? 'J' : 'C')) {
                for (int a = 0; a < 2; ++a)
                    if (d[a] != inf) {
                        auto val = d[a] + ((i && a != z) ? (a ? jc : cj) : 0);
                        if (val < g[z]) {
                            g[z] = val;
                            par[i][z] = static_cast<unsigned char>(a);
                        }
                    }
            }
        d = g;
    }
    int z = d[1] < d[0];
    TransitionFill out{d[z], std::string(p)};
    for (auto i = n; i--;) {
        out.word[i] = z ? 'J' : 'C';
        z = par[i][z];
    }
    return out;
}
// Valid words do not repeat the previous one or two letters. Alphabet is a..a+k-1.
inline std::optional<std::string> next_two_back_distinct(std::string_view p, int k) {
    if (k < 1 || k > 26)
        throw std::invalid_argument("alphabet size");
    std::string s(p);
    auto ok = [&](std::size_t i, int c) { return (!i || s[i - 1] != c) && (i < 2 || s[i - 2] != c); };
    for (std::size_t i = 0; i < s.size(); ++i)
        if (s[i] < 'a' || s[i] >= 'a' + k || !ok(i, s[i]))
            throw std::invalid_argument("invalid input word");
    for (auto i = s.size(); i--;) {
        for (int c = p[i] + 1; c < 'a' + k; ++c)
            if (ok(i, c)) {
                s[i] = static_cast<char>(c);
                bool possible = true;
                for (auto j = i + 1; j < s.size(); ++j) {
                    int x = 'a';
                    while (x < 'a' + k && !ok(j, x))
                        ++x;
                    if (x == 'a' + k) {
                        possible = false;
                        break;
                    }
                    s[j] = static_cast<char>(x);
                }
                if (possible)
                    return s;
            }
    }
    return std::nullopt;
}
struct CaptionRepair {
    std::size_t cost;
    std::string word;
};
// Cost is the number of unit steps along a..z. Every final run has length at least three.
inline std::optional<CaptionRepair> minimum_good_caption(std::string_view p, std::size_t cap = 20000000) {
    for (char c : p)
        if (c < 'a' || c > 'z')
            throw std::invalid_argument("lowercase letters required");
    const auto n = p.size();
    if (!n)
        return CaptionRepair{0, {}};
    if (n < 3)
        return std::nullopt;
    if (n > cap / 78 || n > std::numeric_limits<std::size_t>::max() / 26)
        throw std::length_error("caption cap");
    const auto inf = 26 * n + 1;
    std::vector<unsigned char> action(n * 78);
    std::array<std::size_t, 78> d, g;
    for (int a = 0; a < 26; ++a) {
        d[a * 3] = d[a * 3 + 1] = inf;
        d[a * 3 + 2] = 0;
    }
    using P = std::pair<std::size_t, int>;
    P start{};
    for (auto i = n; i--;) {
        const int src = p[i] - 'a';
        auto diff = [&](int c) { return std::size_t(c > src ? c - src : src - c); };
        P best{inf, 26}, second{inf, 26};
        for (int a = 0; a < 26; ++a) {
            P v{std::min(inf, d[a * 3] + diff(a)), a};
            if (v < best) {
                second = best;
                best = v;
            } else if (v < second)
                second = v;
        }
        if (!i)
            start = best;
        for (int a = 0; a < 26; ++a)
            for (int run = 0; run < 3; ++run) {
                auto u = a * 3 + run;
                P candidate{std::min(inf, d[a * 3 + std::min(2, run + 1)] + diff(a)), a};
                if (run == 2)
                    candidate = std::min(candidate, best.second == a ? second : best);
                g[u] = candidate.first;
                action[i * 78 + u] = static_cast<unsigned char>(candidate.second);
            }
        d = g;
    }
    CaptionRepair out{start.first, std::string(1, char('a' + start.second))};
    int a = start.second, run = 0;
    for (std::size_t i = 1; i < n; ++i) {
        int c = action[i * 78 + a * 3 + run];
        out.word.push_back(char('a' + c));
        run = (a == c) ? std::min(2, run + 1) : 0;
        a = c;
    }
    return out;
}
} // namespace eez::daily
