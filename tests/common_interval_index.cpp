#include "../fast/tree/CommonIntervalIndex.hpp"
#include <cassert>
#include <numeric>
#include <random>
#include <set>

using Index = eez::fast::CommonIntervalIndex;
using P = std::pair<int,int>;
using Rows = std::vector<std::vector<int>>;
static void check(const Rows& rows) {
    const Index t(rows);
    const int n = int(rows[0].size());
    std::set<P> common, strong, decomposition;
    for (int l = 0; l < n; ++l) for (int r = l+1; r <= n; ++r) {
        bool good = true;
        for (const auto& a : rows) {
            const auto [lo,hi] = std::minmax_element(a.begin()+l,a.begin()+r);
            good &= *hi-*lo == r-l-1;
        }
        if (good) common.emplace(l,r);
    }
    for (auto [l,r] : common) {
        bool strong_interval = true;
        for (auto [a,b] : common)
            if ((l<a && a<r && r<b) || (a<l && l<b && b<r)) strong_interval = false;
        if (strong_interval) strong.emplace(l,r);
    }
    const auto& nodes = t.nodes();
    std::set<P> actual;
    for (std::size_t i = 0; i < nodes.size(); ++i) {
        const auto& a = nodes[i];
        assert(actual.emplace(a.l,a.r).second);
        if (i == 0) assert(a.parent == -1 && a.l == 0 && a.r == n);
        else assert(a.parent >= 0 && std::size_t(a.parent) < i);
        if (a.children.empty()) {
            assert(a.r == a.l+1);
            assert(decomposition.emplace(a.l,a.r).second);
        } else {
            assert(a.children.size() >= 2);
            int expected = a.l;
            for (int c : a.children) {
                assert(std::size_t(c) > i && std::size_t(c) < nodes.size());
                assert(nodes[c].parent == int(i) && nodes[c].l == expected);
                expected = nodes[c].r;
            }
            assert(expected == a.r);
            if (a.linear) {
                for (std::size_t l = 0; l < a.children.size(); ++l)
                    for (std::size_t r = l+1; r < a.children.size(); ++r)
                        assert(decomposition.emplace(nodes[a.children[l]].l,nodes[a.children[r]].r).second);
            } else {
                assert(decomposition.emplace(a.l,a.r).second);
            }
        }
    }
    assert(strong == actual && common == decomposition && t.total() == static_cast<long long>(common.size()));
    for (int l = 0; l <= n; ++l) for (int r = l; r <= n; ++r) {
        const P span{l,r};
        long long inside = 0;
        P closure{0,n};
        for (auto [a,b] : common) {
            inside += l <= a && b <= r;
            if (a <= l && r <= b && b-a < closure.second-closure.first) closure = {a,b};
        }
        assert(t.count_inside(l,r) == inside);
        assert(t.is_common(l,r) == common.contains(span));
        if (l != r) assert(t.closure(l,r) == closure);
    }
}

template<class E,class F> static void rejects(F f) {
    try { f(); } catch (const E&) { return; }
    assert(false);
}

int main() {
    for (int n = 0; n <= 7; ++n) {
        Rows r(1,std::vector<int>(n));
        std::iota(r[0].begin(),r[0].end(),0);
        do { check(r); } while (std::next_permutation(r[0].begin(),r[0].end()));
    }
    std::mt19937 rng(522019);
    for (int i = 0; i < 1800; ++i) {
        Rows r(1+rng()%5,std::vector<int>(rng()%18));
        for (auto& row : r) {
            std::iota(row.begin(),row.end(),0);
            std::shuffle(row.begin(),row.end(),rng);
        }
        check(r);
    }
    const int n = 80000;
    Rows big(2,std::vector<int>(n));
    std::iota(big[0].begin(),big[0].end(),0);
    std::iota(big[1].rbegin(),big[1].rend(),0);
    Index t(big);
    assert(t.total() == 1LL*n*(n+1)/2);
    assert(t.count_inside(100,1000) == 900LL*901/2);
    assert(t.is_common(1000,10000));
    rejects<std::invalid_argument>([]{Index t(Rows{});});
    rejects<std::invalid_argument>([]{Index t(Rows{{0},{0,1}});});
    rejects<std::invalid_argument>([]{Index t(Rows{{0,0}});});
    rejects<std::invalid_argument>([]{Index t(Rows{{1}});});
    rejects<std::invalid_argument>([&]{t.closure(1,1);});
    rejects<std::out_of_range>([&]{t.count_inside(-1,3);});
    rejects<std::out_of_range>([&]{t.is_common(6,5);});
    rejects<std::out_of_range>([&]{t.closure(0,n+1);});
}
