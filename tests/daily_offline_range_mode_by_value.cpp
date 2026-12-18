#include "../daily/algorithm/OfflineRangeModeByValue.hpp"
#include <algorithm>
#include <cassert>
#include <functional>
#include <limits>
#include <map>
#include <random>
#include <vector>

using namespace eez::daily;

template<class Less>
void verify(const std::vector<int>& a,const std::vector<MoPointAssignment<int>>& updates,
            const std::vector<RangeModeByValueQuery<int>>& queries,Less less) {
    const auto got = offline_range_mode_by_value<int>(a,updates,queries,less);
    assert(got.size() == queries.size());
    for (std::size_t i = 0; i < queries.size(); ++i) {
        const auto& q = queries[i];
        auto b = a;
        for (std::size_t t = 0; t < q.range.time; ++t) b[updates[t].index] = updates[t].value;
        std::map<int,int,Less> data(less);
        for (int j = q.range.l; j < q.range.r; ++j) {
            const auto x = b[j];
            if ((!q.low || !less(x,*q.low)) && (!q.high || !less(*q.high,x))) ++data[x];
        }
        int mode = 0;
        for (const auto& [x,f] : data) { (void)x; mode = std::max(mode,f); }
        std::vector<int> ties;
        for (const auto& [x,f] : data) if (f == mode) ties.push_back(x);
        const auto& ans = got[i];
        assert(ans.frequency == mode && ans.tied == static_cast<int>(ties.size()));
        if (mode) {
            assert(ans.first == ties.front());
            assert(ans.last == ties.back());
        } else assert(!ans.first && !ans.last);
        if (q.kth < ties.size()) assert(ans.kth == ties[q.kth]);
        else assert(!ans.kth);
    }
}

int main() {
    std::mt19937 gen(7748562);
    for (int trial = 0; trial < 1700; ++trial) {
        const int n = trial%36, m = !n || trial%4 == 0 ? 0 : gen()%48;
        std::vector<int> a(n);
        for (auto& x : a) x = static_cast<int>(gen()%23)-11;
        std::vector<MoPointAssignment<int>> updates;
        for (int i = 0; i < m; ++i)
            updates.push_back({static_cast<int>(gen()%n),static_cast<int>(gen()%37)-18});
        std::vector<RangeModeByValueQuery<int>> qs;
        for (int i = 0; i < 70; ++i) {
            int l = gen()%(n+1), r = gen()%(n+1);
            if (i%7 == 0) l = 0, r = n;
            if (l > r) std::swap(l,r);
            RangeModeByValueQuery<int> q{{l,r,gen()%(m+1)},std::nullopt,std::nullopt,gen()%18};
            if (i%2) q.low = static_cast<int>(gen()%45)-22;
            if (i%3) q.high = static_cast<int>(gen()%45)-22;
            if (q.low && q.high && (*q.low > *q.high) != (trial%2 == 1) && i%5)
                std::swap(q.low,q.high);
            qs.push_back(q);
        }
        if (trial%2) verify(a,updates,qs,std::greater<int>{});
        else verify(a,updates,qs,std::less<int>{});
    }
    struct Key { unsigned group, payload; };
    const auto less = [](const Key& a,const Key& b) { return a.group < b.group; };
    const std::vector<Key> equiv{{3,50},{3,75},{4,4},{4,7},{8,1}};
    const std::vector<MoPointAssignment<Key>> mods{{0,{4,60}}};
    const std::vector<RangeModeByValueQuery<Key>> query{
        {{0,5,0},Key{3,1000},Key{4,0},1}, {{0,5,1},std::nullopt,std::nullopt,0},
        {{2,4,0},Key{7,1},std::nullopt,0}};
    const auto equiv_result = offline_range_mode_by_value<Key>(equiv,mods,query,less);
    assert(equiv_result[0].frequency == 2 && equiv_result[0].tied == 2);
    assert(equiv_result[0].first->payload == 50 && equiv_result[0].last->payload == 4);
    assert(equiv_result[0].kth->payload == 4 && equiv_result[1].frequency == 3);
    assert(!equiv_result[2].first && !equiv_result[2].kth);

    std::vector<int> reversed;
    for (int i = 99999; i >= 0; --i) reversed.push_back(i);
    const std::vector<RangeModeByValueQuery<int>> large{
        {{0,100000,0},1241,89345,293},
        {{1000,99900,0},std::nullopt,std::nullopt,0},
        {{100,110,0},std::numeric_limits<int>::max(),std::nullopt,0}};
    auto ans = offline_range_mode_by_value<int>(reversed,{},large);
    assert(ans[0].frequency == 1 && ans[0].tied == 88105 && ans[0].kth == 1534);
    assert(ans[0].first == 1241 && ans[0].last == 89345);
    assert(ans[1].first == 100 && ans[1].last == 98999);
    assert(!ans[2].first);

    try {
        (void)offline_range_mode_by_value<int>({},std::vector<MoPointAssignment<int>>{{0,0}},{});
        assert(false);
    } catch (const std::out_of_range&) {}
    try {
        (void)offline_range_mode_by_value<int>({}, {}, std::vector<RangeModeByValueQuery<int>>{
            {{0,0,1},std::nullopt,std::nullopt,0}});
        assert(false);
    } catch (const std::out_of_range&) {}
}
