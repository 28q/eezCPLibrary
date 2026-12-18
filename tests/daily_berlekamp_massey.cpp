#include "../daily/dp/BerlekampMassey.hpp"
#include "../daily/convolution/ntt998.hpp"

#include <bit>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <random>
#include <vector>

using namespace eez::daily;
struct Bit {
    bool x=false;
    Bit() = default;
    Bit(int v) : x(v&1) {}
    friend Bit operator+(Bit a,Bit b) {return int(a.x!=b.x);}
    friend Bit operator-(Bit a,Bit b) {return a+b;}
    friend Bit operator*(Bit a,Bit b) {return int(a.x && b.x);}
    friend Bit operator/(Bit a,Bit b) {assert(b.x);return a;}
    friend bool operator==(Bit,Bit) = default;
};
static void exhaustive() {
    constexpr unsigned n=11;
    for(unsigned bits=0;bits<(1U<<n);++bits) {
        BerlekampMassey<Bit> bm;
        assert(bm.order()==0 && bm.coefficients().empty());
        for(unsigned i=0;i<n;++i) {
            const auto l=bm.push((bits>>i)&1U);
            assert(l==bm.order() && bm.size()==i+1);
            auto c=bm.coefficients();
            assert(c.size()==l);
            for(unsigned k=l;k<=i;++k) {
                Bit x;
                for(unsigned j=0;j<l;++j) x=x+c[j]*Bit((bits>>(k-l+j))&1U);
                assert(x==Bit((bits>>k)&1U));
            }
            for(unsigned d=0;d<l;++d) for(unsigned mask=0;mask<(1U<<d);++mask) {
                bool fits=true;
                for(unsigned k=d;k<=i && fits;++k) {
                    const unsigned xs=(bits>>(k-d))&mask;
                    const bool expected=std::popcount(xs)%2;
                    fits=expected==bool((bits>>k)&1U);
                }
                assert(!fits);
            }
        }
    }
}

static void random_recurrences() {
    using M=ntt998::mint;
    std::mt19937 rng(620);
    for(int t=0;t<500;++t) {
        const std::size_t d=1+rng()%40;
        std::vector<M> c(d),a(d);
        for(auto& x:c) x=rng();
        for(auto& x:a) x=rng();
        if(t%4==0) c[0]=0;
        for(std::size_t i=d;i<4*d+1;++i) {
            M u;
            for(std::size_t j=0;j<d;++j) u=u+c[j]*a[i-d+j];
            a.push_back(u);
        }
        BerlekampMassey<M> bm;
        for(std::size_t i=0;i<2*d;++i) bm.push(a[i]);
        const auto guess=bm.coefficients();
        const auto k=guess.size();
        assert(k<=d);
        for(std::size_t i=k;i<a.size();++i) {
            M u;
            for(std::size_t j=0;j<k;++j) u=u+guess[j]*a[i-k+j];
            assert(u==a[i]);
        }
    }
    BerlekampMassey<M> late;
    for(int i=0;i<200;++i) late.push(0);
    assert(late.push(1)==201);
    late.push(0);
    assert(late.order()==201 && late.coefficients().back()==0);
    for(int i=0;i<200;++i) late.push(0);
    assert(late.order()==201 && late.coefficients().front()==0);
}

int main() {
    exhaustive();
    random_recurrences();
}
