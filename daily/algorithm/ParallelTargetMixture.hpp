#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ParallelTargetMixture.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ParallelTargetMixture.hpp.html
#include <algorithm>
#include <array>
#include <cstdint>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct MixtureSource {
    std::uint32_t rate, temperature;
};
inline std::optional<long double> parallel_target_mixture(std::span<const MixtureSource> a,
                                                          std::uint64_t volume, std::uint32_t target) {
    using U = std::uint64_t;
    if (a.size() > 1000 || target > 100000000)
        throw std::out_of_range("mixture limits");
    std::array<std::vector<std::pair<unsigned, unsigned>>, 2> s;
    std::array<U, 2> heat{}, flow{};
    U neutral = 0;
    for (auto [rate, temp] : a) {
        if (rate > 100000000 || temp > 100000000)
            throw std::out_of_range("source limits");
        if (target == temp) {
            neutral += rate;
            continue;
        }
        auto g = temp > target ? 1 : 0;
        unsigned d = g ? temp - target : target - temp;
        s[g].emplace_back(d, rate);
        heat[g] += U(d) * rate;
        flow[g] += rate;
    }
    if (!volume)
        return 0;
    unsigned small = heat[0] < heat[1] ? 0 : 1, large = small ^ 1;
    auto need = heat[small];
    long double rate = neutral + flow[small];
    std::sort(s[large].begin(), s[large].end());
    for (auto [delta, r] : s[large]) {
        U take = std::min(need, U(delta) * r);
        rate += static_cast<long double>(take) / delta;
        need -= take;
        if (!need)
            break;
    }
    if (rate == 0)
        return std::nullopt;
    return volume / rate;
}
} // namespace eez::daily
