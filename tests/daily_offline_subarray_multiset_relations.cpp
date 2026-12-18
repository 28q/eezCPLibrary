#include "../daily/algorithm/OfflineSubarrayMultisetRelations.hpp"

#include <algorithm>
#include <cassert>
#include <limits>
#include <map>
#include <numeric>
#include <random>
#include <stdexcept>
#include <vector>

using namespace eez::daily;
using I = std::int64_t;
using V = std::vector<I>;

static SubarrayMultisetRelation flat(const V& a,const V& b,SubarrayMultisetQuery q) {
    std::map<I,std::pair<std::size_t,std::size_t>> f;
    for (auto i = q.a_left; i < q.a_right; ++i) ++f[a[i]].first;
    for (auto i = q.b_left; i < q.b_right; ++i) ++f[b[i]].second;
    SubarrayMultisetRelation s{q.a_right-q.a_left,q.b_right-q.b_left,0,0,0,0,{},{}};
    for (const auto& [x,c] : f) {
        const auto [n,m] = c;
        s.a_distinct += n != 0;
        s.b_distinct += m != 0;
        s.multiset_intersection += std::min(n,m);
        s.set_intersection += n && m;
        if (!s.first_multiplicity_difference && n != m) s.first_multiplicity_difference = {x,n,m};
        if (!s.first_presence_difference && (!n || !m)) s.first_presence_difference = {x,n,m};
    }
    return s;
}
static void check(const V& a,const V& b,const std::vector<SubarrayMultisetQuery>& q,std::size_t width=0) {
    const auto s = offline_subarray_multiset_relations(a,b,q,width);
    assert(s.size() == q.size());
    for (std::size_t i = 0; i < s.size(); ++i) {
        const auto x = flat(a,b,q[i]);
        assert(s[i] == x);
        assert(s[i].same_set() == (!x.first_presence_difference));
        assert(s[i].same_multiset() == (!x.first_multiplicity_difference));
        assert(s[i].multiset_union() == x.a_size+x.b_size-x.multiset_intersection);
        assert(s[i].set_union() == x.a_distinct+x.b_distinct-x.set_intersection);
        assert(s[i].a_subset() == (x.set_intersection == x.a_distinct));
        assert(s[i].b_subset() == (x.set_intersection == x.b_distinct));
        assert(s[i].a_submultiset() == (x.multiset_intersection == x.a_size));
        assert(s[i].b_submultiset() == (x.multiset_intersection == x.b_size));
    }
}

int main() {
    check({}, {}, {{0,0,0,0}});
    bool bad = false;
    try { (void)offline_subarray_multiset_relations({}, {}, std::vector<SubarrayMultisetQuery>{{0,1,0,0}}); }
    catch (const std::out_of_range&) { bad = true; }
    assert(bad);
    std::vector<SubarrayMultisetQuery> q;
    for (std::size_t x = 0; x <= 3; ++x) for (auto y = x; y <= 3; ++y)
        for (std::size_t a = 0; a <= 3; ++a) for (auto b = a; b <= 3; ++b) q.push_back({x,y,a,b});
    const auto get = [](int x) {
        V a(3);
        for (auto& v : a) { v = x%3; x /= 3; }
        return a;
    };
    for (int x = 0; x < 27; ++x) for (int y = 0; y < 27; ++y)
        check(get(x),get(y),q,(x+y)%5);

    constexpr auto max = std::numeric_limits<I>::max(), min = std::numeric_limits<I>::min();
    const I vals[] = {min,min+1,-2,-1,0,0,1,2,max-1,max};
    std::mt19937_64 rng(501144);
    for (int t = 0; t < 740; ++t) {
        V a(rng()%93),b(rng()%93);
        for (auto& v : a) v = t%2 ? vals[rng()%10] : I(rng());
        for (auto& v : b) v = t%2 ? vals[rng()%10] : I(rng());
        q.clear();
        for (int i = 0; i < 200; ++i) {
            auto x = rng()%(a.size()+1),y = rng()%(a.size()+1);
            auto l = rng()%(b.size()+1),r = rng()%(b.size()+1);
            if (x > y) std::swap(x,y);
            if (l > r) std::swap(l,r);
            q.push_back({x,y,l,r});
        }
        check(a,b,q,t%3 ? 0 : 1+rng()%112);
    }

    const auto sample = [](const V& a,const V& b,const std::vector<SubarrayMultisetQuery>& q,
                           const std::vector<bool>& expect) {
        const auto ans = offline_subarray_multiset_relations(a,b,q);
        for (std::size_t i = 0; i < expect.size(); ++i) assert(ans[i].same_multiset() == expect[i]);
    };
    sample({1,2,3,2,4},{2,3,1,4,2},{{0,3,0,3},{0,2,2,5},{0,4,1,5},{0,5,0,5}},
           {true,false,false,true});
    sample({4,4,4,4},{4,4,4,4},{{0,2,1,3},{2,3,0,1},{0,3,0,4},{0,4,1,3}},
           {true,true,false,false});

    constexpr std::size_t n = 100000;
    V a(n),b(n);
    std::iota(a.begin(),a.end(),0);
    std::iota(b.rbegin(),b.rend(),0);
    q.clear();
    for (std::size_t i = 0; i < 5100; ++i) q.push_back({i,60000,n-60000,n-i});
    const auto s = offline_subarray_multiset_relations(a,b,q);
    for (std::size_t i = 0; i < s.size(); ++i) {
        assert(s[i].same_multiset() && s[i].same_set() && s[i].set_union() == 60000-i);
    }
    const auto diff = offline_subarray_multiset_relations(a,b,std::vector<SubarrayMultisetQuery>{{99999,n,100,100}});
    assert((diff[0].first_presence_difference == SubarrayMultisetMismatch{99999,1,0}));
}
