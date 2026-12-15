#include "../daily/data-structure/range_parallel_union.hpp"
#include <cassert>
#include <numeric>
#include <random>

using eez::daily::RangeParallelUnion;

int main() {
    RangeParallelUnion empty(0);
    assert(empty.merge(0, 0, 0) == 0);
    auto rejects = [](auto f) {
        try { f(); } catch (const std::out_of_range&) { return; }
        assert(false);
    };
    rejects([&] { empty.leader(0); });
    rejects([&] { empty.size(0); });
    RangeParallelUnion single(1);
    rejects([&] { single.merge(0, 0, -1); });
    rejects([&] { single.merge(0, 1, 1); });
    rejects([&] { single.merge(0, 0, 2); });
    rejects([&] { single.merge(-1, 0, 1); });
    try { RangeParallelUnion bad(-1); assert(false); }
    catch (const std::invalid_argument&) {}

    std::mt19937 rng(113631);
    for (int t = 0; t < 1600; ++t) {
        const int n = 1 + rng() % 50;
        RangeParallelUnion uf(n);
        std::vector<int> id(n), size(n, 1), weight(n), sum(n);
        std::iota(id.begin(), id.end(), 0);
        for (int i = 0; i < n; ++i) sum[i] = weight[i] = int(rng() % 11) - 5;
        long long score = 0;
        for (int q = 0; q < 24; ++q) {
            const int len = rng() % (n + 1);
            const int a = rng() % (n - len + 1), b = rng() % (n - len + 1);
            // Update the model one vertex pair at a time, relabeling by scan.
            int changes = 0;
            for (int i = 0; i < len; ++i) {
                int x = id[a+i], y = id[b+i];
                if (x == y) continue;
                for (int& z : id) if (z == y) z = x;
                ++changes;
            }
            int calls = 0;
            const int actual = uf.merge(a, b, len, [&](int x, int y) {
                assert(x != y && size[x] >= size[y] && size[y] > 0);
                assert(uf.leader(x) == x && uf.leader(y) == x);
                size[x] += size[y];
                size[y] = 0;
                assert(uf.size(x) == size[x]);
                score += sum[x] * sum[y];
                sum[x] += sum[y];
                ++calls;
            });
            assert(actual == changes && calls == changes);
            long long expected_score = 0;
            for (int i = 0; i < n; ++i) {
                int want = 0, w = 0;
                for (int j = 0; j < n; ++j) {
                    bool same = id[i] == id[j];
                    assert(uf.same(i, j) == same);
                    if (!same) continue;
                    ++want;
                    w += weight[j];
                    if (i < j) expected_score += weight[i] * weight[j];
                }
                assert(uf.size(i) == want && sum[uf.leader(i)] == w);
            }
            assert(score == expected_score);
        }
    }

    RangeParallelUnion large(500000);
    assert(large.merge(0, 1, 499999) == 499999);
    assert(large.size(123456) == 500000);
    assert(large.merge(3, 9, 499991) == 0);
}
