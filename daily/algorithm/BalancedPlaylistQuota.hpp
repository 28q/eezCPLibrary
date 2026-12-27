#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BalancedPlaylistQuota.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/BalancedPlaylistQuota.hpp.html
#include <cstddef>
#include <cstdint>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct BalancedPlaylistQuota {
    std::size_t minimum;
    std::vector<std::pair<std::size_t, unsigned>> edits;
};
inline BalancedPlaylistQuota balanced_playlist_quota(std::span<const std::int32_t> a, unsigned m) {
    if (!m || m > 1000000)
        throw std::invalid_argument("artist count");
    std::size_t target = a.size() / m;
    std::vector<std::size_t> cnt(m + 1);
    for (auto x : a)
        if (x > 0 && static_cast<unsigned>(x) <= m)
            ++cnt[x];
    BalancedPlaylistQuota z{target, {}};
    unsigned want = 1;
    for (std::size_t i = 0; i < a.size(); ++i) {
        while (want <= m && cnt[want] >= target)
            ++want;
        if (want > m)
            break;
        auto old = a[i];
        if (old > 0 && static_cast<unsigned>(old) <= m) {
            if (cnt[old] <= target)
                continue;
            --cnt[old];
        }
        ++cnt[want];
        z.edits.emplace_back(i, want);
    }
    return z;
}
} // namespace eez::daily
