#include "../daily/algorithm/OfflineRangeInversions.hpp"
#include "../daily/dp/MinimaxSequencePartition.hpp"
#include "../daily/dp/MonotoneSubsequenceOpt.hpp"
#include "../daily/dp/SubsetPartition.hpp"
#include "../daily/optimization/TwoMachineFlowShop.hpp"
#include <algorithm>
#include <bit>
#include <cassert>
#include <cstdint>
#include <functional>
#include <limits>
#include <numeric>
#include <optional>
#include <random>
#include <stdexcept>
#include <vector>

using namespace eez::daily;
using U = std::uint64_t;
using L = long long;

template<class F> void overflow(F test) {
    bool hit = false;
    try { test(); } catch (const std::overflow_error&) { hit = true; }
    assert(hit);
}

int main() {
    std::mt19937 rng(323232);
    for (int trial = 0; trial < 450; ++trial) {
        const int n = rng() % 11;
        std::vector<int> a(n);
        std::vector<L> w(n);
        for (int i = 0; i < n; ++i) {
            a[i] = int(rng() % 5) - 2;
            w[i] = int(rng() % 9) - 4;
        }
        for (bool strict : {false,true}) for (bool reverse : {false,true}) {
            const auto less = [=](int x, int y) { return reverse ? x > y : x < y; };
            const auto got = monotone_subsequence_opt<int>(a, w, U(1), strict, less);
            std::optional<L> best;
            U count = 0;
            for (int mask = 1; mask < (1 << n); ++mask) {
                bool ok = true;
                L score = 0;
                int last = -1;
                for (int i = 0; i < n; ++i) if (mask & (1 << i)) {
                    if (last != -1 && (less(a[i], a[last]) || (strict && a[i] == a[last]))) ok = false;
                    score += w[i];
                    last = i;
                }
                if (!ok) continue;
                if (!best || score > *best) best = score, count = 0;
                if (score == *best) ++count;
            }
            assert(bool(got) == bool(best));
            if (!got) continue;
            assert(got->score == best && got->count == count);
            L score = 0;
            int last = -1;
            for (auto i : got->indices) {
                assert(i < a.size() && int(i) > last);
                assert(last == -1 || (!less(a[i], a[last]) && (!strict || a[i] != a[last])));
                score += w[i];
                last = int(i);
            }
            assert(last != -1 && score == best);
        }
        std::vector<std::pair<int,int>> qs;
        for (int i = 0; i <= n; ++i) for (int j = i; j <= n; ++j) qs.emplace_back(i,j);
        const auto got = offline_range_inversions<int>(a, qs, std::greater<>());
        for (std::size_t k = 0; k < qs.size(); ++k) {
            const auto [l,r] = qs[k];
            L count = 0;
            for (int i = l; i < r; ++i) for (int j = i + 1; j < r; ++j) count += a[i] < a[j];
            assert(got[k] == count);
        }
    }
    for (int z = 0; z < 280; ++z) {
        const int n = rng() % 8, sz = 1 << n;
        std::vector<std::optional<L>> cost(sz);
        for (int i = 1; i < sz; ++i) if (rng() % 4) cost[i] = int(rng() % 37) - 18;
        std::optional<L> want;
        std::vector<int> b;
        const auto rec = [&](auto&& self,int i) -> void {
            if (i == n) {
                L sum = 0;
                for (auto mask : b) {
                    if (!cost[mask]) return;
                    sum += *cost[mask];
                }
                if (!want || sum < *want) want = sum;
                return;
            }
            for (std::size_t j = 0; j < b.size(); ++j) {
                b[j] ^= 1 << i;
                self(self,i + 1);
                b[j] ^= 1 << i;
            }
            b.push_back(1 << i);
            self(self,i + 1);
            b.pop_back();
        };
        rec(rec,0);
        const auto got = subset_partition(n,[&](auto s) { return cost[s]; });
        assert(bool(want) == bool(got));
        if (!got) continue;
        assert(got->cost == want);
        std::size_t used = 0;
        L sum = 0;
        for (auto s : got->blocks) {
            assert(s && s < cost.size() && !(s & used) && cost[s]);
            used |= s;
            sum += *cost[s];
        }
        assert(int(used) == sz - 1 && sum == want);
    }
    for (int z = 0; z < 350; ++z) {
        const int n = rng() % 8;
        std::vector<FlowShopJob> jobs(n);
        for (auto& j : jobs) j = {rng()%18, rng()%18};
        const auto got = two_machine_flow_shop(jobs);
        auto order = got.order;
        std::sort(order.begin(),order.end());
        assert(order.size() == jobs.size());
        for (std::size_t i = 0; i < order.size(); ++i) assert(order[i] == i);
        const auto duration = [&](const auto& seq, bool check) {
            U a = 0, b = 0;
            for (auto i : seq) {
                a += jobs[i].first;
                b = std::max(a,b) + jobs[i].second;
                if (check) assert(a == got.first_finish[i] && b == got.second_finish[i]);
            }
            return b;
        };
        U best = duration(got.order,true);
        do { best = std::min(best,duration(order,false)); }
        while (std::next_permutation(order.begin(), order.end()));
        assert(got.makespan == best);
    }
    for (int z = 0; z < 600; ++z) {
        const int n = 1 + rng()%11, k = 1 + rng()%n;
        std::vector<U> a(n);
        for (auto& x : a) x = rng()%13;
        U best = std::numeric_limits<U>::max();
        for (unsigned mask = 0; mask < (1U << (n - 1)); ++mask) {
            if (std::popcount(mask) != k - 1) continue;
            U mx = 0, cur = 0;
            for (int i = 0; i < n; ++i) {
                cur += a[i];
                if ((mask & (1U << i)) || i+1 == n) mx = std::max(mx,cur), cur = 0;
            }
            best = std::min(best,mx);
        }
        const auto got = minimax_sequence_partition(a,k);
        assert(got.maximum_sum == best && got.cuts.size() == std::size_t(k+1));
        assert(got.cuts.front() == 0 && got.cuts.back() == a.size());
        for (int i = 0; i < k; ++i) {
            assert(got.cuts[i] < got.cuts[i+1]);
            assert(std::accumulate(a.begin()+got.cuts[i],a.begin()+got.cuts[i+1],U(0)) <= best);
        }
    }
    constexpr auto umax = std::numeric_limits<U>::max();
    constexpr auto lmax = std::numeric_limits<L>::max();
    constexpr auto lmin = std::numeric_limits<L>::min();
    assert(minimax_sequence_partition({},0).cuts == std::vector<std::size_t>{0});
    const U big[]{umax,umax,0};
    assert(minimax_sequence_partition(big,2).maximum_sum == umax);
    overflow([&]{ (void)minimax_sequence_partition(big,1); });
    const FlowShopJob big_jobs[]{{0,umax},{umax,0}};
    assert(two_machine_flow_shop(big_jobs).makespan == umax);
    const FlowShopJob over_job[]{{umax,1}};
    overflow([&]{ (void)two_machine_flow_shop(over_job); });
    const int pair[]{0,1};
    const L low[]{lmin,-1}, high[]{lmax,1};
    assert(monotone_subsequence_opt<int>(pair,low,U(1))->score == -1);
    assert(monotone_subsequence_opt<int>(std::span(pair).first(1),std::span(low).first(1),U(1))->score == lmin);
    overflow([&]{ (void)monotone_subsequence_opt<int>(pair,high,U(1)); });
    overflow([&]{ (void)subset_partition(2,[&](auto s)->std::optional<L> { return s==3 ? 0 : lmin; }); });
    assert(subset_partition(1,[&](auto s){ assert(s==1); return lmin; })->cost == lmin);
}
