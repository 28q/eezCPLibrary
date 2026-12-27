#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AdversarialFreeItemResale.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/AdversarialFreeItemResale.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <numeric>
#include <queue>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct AdversarialResalePlan {
    std::int64_t profit;
    std::vector<std::size_t> bought, free;
};
inline AdversarialResalePlan
adversarial_free_item_resale(std::span<const std::pair<std::uint32_t, std::uint32_t>> items, std::size_t k) {
    using S = std::int64_t;
    if (items.size() > 1000000)
        throw std::length_error("items");
    if (k >= items.size())
        return {0, {}, {}};
    std::vector<std::size_t> p(items.size());
    std::iota(p.begin(), p.end(), std::size_t{});
    std::sort(p.begin(), p.end(), [&](auto i, auto j) { return items[i].second > items[j].second; });
    S future = 0, cost = 0, best = 0;
    auto gain = [&](auto i) { return std::max<S>(0, S(items[i].second) - items[i].first); };
    for (auto i : p)
        future += gain(i);
    std::priority_queue<std::uint32_t> heap;
    std::size_t split = 0;
    for (std::size_t j = 0; j <= p.size(); ++j) {
        if (heap.size() == k && future - cost > best) {
            best = future - cost;
            split = j;
        }
        if (j == p.size())
            break;
        auto i = p[j];
        future -= gain(i);
        heap.push(items[i].first);
        cost += items[i].first;
        if (heap.size() > k) {
            cost -= heap.top();
            heap.pop();
        }
    }
    AdversarialResalePlan z{best, {}, {}};
    if (!best)
        return z;
    z.free.assign(p.begin(), p.begin() + split);
    std::sort(z.free.begin(), z.free.end(), [&](auto i, auto j) { return items[i].first < items[j].first; });
    z.free.resize(k);
    z.bought = z.free;
    for (auto j = split; j < p.size(); ++j)
        if (gain(p[j]))
            z.bought.push_back(p[j]);
    return z;
}
} // namespace eez::daily
