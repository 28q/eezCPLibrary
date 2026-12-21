#include "../daily/math/PolynomialExtensionField.hpp"
#include "../daily/math/ModInt.hpp"
#include "../daily/math/Rational64.hpp"
#include <algorithm>
#include <cassert>
#include <cstdint>
#include <random>
#include <stdexcept>
#include <vector>

using eez::daily::ModInt;
using eez::daily::PolynomialExtensionField;
using eez::daily::Rational64;

template<int p>
std::vector<ModInt<p>> digits(int code, int d) {
    std::vector<ModInt<p>> a(d);
    for (auto& x : a) { x = code%p; code /= p; }
    return a;
}

// Independent arithmetic: a companion map shifts by X; Horner combines these
// shifts. No polynomial long division, field exponentiation, or Euclidean gcd.
template<class F>
std::vector<F> companion(std::vector<F> a, const std::vector<F>& f) {
    const F top = a.back();
    for (std::size_t i = a.size()-1; i > 0; --i) a[i] = a[i-1] - top*f[i];
    a[0] = F(0) - top*f[0];
    return a;
}

template<class F>
std::vector<F> ref_mul(const std::vector<F>& a, const std::vector<F>& b, const std::vector<F>& f) {
    std::vector<F> r(a.size(), F(0));
    for (auto it = b.rbegin(); it != b.rend(); ++it) {
        r = companion(r,f);
        for (std::size_t i = 0; i < a.size(); ++i) r[i] += *it * a[i];
    }
    return r;
}

template<int p>
void exhaustive(int max_d) {
    using F = ModInt<p>;
    for (int d=1, q=1; d<=max_d; ++d) {
        q *= p;
        for (int code=0; code<q; ++code) {
            auto f = digits<p>(code,d);
            f.emplace_back(1);
            const PolynomialExtensionField<F> K(f);
            assert(K.modulus() == f && K.degree() == static_cast<std::size_t>(d));
            assert(K.generator() == companion(K.one(),f));
            assert(K.reduce(f) == K.zero());
            for (int i=0; i<q; ++i) {
                auto a=digits<p>(i,d);
                std::optional<decltype(a)> brute_inv;
                for (int j=0; j<q; ++j) {
                    auto b=digits<p>(j,d);
                    const auto prod = ref_mul(a,b,f);
                    assert(K.mul(a,b) == prod);
                    if (prod == K.one()) { assert(!brute_inv); brute_inv = b; }
                    const auto sum = K.add(a,b);
                    for (int k=0; k<d; ++k) assert(sum[k] == a[k]+b[k]);
                    assert(K.sub(sum,a)==b);
                }
                assert(K.try_inverse(a) == brute_inv);
                if (brute_inv) assert(K.try_divide(K.one(),a) == brute_inv);
                else assert(!K.try_divide(K.zero(),a));  // No division by nonunits.
                assert(K.add(a,K.neg(a))==K.zero());
                auto iter = K.one();
                for (unsigned n=0;n<8;++n) {
                    assert(K.pow(a,n)==iter);
                    iter=ref_mul(iter,a,f);
                }
                assert(K.evaluate(f,a).size()==static_cast<std::size_t>(d));
            }
        }
    }
}

template<class G>
void invalid(G action) {
    try { action(); } catch (const std::invalid_argument&) { return; }
    assert(false);
}

int main() {
    exhaustive<2>(4); exhaustive<3>(3); exhaustive<5>(2);
    using F = ModInt<101>;
    using E = PolynomialExtensionField<F>;
    invalid([]{ (void)E({}); });
    invalid([]{ (void)E({1}); });
    invalid([]{ (void)E({1,0}); });
    invalid([]{ (void)E({0,2}); });

    std::mt19937 gen(18063);
    for (int d : {1,2,8,31,67}) {
        E::Element f(d+1);
        for (auto& t : f) t=F(gen());
        f.back()=1;
        E K(f);
        assert(K.evaluate(f,K.generator())==K.zero());
        assert(K.evaluate({},K.generator())==K.zero());
        assert(K.reduce({})==K.zero());
        for (int rep=0;rep<16;++rep) {
            E::Element a(d),b(d*3);
            for (auto& t:a) t=F(gen());
            for (auto& t:b) t=F(gen());
            auto red=K.zero();
            for (auto it=b.rbegin();it!=b.rend();++it) { red=companion(red,f); red[0]+=*it; }
            assert(K.reduce(b)==red);
            auto eval=K.zero();
            for (auto it=b.rbegin();it!=b.rend();++it) { eval=ref_mul(eval,a,f); eval[0]+=*it; }
            assert(K.evaluate(b,a)==eval);
            const auto inv=K.try_inverse(a);
            if (inv) { assert(ref_mul(*inv,a,f)==K.one()); assert(K.try_divide(red,a)==K.mul(red,*inv)); }
        }
        const auto x=K.generator();
        invalid([&]{ (void)K.add({},x); }); invalid([&]{ (void)K.sub(x,{}); });
        invalid([&]{ (void)K.mul(x,{}); }); invalid([&]{ (void)K.neg({}); });
        invalid([&]{ (void)K.pow({},0); }); invalid([&]{ (void)K.try_inverse({}); });
        invalid([&]{ (void)K.try_divide({},K.zero()); }); invalid([&]{ (void)K.try_divide(x,{}); });
        invalid([&]{ (void)K.evaluate({},{}); });
    }
    PolynomialExtensionField<Rational64> Q({-2,0,1});
    const auto r=Q.try_inverse({1,1});
    assert(r && *r==std::vector<Rational64>({-1,1}));
    assert(Q.evaluate({-2,0,1},Q.generator())==Q.zero());

    // Degree-one field and the characteristic-two square-zero algebra.
    PolynomialExtensionField<F> linear({-9,1});
    assert(linear.generator()==linear.constant(9));
    assert(linear.pow(linear.one(),UINT64_MAX)==linear.one());
    PolynomialExtensionField<ModInt<2>> local({1,0,1});
    assert(!local.try_inverse({1,1}) && local.mul({1,1},{1,1})==local.zero());
}
