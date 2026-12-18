#include "../daily/algorithm/OfflineRangeFrequencyProfile.hpp"

#include <algorithm>
#include <cassert>
#include <cstdint>
#include <functional>
#include <limits>
#include <map>
#include <random>
#include <vector>

using namespace eez::daily;
using V = std::int64_t;

template<class Less>
static void check(const std::vector<V>& a, const std::vector<MoPointAssignment<V>>& updates,
                  const std::vector<RangeFrequencyQuery>& queries, Less less) {
    const auto ans = offline_range_frequency_profile<V>(a,updates,queries,less);
    assert(ans.size() == queries.size());
    for (std::size_t j = 0; j < queries.size(); ++j) {
        const auto q = queries[j];
        auto data = a;
        for (std::size_t t = 0; t < q.range.time; ++t) data[updates[t].index] = updates[t].value;
        std::map<V,std::size_t,Less> table(less);
        for (int i = q.range.l; i < q.range.r; ++i) ++table[data[i]];
        std::vector<std::size_t> fs;
        for (auto it = table.begin(); it != table.end(); ++it) fs.push_back(it->second);
        std::sort(fs.begin(),fs.end(),std::greater<>{});
        RangeFrequencyProfile want{};
        want.distinct = fs.size();
        if (!fs.empty()) want.mode_frequency = fs.front();
        for (std::size_t k = 0; k < fs.size(); ++k) {
            const auto f = fs[k];
            if (f == 1) ++want.singleton;
            if (f >= q.min_frequency && f <= q.max_frequency) ++want.in_band;
            if (f >= k+1) want.h_index = k+1;
            want.equal_pairs += f*(f-1)/2;
        }
        if (q.kth_rank && *q.kth_rank < fs.size()) want.kth_frequency = fs[*q.kth_rank];
        assert(ans[j] == want);
    }
}

int main() {
    const auto positive = [](V a,V b) { return (a>0)<(b>0); };
    const auto max = std::numeric_limits<std::size_t>::max();
    check({}, {}, {{{0,0,0},1,max,0}}, std::less<>{});
    check({-1,0,1,0,1}, {}, {{{0,5,0},1,2,1},{{1,5,0},2,max,0},{{1,1,0},1,1,max}},positive);
    bool bad = false;
    const auto invalid = [&](std::vector<RangeFrequencyQuery> invalid_queries) {
        return offline_range_frequency_profile<V>({}, {}, invalid_queries);
    };
    try { invalid({{{0,0,0},0,1}}); } catch (const std::invalid_argument&) { bad = true; }
    assert(bad);
    bad = false;
    try { invalid({{{0,0,0},3,2}}); } catch (const std::invalid_argument&) { bad = true; }
    assert(bad);
    bad = false;
    try { invalid({{{0,0,1},1,1}}); } catch (const std::out_of_range&) { bad = true; }
    assert(bad);
    bad = false;
    try {
        const std::vector<MoPointAssignment<V>> edits{{0,7}};
        (void)offline_range_frequency_profile<V>({},edits,{});
    } catch (const std::out_of_range&) { bad = true; }
    assert(bad);
    std::mt19937_64 rng(18002);
    const V vals[] = {std::numeric_limits<V>::min(),-2,-1,0,0,0,1,2,std::numeric_limits<V>::max()};
    for (int trial = 0; trial < 1900; ++trial) {
        const auto n = int(rng()%71);
        std::vector<V> a(n);
        for (auto& v : a) v = vals[rng()%9];
        std::vector<MoPointAssignment<V>> u;
        if (n && trial%4 != 0)
            for (int i = int(rng()%95); i != 0; --i) u.push_back({int(rng()%n),vals[rng()%9]});
        std::vector<RangeFrequencyQuery> qs;
        for (int i = 0; i < 140; ++i) {
            auto l = int(rng()%(n+1)), r = int(rng()%(n+1));
            if (r < l) std::swap(l,r);
            const auto lo = 1+rng()%18, hi = i%3 ? lo+rng()%16 : max;
            const auto kth = i%5 ? std::optional<std::size_t>(rng()%14) : std::nullopt;
            qs.push_back({{l,r,rng()%(u.size()+1)},lo,hi,kth});
        }
        if (trial%6) check(a,u,qs,std::less<>{});
        else check(a,u,qs,positive);
    }
    constexpr int n = 200000;
    std::vector<V> a(n,4);
    const std::vector<MoPointAssignment<V>> u{{0,7},{1,7},{n-1,7}};
    std::vector<RangeFrequencyQuery> q;
    for (std::size_t t = 0; t <= 3; ++t) q.push_back({{0,n,t},1,max,0});
    const auto ans = offline_range_frequency_profile<V>(a,u,q);
    for (std::uint64_t t = 0; t <= 3; ++t) {
        assert(ans[t].kth_frequency == n-t && ans[t].mode_frequency == n-t);
        assert(ans[t].distinct == 1+(t!=0));
        assert(ans[t].equal_pairs == (n-t)*(n-t-1)/2 + (t ? t*(t-1)/2 : 0));
    }
}
