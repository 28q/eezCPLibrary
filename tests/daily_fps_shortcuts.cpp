#include "../daily/fps/FPS.hpp"
#include "../daily/fps/ModFPS.hpp"
#include <cassert>
#include <random>
using namespace eez::daily;
using ntt998::mint;
using ntt998::usize;
static int calls=0;
static std::vector<mint> track(std::span<const mint> a,std::span<const mint> b) {
    ++calls;
    return ntt998::convolution(a,b);
}
using P=FPS<mint,track>;
int main() {
    P x{0,1,0,0,0};
    assert(1/(1-x)==P({1,1,1,1,1}));
    assert((1+x).inv()==(1+x).inv(5));
    assert((1+x).pow("3")==P({1,3,3,1,0}));
    assert((1+x).log().exp()==1+x);
    auto r=(1+x).pow(2).sqrt();
    assert(r && r->pow(2)==(1+x).pow(2));
    P z;
    z+=1;
    z-=2;
    assert(z==P{-1});
    std::mt19937 rng(117);
    for (int t=0; t<110; ++t) {
        P a(300),b(352);
        for (auto& v:a) v=rng();
        a[0]=1;
        b[0]=7;
        int terms=t%3==0 ? 15 : 19;
        for (int j=0; j<terms; ++j) b[37+j*11]=rng();
        auto expected=ntt998::convolution(a,b);
        calls=0;
        assert(a*b==expected && b*a==expected);
        const usize n=t%2==0 ? 451 : 190;
        auto q=a.div(b,n);
        if (terms==15) assert(calls==0);
        auto recovered=ntt998::convolution(q,b);
        recovered.resize(n);
        assert(recovered==a.pre(n));
        auto inv=a.inv(n);
        recovered=ntt998::convolution(a,inv);
        recovered.resize(n);
        assert(recovered==P{1}.pre(n));
    }
    using C=ModFPS<12>;
    assert((1-C({0,1,0})).inv()==C({1,1,1}));
    try { (void)C{1}.div(C{6},3); assert(false); } catch (const std::domain_error&) {}
}
