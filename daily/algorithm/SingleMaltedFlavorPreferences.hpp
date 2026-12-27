#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SingleMaltedFlavorPreferences.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SingleMaltedFlavorPreferences.hpp.html
#include <cstddef>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct FlavorPreferences {
    std::vector<std::size_t> normal;
    std::optional<std::size_t> malted;
};
inline std::optional<std::vector<bool>> minimum_malted_flavors(std::size_t n,
                                                               std::span<const FlavorPreferences> a) {
    std::vector<std::vector<std::size_t>> customers(n);
    std::vector<std::size_t> rem(a.size()), pending;
    std::vector<bool> malt(n);
    for (std::size_t i = 0; i < a.size(); ++i) {
        if (a[i].malted && *a[i].malted >= n)
            throw std::out_of_range("malted flavor");
        for (auto x : a[i].normal) {
            if (x >= n)
                throw std::out_of_range("normal flavor");
            customers[x].push_back(i);
        }
        rem[i] = a[i].normal.size();
        if (!rem[i])
            pending.push_back(i);
    }
    while (!pending.empty()) {
        auto i = pending.back();
        pending.pop_back();
        if (!a[i].malted)
            return std::nullopt;
        auto x = *a[i].malted;
        if (malt[x])
            continue;
        malt[x] = true;
        for (auto j : customers[x])
            if (!--rem[j])
                pending.push_back(j);
    }
    return malt;
}
} // namespace eez::daily
