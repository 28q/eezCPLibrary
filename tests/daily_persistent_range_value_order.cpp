#include "../daily/data-structure/PersistentRangeValueOrder.hpp"

#include <algorithm>
#include <cassert>
#include <limits>
#include <optional>
#include <random>
#include <stdexcept>
#include <utility>
#include <vector>

using Index = eez::daily::PersistentRangeValueOrder;
using Key = Index::Key;
using V = Index::Version;
constexpr auto low = std::numeric_limits<Key>::min(), high = std::numeric_limits<Key>::max();
struct State { V version; std::vector<Key> flat; };

static void check(const Index& d,const State& state,std::size_t l,std::size_t r,Key x,Key y,bool ranks) {
    const auto& a = state.flat;
    std::vector<Key> s(a.begin()+l,a.begin()+r);
    std::sort(s.begin(),s.end());
    const auto v = state.version;
    assert(d.count_less(v,l,r,x) == std::size_t(std::lower_bound(s.begin(),s.end(),x)-s.begin()));
    const auto band = x > y ? 0 : (std::upper_bound(s.begin(),s.end(),y)-std::lower_bound(s.begin(),s.end(),x));
    assert(d.count_band(v,l,r,x,y) == std::size_t(band));
    for (std::size_t k = 0; k < s.size(); ++k) if (ranks || k == s.size()/2) {
        const auto pos = std::size_t(std::find(a.begin()+l,a.begin()+r,s[k])-a.begin());
        assert((d.kth(v,l,r,k) == Index::Hit{s[k],pos}));
    }
    assert(!d.kth(v,l,r,s.size()));
}
int main() {
    const std::vector<Key> allowed{low,-1,0,1,high};
    Index empty({},allowed);
    check(empty,{empty.initial(),{}},0,0,low,high,true);
    bool bad = false;
    const Index foreign({});
    try { (void)empty.kth(foreign.initial(),0,0,0); }
    catch (const std::invalid_argument&) { bad = true; }
    assert(bad);

    for (int code = 0; code < 729; ++code) {
        std::vector<Key> a(6);
        auto x=code;
        for (auto& v : a) { v = x%3==0 ? low : x%3==1 ? 0 : high; x/=3; }
        Index d(a,allowed);
        const auto orig = d.initial();
        for (std::size_t p = 0; p < a.size(); ++p) for (auto key : allowed) {
            const auto used = d.nodes();
            State next{d.set(orig,p,key),a};
            next.flat[p] = key;
            if (key == a[p]) assert(next.version == orig && d.nodes() == used);
            for (std::size_t l = 0; l <= a.size(); ++l) for (auto r = l; r <= a.size(); ++r) {
                check(d,next,l,r,low,0,true);
                check(d,{orig,a},l,r,0,high,false);
            }
        }
    }

    std::mt19937_64 rng(109814);
    for (int t = 0; t < 350; ++t) {
        const auto n = 1+rng()%100;
        std::vector<Key> keys{low,high};
        for (int i = 0; i < 50; ++i) keys.push_back(Key(rng()%169)-60);
        std::vector<Key> a(n);
        for (auto& v : a) v = keys[rng()%keys.size()];
        Index d(a,keys);
        std::vector<State> states{{d.initial(),a}};
        for (int j = 0; j < 150; ++j) {
            auto next = states[rng()%states.size()];
            const auto pos = rng()%n;
            const auto k = keys[rng()%keys.size()];
            next.version = d.set(next.version,pos,k);
            next.flat[pos] = k;
            auto l = rng()%(n+1),r = rng()%(n+1);
            if (l > r) std::swap(l,r);
            auto x = keys[rng()%keys.size()],y = keys[rng()%keys.size()];
            check(d,next,l,r,x,y,j%13==0);
            check(d,states[rng()%states.size()],l,r,x,y,false);
            assert(d.get(next.version,pos) == k);
            states.push_back(std::move(next));
        }
    }

    const std::vector<Key> sample{1,4,0,1,3};
    const Index s(sample);
    assert(s.kth(s.initial(),0,5,2)->value==1);
    assert(s.kth(s.initial(),1,3,1)->value==4);
    assert(s.kth(s.initial(),3,4,0)->value==1);
    Index two(sample);
    bad = false;
    try { (void)two.set(two.initial(),0,7); } catch (const std::invalid_argument&) { bad = true; }
    assert(bad);
    constexpr std::size_t n=32000;
    std::vector<Key> active(n);
    for (std::size_t i=0;i<n;++i) active[i]=n-i;
    Index big(active,allowed);
    auto old = big.initial(), modified = old;
    for (std::size_t i=0;i<1100;++i) modified=big.set(modified,i,low);
    assert(big.count_band(old,0,n,low,low)==0 && big.count_band(modified,0,n,low,low)==1100);
    assert((big.kth(modified,700,1400,300)==Index::Hit{low,700}));
    assert((big.kth(old,0,n,300)==Index::Hit{301,n-301}));
}
