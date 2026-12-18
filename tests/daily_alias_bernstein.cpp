#include "../daily/math/IntegerAliasSampler.hpp"
#include "../daily/math/BernsteinPolynomial.hpp"
#include "../daily/math/ModInt.hpp"
#include <cassert>
#include <cmath>
#include <limits>
#include <random>

using namespace eez::daily;
using U=std::uint64_t;
using F=ModInt<998244353>;

template<class T>
T horner(const std::vector<T>& a,T x) {
    T out{};
    for (auto i=a.size();i-->0;) out=out*x+a[i];
    return out;
}

static U choose(unsigned n,unsigned k) {
    U x=1;
    for (unsigned i=1;i<=k;++i) x=x*(n-i+1)/i;
    return x;
}

int main() {
    std::mt19937 rng(997187);
    for (int z=0;z<2700;++z) {
        std::vector<U> w(1+rng()%28);
        U total=0;
        for (auto& x:w) {
            x=(rng()%3?0:rng()%33);
            total+=x;
        }
        if (!total) { w[rng()%w.size()]=1;total=1; }
        const IntegerAliasSampler a(w);
        assert(a.size()==w.size()&&a.total_weight()==total);
        std::vector<U> actual(w.size());
        for (std::size_t i=0;i<w.size();++i)
            for (U ticket=0;ticket<total;++ticket) ++actual[a.pick(i,ticket)];
        for (std::size_t i=0;i<w.size();++i) assert(actual[i]==w.size()*w[i]);
    }
    for (int z=0;z<700;++z) {
        const auto n=2+rng()%31;
        const U max=std::numeric_limits<U>::max();
        U left=max;
        std::vector<U> w(n);
        for (std::size_t i=0;i+1<n;++i) {
            // Partition the full uint64 mass in deliberately large and uneven pieces.
            w[i]=(left/(n-i))*(rng()%3)/2;
            left-=w[i];
        }
        w.back()=left;
        std::shuffle(w.begin(),w.end(),rng);
        const IntegerAliasSampler a(w);
        std::vector<F> actual(n);
        for (std::size_t i=0;i<n;++i) {
            const auto fallback=a.pick(i,max-1);
            U cut=max;
            if (fallback!=i) {
                U l=0,r=max-1;
                while (l<r) {
                    const auto m=l+(r-l)/2;
                    if (a.pick(i,m)==i) l=m+1;
                    else r=m;
                }
                cut=l;
                assert(a.pick(i,cut)==fallback);
                if (cut) assert(a.pick(i,cut-1)==i);
            }
            actual[i]+=F(cut);
            actual[fallback]+=F(max-cut);
        }
        for (std::size_t i=0;i<n;++i) assert(actual[i]==F(n)*F(w[i]));
    }
    const U max=std::numeric_limits<U>::max();
    {
        const IntegerAliasSampler a(std::vector<U>{1,max-1});
        assert(a.total_weight()==max&&a.pick(0,0)==0&&a.pick(0,1)==0&&a.pick(0,2)==1&&a.pick(0,max-1)==1);
        assert(a.pick(1,0)==1&&a.pick(1,max-1)==1);
    }
    {
        const IntegerAliasSampler a(std::vector<U>{0,max,0,0,0});
        for (std::size_t i=0;i<a.size();++i) {
            assert(a.pick(i,0)==1&&a.pick(i,max-1)==1&&a.sample(rng)==1);
        }
        try { (void)a.pick(0,max); assert(false); }
        catch (const std::out_of_range&) {}
    }
    {
        const IntegerAliasSampler a(std::vector<U>{1,3,6});
        std::vector<U> hits(3);
        for (int i=0;i<20000;++i) ++hits[a.sample(rng)];
        assert(hits[0]>1600&&hits[0]<2400);
        assert(hits[1]>5500&&hits[1]<6500);
        assert(hits[2]>11500&&hits[2]<12500);
    }
    try { (void)IntegerAliasSampler(std::vector<U>{max,1}); assert(false); }
    catch (const std::overflow_error&) {}
    try { (void)IntegerAliasSampler(std::vector<U>{0}); assert(false); }
    catch (const std::invalid_argument&) {}

    for (int z=0;z<1800;++z) {
        const unsigned n=rng()%25;
        std::vector<F> p(n+1),d(n);
        for (auto& x:p) x=rng();
        for (unsigned i=1;i<=n;++i) d[i-1]=F(i)*p[i];
        const auto b=BernsteinPolynomial<F>::from_power(p);
        assert(b.to_power()==p);
        auto split_at=F(rng());
        if (z%5==0) split_at=0;
        if (z%7==0) split_at=1;
        const auto [l,r]=b.split(split_at);
        const auto db=b.derivative();
        for (int j=0;j<6;++j) {
            const F t(rng());
            const auto expected=horner(p,t);
            assert(b.evaluate(t)==expected);
            assert(db.evaluate(t)==horner(d,t));
            assert(l.evaluate(t)==horner(p,split_at*t));
            assert(r.evaluate(t)==horner(p,split_at+(F{1}-split_at)*t));
            F sum{};
            for (unsigned k=0;k<=n;++k)
                sum+=F(choose(n,k))*t.pow(k)*(F{1}-t).pow(n-k)*b.coefficients()[k];
            assert(sum==expected);
        }
    }
    for (int z=0;z<700;++z) {
        std::vector<long double> c(1+rng()%25);
        for (auto& x:c) x=(int(rng()%201)-100)/10.L;
        const BernsteinPolynomial<long double> p(c);
        const auto [lo,hi]=p.coefficient_bounds();
        const auto [l,r]=p.split(0.375L);
        for (int j=0;j<=20;++j) {
            const auto x=j/20.L;
            const auto y=p.evaluate(x);
            assert(lo-1e-12L<=y&&y<=hi+1e-12L);
            assert(std::abs(l.evaluate(x)-p.evaluate(0.375L*x))<1e-11L);
            assert(std::abs(r.evaluate(x)-p.evaluate(0.375L+0.625L*x))<1e-11L);
        }
    }
}
