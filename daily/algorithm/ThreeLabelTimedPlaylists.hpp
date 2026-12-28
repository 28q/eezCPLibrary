#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThreeLabelTimedPlaylists.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ThreeLabelTimedPlaylists.hpp.html
#include <array>
#include <bit>
#include <cstdint>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
inline std::uint32_t three_label_timed_playlists(std::span<const std::pair<std::uint32_t, unsigned>> a,
                                                 std::uint64_t time, std::uint32_t mod = 1000000007) {
    using U = std::uint64_t;
    if (!mod || a.size() > 20)
        throw std::invalid_argument("subset DP budget or modulus");
    for (auto [v, g] : a)
        if (!v || g > 2)
            throw std::invalid_argument("track");
    if (!time)
        return 1 % mod;
    auto m = 1u << a.size();
    std::vector<std::array<std::uint32_t, 3>> d(m);
    std::vector<U> sum(m);
    U ans = 0;
    for (unsigned s = 1; s < m; ++s) {
        unsigned t = s & (s - 1);
        sum[s] = sum[t] + a[std::countr_zero(s)].first;
        if (sum[s] > time)
            continue;
        for (unsigned bits = s; bits; bits &= bits - 1) {
            auto bit = bits & -bits;
            auto c = a[std::countr_zero(bit)].second;
            auto &prev = d[s ^ bit];
            U z = bit == s ? 1 : U(prev[(c + 1) % 3]) + prev[(c + 2) % 3];
            d[s][c] = static_cast<std::uint32_t>((d[s][c] + z) % mod);
        }
        if (sum[s] == time)
            ans = (ans + U(d[s][0]) + d[s][1] + d[s][2]) % mod;
    }
    return static_cast<std::uint32_t>(ans);
}
} // namespace eez::daily
