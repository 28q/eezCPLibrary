#include "../daily/data-structure/CanonicalPersistentArray.hpp"

#include <algorithm>
#include <cassert>
#include <limits>
#include <numeric>
#include <optional>
#include <stdexcept>
#include <utility>
#include <random>
#include <vector>

using I = eez::daily::CanonicalPersistentArray<int>;
struct State { I::Version v; std::vector<int> oracle; };

static State patch(I& p,State dst,const State& src,std::size_t l,std::size_t r) {
    dst.v = p.copy(dst.v,src.v,l,r);
    for (auto i = l; i < r; ++i) dst.oracle[i] = src.oracle[i];
    return dst;
}
static State independent_merge(I& p,const State& o,const State& a,const State& b,
                               std::size_t l,std::size_t r) {
    auto ref = o.oracle;
    std::optional<std::size_t> conflict;
    for (auto i = l; i < r; ++i) {
        if (a.oracle[i] == o.oracle[i]) ref[i] = b.oracle[i];
        else if (b.oracle[i] == o.oracle[i] || a.oracle[i] == b.oracle[i]) ref[i] = a.oracle[i];
        else { conflict = i; break; }
    }
    const auto nodes = p.nodes();
    auto got = p.merge(o.v,a.v,b.v,l,r);
    assert(got.conflict == conflict);
    if (conflict) {
        assert(!got.version && nodes == p.nodes());
        return o;
    }
    assert(got.version);
    return {*got.version,std::move(ref)};
}
static void check(I& p,const State& a,const State& b,std::size_t l,std::size_t r) {
    std::optional<I::Index> first;
    for (auto i = l; i < r; ++i) if (a.oracle[i] != b.oracle[i]) { first = i; break; }
    assert((a.v == b.v) == (a.oracle == b.oracle));
    assert(p.first_difference(a.v,b.v,l,r) == first);
    for (std::size_t i = 0; i < a.oracle.size(); ++i) assert(p.get(a.v,i) == a.oracle[i]);
}
int main() {
    I empty(0,2);
    const auto v0 = empty.initial();
    assert(empty.fill(v0,0,0,5) == v0 && empty.merge(v0,v0,v0).version == v0);
    I foreign(0,2);
    bool bad = false;
    try { (void)empty.copy(v0,foreign.initial(),0,0); }
    catch (const std::invalid_argument&) { bad = true; }
    assert(bad);
    const auto abs_cmp = [](int a,int b){return (a<0?-a:a)<(b<0?-b:b);};
    eez::daily::CanonicalPersistentArray<int,decltype(abs_cmp)> equivalent(6,2,abs_cmp);
    assert(equivalent.fill(equivalent.initial(),1,4,-2) == equivalent.initial());

    for (int n = 1; n <= 5; ++n) {
        I p(n,0);
        std::vector<State> candidates;
        for (int mask = 0; mask < (1<<n); ++mask) {
            const auto v0n = p.initial();
            State x{v0n,std::vector<int>(n)};
            for (int i = 0; i < n; ++i) x.v = p.set(x.v,i,x.oracle[i] = (mask>>i)&1);
            auto backward = v0n;
            for (int i = n; i-- > 0;) backward = p.set(backward,i,x.oracle[i]);
            assert(backward == x.v);
            candidates.push_back(std::move(x));
        }
        for (const auto& a : candidates) for (const auto& b : candidates) {
            for (int l = 0; l <= n; ++l) for (int r = l; r <= n; ++r) check(p,a,b,l,r);
            for (const auto& o : candidates) {
                const auto m = independent_merge(p,o,a,b,0,n);
                check(p,m,o,0,n);
            }
        }
    }
    I three(3,0);
    std::vector<State> ternary;
    for (int mask = 0; mask < 27; ++mask) {
        auto v = three.initial();
        std::vector<int> a(3);
        for (int i = 0,x = mask; i < 3; ++i,x /= 3) v = three.set(v,i,a[i]=x%3);
        ternary.push_back({v,std::move(a)});
    }
    for (const auto& o : ternary) for (const auto& a : ternary) for (const auto& b : ternary)
        for (int l = 0; l <= 3; ++l) for (int r = l; r <= 3; ++r) {
            const auto m = independent_merge(three,o,a,b,l,r);
            check(three,m,o,0,3);
        }

    std::mt19937 rng(625001);
    for (int t = 0; t < 180; ++t) {
        const auto n = 1+rng()%71;
        I p(n,0);
        std::vector<State> states{{p.initial(),std::vector<int>(n)}};
        for (int step = 0; step < 560; ++step) {
            auto l = rng()%(n+1), r = rng()%(n+1);
            if (r < l) std::swap(l,r);
            const auto a = rng()%states.size(), b = rng()%states.size(), o = rng()%states.size();
            State x = states[a];
            if (step%3 == 0) {
                const int key = int(rng()%9)-4;
                x.v = p.fill(x.v,l,r,key);
                std::fill(x.oracle.begin()+l,x.oracle.begin()+r,key);
            } else if (step%3 == 1) x = patch(p,x,states[b],l,r);
            else x = independent_merge(p,states[o],states[a],states[b],l,r);
            check(p,x,states[o],l,r);
            check(p,states[a],states[b],l,r);
            states.push_back(std::move(x));
        }
    }
    constexpr auto max = std::numeric_limits<I::Index>::max();
    I enormous(max,9);
    const auto initial = enormous.initial();
    const auto a = enormous.fill(initial,1,max-1,3);
    assert(enormous.first_difference(initial,a,0,max) == 1);
    const auto b = enormous.set(initial,max-1,4);
    const auto merge = enormous.merge(initial,a,b);
    assert(merge.version && enormous.get(*merge.version,max-1) == 4);
    const auto c = enormous.fill(initial,max/2,max,2);
    assert(enormous.merge(initial,a,c).conflict == max/2);
    assert(enormous.fill(*merge.version,0,max,9) == initial);
    assert(enormous.copy(a,b,0,max) == b);
}
