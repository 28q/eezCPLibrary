#include "../daily/fps/PartialFractions.hpp"
#include "../daily/fps/RationalQueries.hpp"
#include <cassert>
#include <random>
using namespace eez::daily::fps998;
using U=std::uint64_t;
std::mt19937 rng(91131);
static Series random_series(usize n) {
    Series p(n);
    for (auto& x:p) x=rng()%81;
    return p;
}
static Series direct(const Series& p,const Series& q,usize n) {
    Series ans(n);
    const mint z=q[0].inv();
    for (usize i=0; i<n; ++i) {
        mint x=p.coeff(i);
        for (usize j=1; j<=i && j<q.size(); ++j) x-=q[j]*ans[i-j];
        ans[i]=x*z;
    }
    return ans;
}
template<class F> static void bad(F f) {
    try { f(); } catch (const std::invalid_argument&) { return; }
    assert(false);
}
static void queries() {
    for (int t=0; t<70; ++t) {
        auto p=random_series(rng()%110),q=random_series(1+rng()%67);
        q[0]=1+rng()%78;
        q.push_back(0);
        RationalQueries plan(p,q);
        auto a=direct(p,q,1600);
        std::vector<U> ids{0,0,64,128,128,127};
        for (int i=0; i<55; ++i) ids.push_back(rng()%1600);
        auto batch=plan.batch(ids);
        for (usize i=0; i<ids.size(); ++i) assert(batch[i]==a[ids[i]]);
        assert(plan.nth(ids.back())==a[ids.back()]);
        assert(plan.window(99,40)==Series(a.begin()+99,a.begin()+139));
        for (int b=0; b<=7; ++b) {
            const usize stride=usize(1)<<b,offset=rng()%stride;
            auto [u,v]=plan.section(b,offset);
            auto z=direct(u,v,12);
            for (usize i=0; i<z.size(); ++i) assert(z[i]==a[offset+i*stride]);
        }
    }
    const U last=~U(0);
    std::vector<U> ids{last,0,last-1,last,5,1,2,3,U(1)<<63};
    auto plan=recurrence_queries({1,2,3},{0,0,1});
    auto r=plan.batch(ids);
    for (usize i=0; i<ids.size(); ++i) assert(r[i]==1+ids[i]%3);
    auto [p,q]=plan.section(64,last);
    assert(direct(p,q,6)==Series({1,2,3,1,2,3}));
    assert(plan.batch({}).empty());
    assert(rational_coefficients({},{2,-1},ids)==Series(ids.size()));
    assert(RationalQueries({3,4},{2}).nth(last)==0);
    bad([]{ RationalQueries({1},{0,1}); });
    bad([&]{ plan.section(3,8); });
    bad([&]{ plan.section(65,0); });
    bad([]{ recurrence_queries({0},{1,2}); });
}
static void fractions() {
    for (usize n:{0,1,3,8,23,62}) {
        Series q{7};
        std::vector<Pole> poles;
        for (usize i=0; i<n; ++i) {
            const usize m=(i==0 ? 37 : 1+rng()%4);
            mint x=i*7;
            poles.push_back({x,m});
            for (usize j=0; j<m; ++j) q*=Series{-x,1};
        }
        auto p=random_series(q.size()+11);
        for (int t=0; t<2; ++t) {
            auto f=partial_fractions(p,q,poles);
            auto [a,b]=f.combine();
            auto err=p*b-a*q;
            err.trim();
            assert(err.empty());
            for (int j=0; j<10; ++j) {
                mint x=1000+j;
                mint y=f.polynomial.eval(x);
                for (const auto& part:f.parts) {
                    auto z=(x-part.root).inv();
                    y+=part.coefficients.eval(z)*z;
                }
                assert(y*q.eval(x)==p.eval(x));
            }
            p={};
        }
    }
    std::vector<Pole> poles{ {1,2} };
    auto f=partial_fractions({3,4},{1,-2,1},poles);
    assert(f.parts[0].coefficients==Series({4,7}));
    bad([&]{ partial_fractions({1},{1,0,1},poles); });
    bad([]{ partial_fractions({1},{},{}); });
    bad([]{ partial_fractions({1},{1,1},{}); });
    bad([]{ partial_fractions({1},{0,0,1},std::vector<Pole>{ {0,1},{0,1} }); });
}
int main() {
    queries();
    fractions();
}
