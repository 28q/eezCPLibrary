#include <cassert>
#include <cstdint>
#include <limits>
#include <random>
#include <vector>
#include "../daily/optimization/SubsetParetoIndex.hpp"

using I = eez::daily::SubsetParetoIndex;
using U = std::uint64_t;
using W = I::Wide;

void compare(const std::vector<I::Item>& items, int half_range) {
    const I idx(items, 8192);
    std::vector<I::Result> brute;
    for (U mask = 0; mask < (U(1) << items.size()); ++mask) {
        I::Result sum{0, 0, mask};
        for (std::size_t i = 0; i < items.size(); ++i) {
            if ((mask >> i) & 1) {
                sum.used_weight += items[i].weight;
                sum.value += items[i].value;
            }
        }
        brute.push_back(sum);
    }
    for (int capacity = -half_range; capacity <= half_range; ++capacity) {
        const I::Result* want = nullptr;
        for (const auto& x : brute)
            if (x.used_weight <= capacity && (!want || x.value > want->value)) want = &x;
        const auto got = idx.best(capacity);
        assert(bool(got) == bool(want));
        if (want) {
            assert(got->mask == want->mask);
            assert(got->used_weight == want->used_weight);
            assert(got->value == want->value);
        }
    }
}

int main() {
    std::vector<I::Item> items(4);
    for (int code = 0; code < 6561; ++code) {
        int z = code;
        for (auto& item : items) {
            item = {z % 3 - 1, z / 3 % 3 - 1};
            z /= 9;
        }
        compare(items, 5);
    }
    std::mt19937_64 rng(319);
    for (int round = 0; round < 1200; ++round) {
        items.resize(rng() % 13);
        for (auto& item : items) item = {int(rng() % 51) - 25, int(rng() % 21) - 10};
        compare(items, 10);
    }

    constexpr auto low = std::numeric_limits<std::int64_t>::min();
    constexpr auto high = std::numeric_limits<std::int64_t>::max();
    constexpr W min_capacity = std::numeric_limits<W>::min();
    constexpr W max_capacity = std::numeric_limits<W>::max();
    items.assign(64, {low, high});
    const I extremes(items, 1);
    assert(!extremes.best(min_capacity));
    const auto chosen = extremes.best(W(low) * 64);
    assert(chosen && chosen->value == W(high) * 64 && chosen->mask == U(-1));
    assert(chosen->used_weight == W(low) * 64);
    assert(extremes.best(max_capacity)->mask == U(-1));
    items.assign(64, {0, 0});
    items.back() = {-1, 1};
    assert(I(items, 1).best(-1)->mask == (U(1) << 63));
    assert(!I(std::span<const I::Item>{}, 1).best(-1));
    assert(I(std::span<const I::Item>{}, 1).best(0)->mask == 0);

    items.resize(36);
    for (std::size_t i = 0; i < items.size(); ++i)
        items[i] = {1LL << (i % 18), 1LL << (i % 18)};
    const I full(items, 1U << 18);
    assert(full.best(100000)->mask == 100000);
    assert(full.best(1U << 18)->value == (1U << 18));
    try {
        (void)I(items, (1U << 18) - 1);
        assert(false);
    } catch (const std::length_error&) {}
    try {
        (void)I(items, 0);
        assert(false);
    } catch (const std::length_error&) {}
    items.resize(65);
    try {
        (void)I(items, 1);
        assert(false);
    } catch (const std::invalid_argument&) {}
}
