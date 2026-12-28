#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GeneratedDurationContestScore.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/GeneratedDurationContestScore.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
inline std::pair<std::uint64_t, std::uint32_t>
generated_duration_contest_score(std::uint64_t n, std::uint64_t time, std::uint32_t a, std::uint32_t b,
                                 unsigned c, unsigned t, std::uint32_t mod = 1000000007) {
    using U = std::uint64_t;
    if (!c || c > 1000000 || !t || t > c || !mod)
        throw std::invalid_argument("generator");
    std::vector<int> first(c + 1, -1);
    std::vector<unsigned> seq;
    while (seq.size() < n && first[t] < 0) {
        first[t] = static_cast<int>(seq.size());
        seq.push_back(t);
        t = 1 + static_cast<unsigned>((U(a) * t + b) % c);
    }
    std::vector<U> f(c + 1);
    for (auto x : seq)
        ++f[x];
    if (seq.size() < n) {
        auto start = static_cast<std::size_t>(first[t]), len = seq.size() - start;
        U extra = n - seq.size();
        for (auto i = start; i < seq.size(); ++i)
            f[seq[i]] += extra / len + (i - start < extra % len);
    }
    U elapsed = 0, solved = 0, s = 0;
    auto mul = [&](U x, U y) { return (x % mod) * (y % mod) % mod; };
    for (unsigned x = 1; x <= c; ++x) {
        U k = std::min(f[x], (time - elapsed) / x);
        if (!k)
            continue;
        auto u = k % 2 ? k : k / 2, v = k % 2 ? k / 2 + 1 : k + 1;
        s = (s + mul(k, elapsed) + mul(x, mul(u, v))) % mod;
        elapsed += k * x;
        solved += k;
    }
    return {solved, static_cast<std::uint32_t>(s)};
}
} // namespace eez::daily
