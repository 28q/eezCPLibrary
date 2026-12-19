#include "../daily/fps/RationalHadamard.hpp"
#include "../daily/fps/BivariateRational.hpp"
#include <cassert>
#include <random>

using namespace eez::daily::fps998;
using P=Series;
using B=BivariatePolynomial;
static std::mt19937 rng(128961);
static P random_poly(usize n) {
    P p(n);
    for (auto& x:p) x=rng()%19;
    return p;
}
static P naive(const Fraction& f,usize n) {
    const auto& [p,q]=f;
    P r(n);
    auto inv=q[0].inv();
    for (usize t=0; t<n; ++t) {
        mint u=p.coeff(t);
        for (usize i=1; i<=t && i<q.size(); ++i) u-=q[i]*r[t-i];
        r[t]=u*inv;
    }
    return r;
}
static void rational_operations() {
    for (int it=0; it<140; ++it) {
        Fraction f{random_poly(rng()%21),random_poly(1+rng()%11)};
        Fraction g{random_poly(rng()%27),random_poly(1+rng()%12)};
        f.second[0]=rng()%13+1;
        g.second[0]=rng()%13+1;
        const usize n=390;
        auto a=naive(f,n),b=naive(g,n);
        auto c=naive(rational_hadamard(f,g),n);
        auto e=naive(rational_euler(f),n);
        auto s=naive(rational_prefix(f),n);
        mint sum=0;
        for (usize k=0; k<n; ++k) {
            assert(c[k]==a[k]*b[k]);
            assert(e[k]==a[k]*k);
            sum+=a[k];
            assert(s[k]==sum);
        }
        assert(naive(rational_difference(rational_prefix(f)),n)==a);
    }
    Fraction fib{ {0,1}, {1,-1,-1} };
    auto [p,q]=rational_hadamard(fib,fib);
    auto k=~std::uint64_t(0);
    auto a=fib.first.nth(fib.second,k);
    assert(p.nth(q,k)==a*a);
    try { rational_hadamard(fib,Fraction{ {1},{0,1} }); assert(false); }
    catch (const std::invalid_argument&) {}
}

static void bivariate() {
    for (int it=0; it<42; ++it) {
        B p(rng()%7),q(1+rng()%6);
        for (auto& r:p) r=random_poly(rng()%8);
        for (auto& r:q) r=random_poly(rng()%6);
        q[0].resize(5);
        q[0][0]=rng()%9+1;
        const usize h=35,w=22;
        B a(h,P(w));
        for (usize i=0; i<h; ++i) {
            for (usize j=0; j<w; ++j) {
                mint v=i<p.size() ? p[i].coeff(j) : 0;
                for (usize u=0; u<=i && u<q.size(); ++u)
                    for (usize t=0; t<=j && t<q[u].size(); ++t)
                        if (u+t) v-=q[u][t]*a[i-u][j-t];
                a[i][j]=v*q[0][0].inv();
            }
            if (i<3 || i%7==0) assert(rational_slice(p,q,i,w)==a[i]);
        }
    }
    // [x^i y^j] (1-x-y)^(-1) = binom(i+j,j), even when i+j exceeds uint64.
    const std::uint64_t k=~std::uint64_t(0);
    B p{ {1} },q{ {1,-1},{-1} };
    auto r=rational_slice(p,q,k,70);
    mint c=1;
    for (usize j=0; j<r.size(); ++j) {
        if (j) c*= (mint(k)+j)*mint(j).inv();
        assert(c==r[j]);
    }
    assert(bivariate_coefficient(p,q,5,3)==56);
    assert(rational_slice({},q,4,3)==P(3));
    assert(rational_slice(p,q,4,0).empty());
    try { rational_slice(p,B{ {0,1} },0,1); assert(false); }
    catch (const std::invalid_argument&) {}
}
int main() {
    rational_operations();
    bivariate();
}
