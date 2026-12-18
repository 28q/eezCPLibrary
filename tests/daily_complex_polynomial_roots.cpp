#include "../daily/math/ComplexPolynomialRoots.hpp"
#include <cassert>
#include <random>

using namespace eez::daily;
using R=long double;
using C=std::complex<R>;
using V=std::vector<C>;

static V from_roots(const V& roots) {
    V p{1};
    for (const C r:roots) {
        V q(p.size()+1);
        for (std::size_t i=0;i<p.size();++i) {q[i]-=r*p[i];q[i+1]+=p[i];}
        p.swap(q);
    }
    return p;
}

static void compare(const V& want,const V& p,R tol=5e-9L) {
    const auto result=complex_polynomial_roots(p);
    assert(result.status==ComplexRootsStatus::converged&&result.roots.size()==want.size());
    assert(result.max_scaled_relative_residual<1e-10L);
    std::vector<bool> found(want.size());
    for (const auto z:result.roots) {
        std::size_t best=want.size();
        R e=std::numeric_limits<R>::infinity();
        for (std::size_t j=0;j<want.size();++j) if (!found[j]) {
            const R d=std::abs(z-want[j]);
            if (d<e) { e=d;best=j; }
        }
        assert(best<want.size()&&e<tol*std::max(1.L,std::abs(want[best])));
        found[best]=true;
    }
}

int main() {
    std::mt19937 rng(814498);
    for (int z=0;z<1200;++z) {
        const unsigned d=1+rng()%18;
        V want,nonzero;
        const auto phase=(rng()%1000)/1000.L;
        for (unsigned i=0;i<d;++i) {
            const auto theta=2*std::numbers::pi_v<R>*(i+phase+0.15L*(rng()%100)/100.L)/d;
            nonzero.push_back(std::polar(0.7L+(rng()%100)/130.L,theta));
        }
        want=nonzero;
        if (z%4==0) want.resize(want.size()+2);
        auto p=from_roots(want);
        const C scalar(1.3L,(static_cast<int>(rng()%13)-6)/3.L);
        for (auto& x:p) x*=scalar;
        if (z%7==0) p.resize(p.size()+2);
        compare(want,p);
    }
    for (const int exponent:{-240,240}) {
        const R scale=std::ldexp(1.L,exponent);
        const V want{C{scale,scale},C{-scale,2*scale},C{2*scale,-scale}};
        const auto p=from_roots(want);
        compare(want,p);
        if (exponent<0) {
            const auto got=complex_polynomial_roots(p).roots;
            for (const auto x:got) {
                R error=1e9L;
                for (const auto y:want) error=std::min(error,std::abs((x-y)/scale));
                assert(error<1e-9L);
            }
        }
    }
    V unit(65);
    unit.front()=-1;
    unit.back()=1;
    const auto r=complex_polynomial_roots(unit);
    assert(r.status==ComplexRootsStatus::converged&&r.roots.size()==64);
    for (const auto z:r.roots) assert(std::abs(std::pow(z,64)-C{1})<1e-8L);
    const auto repeated=complex_polynomial_roots(from_roots(V(5,C{1})));
    if (!repeated.roots.empty()) {
        assert(repeated.roots.size()==5);
        for (const auto x:repeated.roots) assert(std::abs(x-C{1})<0.01L);
    }
    const auto badly_scaled=complex_polynomial_roots(
        V{std::numeric_limits<R>::min(),std::numeric_limits<R>::max(),std::numeric_limits<R>::min()});
    assert(badly_scaled.status==ComplexRootsStatus::breakdown&&badly_scaled.roots.empty());
    const auto constant=complex_polynomial_roots(V{3,0});
    assert(constant.status==ComplexRootsStatus::converged&&constant.roots.empty());
    const auto limited=complex_polynomial_roots(V{-2,0,1},{0,1e-12L});
    assert(limited.status==ComplexRootsStatus::iteration_limit&&limited.iterations==0);
    try { (void)complex_polynomial_roots(V{0,0});assert(false); }
    catch (const std::invalid_argument&) {}
    try { (void)complex_polynomial_roots(V(258,1));assert(false); }
    catch (const std::length_error&) {}
}
