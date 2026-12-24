#include "daily/algorithm/ZeroBounceClearStarts.hpp"
#include "daily/algorithm/WeightedUnequalPairRetention.hpp"
#include "daily/algorithm/SuffixHalvingKeyPlan.hpp"
#include "daily/algorithm/AlternatingEndConsumption.hpp"
#include "daily/algorithm/EndRemovalTargetSum.hpp"
#include "daily/algorithm/ThreeBlockDifferenceErasure.hpp"
#include "daily/algorithm/NondecreasingSegmentSumMerges.hpp"
#include "daily/algorithm/MaximumMountainUnderCaps.hpp"
#include "daily/algorithm/EqualCyclicWindowSumEdits.hpp"
#include "daily/algorithm/BudgetedBufferResizing.hpp"
#include <bit>
#include <cassert>
#include <iostream>
#include <set>
using V = std::vector<int>;
using namespace eez::daily;
auto words(int n, int k) {
    std::vector<V> a(1);
    for (int i = 0; i < n; ++i) {
        std::vector<V> b;
        for (auto &x : a) {
            for (int y = 0; y < k; ++y) {
                auto z = x;
                z.push_back(y);
                b.push_back(z);
            }
        }
        a.swap(b);
    }
    return a;
}
int main() {
    long long cases = 0;
    for (int n = 0; n <= 7; ++n)
        for (const auto &p : words(n, 3)) {
            auto a = zero_bounce_clear_starts(p);
            assert(a);
            std::set<std::pair<int, int>> ans;
            for (auto [idx, d] : *a)
                ans.emplace(int(idx), d);
            for (int i = 0; i < n; ++i)
                if (!p[i])
                    for (int d : {-1, 1}) {
                        auto v = p;
                        int cur = i, way = d;
                        while (cur >= 0 && cur < n) {
                            if (v[cur]) {
                                --v[cur];
                                way = -way;
                            }
                            cur += way;
                        }
                        assert(ans.contains({i, d}) ==
                               std::ranges::all_of(v, [](int x) { return x == 0; }));
                        ++cases;
                    }
            std::vector<std::uint32_t> prices(n);
            for (int i = 0; i < n; ++i)
                prices[i] = (p[i] + i) % 5;
            int best = 999, keys = 0;
            for (int m = 0; m < (1 << n); ++m) {
                V keep;
                int loss = 0, shift = 0, score = 0;
                for (int i = 0; i < n; ++i) {
                    if (m >> i & 1) {
                        keep.push_back(p[i]);
                        ++shift;
                        score += (p[i] >> shift);
                    } else {
                        loss += int(prices[i]);
                        score += (p[i] >> shift) - 1;
                    }
                }
                keys = std::max(keys, score);
                bool ok = keep.size() % 2 == 0;
                for (int j = 1; j < int(keep.size()); j += 2)
                    ok = ok && keep[j - 1] != keep[j];
                if (ok)
                    best = std::min(best, loss);
            }
            auto b = weighted_unequal_pair_retention(p, prices);
            assert(b && int(b->deleted_cost) == best);
            V q;
            int retained = 0;
            for (auto i : b->kept) {
                q.push_back(p[i]);
                retained += int(prices[i]);
            }
            assert(std::is_sorted(b->kept.begin(), b->kept.end()) && q.size() % 2 == 0);
            for (int i = 1; i < int(q.size()); i += 2)
                assert(q[i - 1] != q[i]);
            assert(retained + best == std::accumulate(prices.begin(), prices.end(), 0));
            auto ky = suffix_halving_key_plan(p, 1);
            assert(ky && ky->gain == keys);
            int h = 0, replay = 0;
            for (int i = 0; i < n; ++i) {
                if (ky->halves[i])
                    ++h;
                replay += (p[i] >> h) - int(!ky->halves[i]);
            }
            assert(replay == keys);
            cases += 2;
            auto t = p;
            for (auto &x : t)
                ++x;
            auto turns = alternating_end_consumption(t);
            assert(turns);
            int l = 0, r = n, last = 0, j = 0;
            for (auto [left, right, forward, sum] : *turns) {
                assert(forward == (j % 2 == 0));
                const auto mass = std::accumulate(t.begin() + int(left), t.begin() + int(right), 0);
                assert(mass == sum && (left == std::size_t(l) || right == std::size_t(r)));
                if (forward) {
                    assert(left == std::size_t(l));
                    l = int(right);
                } else {
                    assert(right == std::size_t(r));
                    r = int(left);
                }
                assert((mass > last || l == r) &&
                       mass - (forward ? t[right - 1] : t[left]) <= last);
                last = mass;
                ++j;
            }
            assert(l == r);
            ++cases;
            int maxgroups = 0;
            for (int m = 0; m < (1 << std::max(0, n - 1)); ++m) {
                V sums;
                int s = 0;
                for (int i = 0; i < n; ++i) {
                    s += t[i];
                    if (i + 1 == n || m >> i & 1) {
                        sums.push_back(s);
                        s = 0;
                    }
                }
                if (std::is_sorted(sums.begin(), sums.end()))
                    maxgroups = std::max(maxgroups, int(sums.size()));
            }
            auto gr = nondecreasing_segment_sum_merges(t);
            assert(gr && int(gr->size()) == maxgroups);
            l = 0;
            last = 0;
            for (auto end : *gr) {
                int s = std::accumulate(t.begin() + l, t.begin() + int(end), 0);
                assert(s >= last);
                l = int(end);
                last = s;
            }
            assert(l == n);
            ++cases;
            for (int target = -4; target <= 4; ++target) {
                V v = p;
                for (auto &x : v)
                    --x;
                int minimum = n + 1;
                for (int i = 0; i <= n; ++i)
                    for (int j = i; j <= n; ++j) {
                        int s = 0;
                        for (int k = 0; k < n; ++k)
                            if (k < i || k >= j)
                                s += v[k];
                        if (s == target)
                            minimum = std::min(minimum, i + n - j);
                    }
                auto e = end_removal_target_sum(v, target);
                assert((e ? int(e->left_count + e->right_count) : n + 1) == minimum);
                if (e) {
                    int s = 0;
                    for (int k = 0; k < n; ++k)
                        if (std::size_t(k) < e->left_count || std::size_t(n - k) <= e->right_count)
                            s += v[k];
                    assert(s == target);
                }
                ++cases;
            }
            if (n % 3 == 0) {
                int best3 = INT32_MAX;
                for (int m = 0; m < (1 << n); ++m)
                    if (std::popcount(unsigned(m)) == 2 * n / 3) {
                        int idx = 0, s = 0;
                        for (int i = 0; i < n; ++i)
                            if (m >> i & 1) {
                                s += (idx < n / 3 ? p[i] : -p[i]);
                                ++idx;
                            }
                        best3 = std::min(best3, s);
                    }
                auto z = three_block_difference_erasure(p);
                assert(z && z->difference == best3 && int(z->kept.size()) == 2 * n / 3);
                ++cases;
            }
            for (int k = 0; k <= std::min(n, 3); ++k) {
                int waste = n ? INT32_MAX : 0;
                for (int m = 0; m < (1 << std::max(0, n - 1)); ++m)
                    if (std::popcount(unsigned(m)) <= k) {
                        int sum = 0, beg = 0;
                        for (int i = 0; i < n; ++i)
                            if (i + 1 == n || m >> i & 1) {
                                int mx = *std::max_element(p.begin() + beg, p.begin() + i + 1);
                                for (int j2 = beg; j2 <= i; ++j2) {
                                    sum += mx - p[j2];
                                }
                                beg = i + 1;
                            }
                        waste = std::min(waste, sum);
                    }
                auto z = budgeted_buffer_resizing(p, k);
                assert(z && z->waste == waste);
                l = 0;
                int s = 0;
                for (auto [u, v, cap] : z->runs) {
                    assert(l == u && u < v);
                    for (int j2 = u; j2 < v; ++j2) {
                        assert(cap >= p[j2]);
                        s += cap - p[j2];
                    }
                    l = v;
                }
                assert(l == n && s == waste);
                ++cases;
            }
        }
    for (int n = 0; n <= 5; ++n) {
        auto all = words(n, 3);
        for (auto &p : all) {
            int best = INT32_MAX;
            for (auto &y : all) {
                bool fits = true, fall = false;
                int loss = 0;
                for (int i = 0; i < n; ++i) {
                    fits = fits && y[i] <= p[i];
                    loss += p[i] - y[i];
                    if (i) {
                        if (y[i] < y[i - 1])
                            fall = true;
                        if (fall && y[i] > y[i - 1])
                            fits = false;
                    }
                }
                if (fits)
                    best = std::min(best, loss);
            }
            auto a = maximum_mountain_under_caps(p);
            assert(int(a.decreases) == best);
            ++cases;
            for (int k = 1; k <= n; ++k) {
                int opt = INT32_MAX;
                for (auto &y : all) {
                    bool ok = true;
                    int first = 0, s = 0;
                    for (int j = 0; j < n; ++j) {
                        int win = 0;
                        for (int i = 0; i < k; ++i)
                            win += y[(j + i) % n];
                        if (j == 0)
                            first = win;
                        else
                            ok = ok && win == first;
                        s += std::abs(y[j] - p[j]);
                    }
                    if (ok)
                        opt = std::min(opt, s);
                }
                auto z = equal_cyclic_window_sum_edits(p, k);
                assert(z && int(z->unit_edits) == opt);
                for (int j = 0; j < n; ++j) {
                    assert(z->result[j] == z->result[(j + k) % n]);
                }
                ++cases;
            }
        }
    }
    assert(!end_removal_target_sum(V{1}, INT64_MIN));
    assert(!nondecreasing_segment_sum_merges(V{0}));
    std::cout << "range 09: " << cases << " independent comparisons passed\n";
}
