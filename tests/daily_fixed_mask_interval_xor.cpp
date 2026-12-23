#include "../daily/algorithm/FixedMaskIntervalXor.hpp"
#include <algorithm>
#include <array>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <limits>
#include <queue>
#include <random>
#include <vector>

using namespace eez::daily;
using F = FixedXorIntervals;
using Word = std::uint64_t;

bool legal(std::size_t l, std::size_t r, std::size_t n, F family) {
    if (l >= r || r > n) return false;
    switch (family.shape()) {
    case F::Shape::all: return true;
    case F::Shape::prefix: return l == 0;
    case F::Shape::suffix: return r == n;
    case F::Shape::fixed_length: return r - l == family.length();
    }
    return false;
}

std::vector<int> bfs(int n, F family) {
    std::vector<unsigned> moves;
    for (int l = 0; l < n; ++l)
        for (int r = l + 1; r <= n; ++r)
            if (legal(l, r, n, family)) moves.push_back(((1U << (r - l)) - 1) << l);
    std::vector<int> distance(1U << n, -1);
    std::queue<unsigned> pending;
    pending.push(0);
    distance[0] = 0;
    while (!pending.empty()) {
        const auto u = pending.front();
        pending.pop();
        for (auto move : moves) {
            auto v = u ^ move;
            if (distance[v] < 0) {
                distance[v] = distance[u] + 1;
                pending.push(v);
            }
        }
    }
    return distance;
}

int main() {
    std::mt19937_64 rng(28);
    std::size_t cases = 0;
    for (int n = 0; n <= 9; ++n) {
        std::vector<F> families{F::all(), F::prefix(), F::suffix()};
        for (int k = 0; k <= n + 1; ++k) families.push_back(F::fixed_length(k));
        std::vector<Word> p(n);
        for (auto& x : p) x = rng();
        for (auto family : families) {
            auto expected = bfs(n, family);
            for (unsigned target = 0; target < (1U << n); ++target) {
                const auto mask = rng() | Word{1};
                auto q = p;
                for (int i = 0; i < n; ++i) if (target >> i & 1U) q[i] ^= mask;
                const auto count = fixed_mask_interval_xor_count(p, q, mask, family);
                const auto plan = fixed_mask_interval_xor_plan(p, q, mask, family);
                assert(bool(count) == (expected[target] >= 0) && bool(plan) == bool(count));
                if (plan) {
                    assert(*count == std::size_t(expected[target]) && plan->size() == *count);
                    auto cur = p;
                    for (auto [l, r] : *plan) {
                        assert(legal(l, r, n, family));
                        for (auto i = l; i < r; ++i) cur[i] ^= mask;
                    }
                    assert(cur == q);
                }
                ++cases;
            }
        }
    }
    std::vector<bool> bits{false, false, true, false}, flipped{true, true, false, false};
    assert(fixed_mask_interval_xor_count(bits, flipped, 1, F::fixed_length(3)) == 1);
    assert(fixed_mask_interval_xor_count(bits, bits, 0, F::fixed_length(0)) == 0);
    assert(!fixed_mask_interval_xor_plan(bits, flipped, 0));
    assert(!fixed_mask_interval_xor_count(bits, flipped, 2));
    assert(!fixed_mask_interval_xor_count(bits, flipped, 1, F::fixed_length(std::size_t(-1))));
    assert(!fixed_mask_interval_xor_plan(bits, std::vector<int>{0}, 1));

    // Signed inputs are first converted to 64-bit words, never narrowed to the
    // storage width of the sequence. A sign-bit-only XOR remains one operation.
    constexpr auto lo = std::numeric_limits<std::int64_t>::min();
    std::array<std::int64_t, 2> a{lo, lo + 3}, b{0, 3};
    assert(fixed_mask_interval_xor_count(a, b, Word{1} << 63) == 1);
    assert(!fixed_mask_interval_xor_count(std::array<int, 1>{-1}, std::array<int, 1>{0}, 0xffffffffULL));
    assert(fixed_mask_interval_xor_count(std::array<int, 1>{-1}, std::array<int, 1>{0}, ~Word{0}) == 1);

    constexpr std::size_t n = 200000, k = 100003;
    const Word mask = 0x9865312389abcdefULL;
    std::vector<Word> p(n), q(n);
    std::vector<bool> edges(n + 1);
    std::vector<std::size_t> expected;
    for (std::size_t i = 0; i + k <= n; ++i) if (rng() % 5 < 3) {
        expected.push_back(i);
        edges[i].flip();
        edges[i + k].flip();
    }
    bool toggle = false;
    for (std::size_t i = 0; i < n; ++i) {
        toggle ^= edges[i];
        p[i] = rng();
        q[i] = toggle ? p[i] ^ mask : p[i];
    }
    auto shape = F::fixed_length(k);
    assert(fixed_mask_interval_xor_count(p, q, mask, shape) == expected.size());
    auto plan = fixed_mask_interval_xor_plan(p, q, mask, shape);
    assert(plan && plan->size() == expected.size());
    std::vector<std::size_t> starts;
    for (auto [l, r] : *plan) {
        assert(legal(l, r, n, shape));
        starts.push_back(l);
    }
    std::sort(starts.begin(), starts.end());
    assert(starts == expected);
    q.back() ^= mask;
    assert(!fixed_mask_interval_xor_count(p, q, mask, shape));
    std::cout << cases << " full-state BFS distances/obstructions checked; large fixed window passed\n";
}
