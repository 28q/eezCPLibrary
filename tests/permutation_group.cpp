#include "../fast/math/PermutationGroup.hpp"
#include <cassert>
#include <climits>
#include <random>
#include <set>

using G = eez::fast::PermutationGroup;
using V = G::Permutation;
static V identity(int n) {
    V p(n);
    std::iota(p.begin(),p.end(),0);
    return p;
}
static std::set<V> explicit_group(int n,const std::vector<V>& gens) {
    V id = identity(n);
    std::set<V> s{id};
    std::vector<V> q{id};
    for (std::size_t i = 0; i < q.size(); ++i)
        for (const auto& h : gens) {
            V y(n);
            for (int j = 0; j < n; ++j) y[j] = h[q[i][j]];
            if (s.insert(y).second) q.push_back(std::move(y));
        }
    return s;
}
static bool prefix(const V& p,const V& list) {
    return p.size() <= list.size() && std::equal(p.begin(),p.end(),list.begin());
}
static void check(int n,const std::vector<V>& gens) {
    G g(n);
    std::vector<V> prev;
    std::set<V> known{identity(n)};
    for (const auto& p : gens) {
        bool belongs = known.contains(p);
        assert(g.insert(p) == !belongs);
        prev.push_back(p);
        known = explicit_group(n,prev);
        assert(g.order_mod(LLONG_MAX) == static_cast<long long>(known.size()));
    }
    auto rad = g.radices();
    long long rank = 0;
    for (const auto& p : known) {
        assert(g.contains(p));
        auto d = g.digits(p);
        assert(d && g.at(*d) == p);
        long long k = 0;
        for (int i = 0; i < n; ++i) k = k*rad[i]+(*d)[i];
        assert(k == rank++);
        V q;
        for (int i = 0; i <= n; ++i) {
            auto x = known.lower_bound(q);
            assert(x != known.end() && prefix(q,*x) && g.complete(q) == *x);
            if (i == n) break;
            q.push_back(p[i]);
        }
    }
    V p = identity(n);
    do {
        const bool in = known.contains(p);
        assert(g.contains(p) == in && g.digits(p).has_value() == in);
    } while (n <= 6 && std::next_permutation(p.begin(),p.end()));
}
template<class E,class F> static void rejects(F f) {
    try { f(); } catch (const E&) { return; }
    assert(false);
}
int main() {
    std::mt19937 rng(145714);
    check(0,{{}});
    for (int t = 0; t < 120; ++t) {
        int n = 1+int(rng()%6);
        std::vector<V> s;
        for (unsigned i = 0, k = rng()%5; i < k; ++i) {
            V p = identity(n);std::shuffle(p.begin(),p.end(),rng);s.push_back(p);
        }
        check(n,s);
    }
    V p = identity(8), q = p;
    std::swap(p[0],p[1]);std::rotate(q.begin(),q.begin()+1,q.end());
    check(8,{p,q});
    const int n = 40;
    V a = identity(n),b = a;
    for (auto* v : {&a,&b}) {
        bool parity = false;
        for (int i = 1; i < n; ++i) {
            int k = int(rng()%(i+1));
            if (k != i) { std::swap((*v)[i],(*v)[k]); parity = !parity; }
        }
        if (parity) std::swap((*v)[0],(*v)[1]);
    }
    G even(n,{a,b});
    long long exp = 1,mod = 998244353;
    for (int i = 3; i <= n; ++i) exp = exp*i%mod;
    assert(even.order_mod(mod) == exp && even.radices()[n-2] == 1);
    p = identity(n);
    std::swap(p[0],p[1]);
    assert(!even.contains(p) && even.insert(p) && even.contains(p));
    assert(even.order_mod(mod) == 2*exp%mod && even.radices()[n-2] == 2);
    G small(3,{{0,2,1}});
    assert(!small.complete({1}));
    rejects<std::invalid_argument>([]{G bad(-1);});
    rejects<std::length_error>([]{G bad(257);});
    rejects<std::invalid_argument>([&]{small.insert({0,0,1});});
    rejects<std::invalid_argument>([&]{small.complete({0,0});});
    rejects<std::invalid_argument>([&]{small.at({1,0,0});});
    rejects<std::invalid_argument>([&]{small.order_mod(0);});
}
