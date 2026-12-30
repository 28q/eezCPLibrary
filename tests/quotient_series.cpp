#ifdef EEZ_TEST_AVX2
#include "../fast/math/QuotientSeriesAvx2.hpp"
using Series = eez::fast::QuotientSeriesAvx2;
using F = eez::ntt998::mint;
#else
#include "../fast/math/QuotientSeries.hpp"
using Series = eez::fast::QuotientSeries998;
using F = eez::daily::ntt998::mint;
#endif
#include <cassert>
#include <iostream>
#include <limits>
#include <random>

using namespace eez::fast;
using V = std::vector<F>;

template<class T>
struct Naive {
    using W = std::vector<T>;
    W operator()(const W& x,const W& y) const {
        W z(x.size()+y.size()-1,T(0));
        for (int i = 0; i < int(x.size()); ++i)
            for (int j = 0; j < int(y.size()); ++j) z[i+j] = z[i+j]+x[i]*y[j];
        return z;
    }
};

struct Matrix {
    F a,b,c,d;
    Matrix(int t) : a(t), b(0), c(0), d(t) {}
    Matrix(F w,F x,F y,F z) : a(w), b(x), c(y), d(z) {}
    Matrix operator+(Matrix y) const { return {a+y.a,b+y.b,c+y.c,d+y.d}; }
    Matrix operator-(Matrix y) const { return {a-y.a,b-y.b,c-y.c,d-y.d}; }
    Matrix operator*(Matrix y) const {
        return {a*y.a+b*y.c,a*y.b+b*y.d,c*y.a+d*y.c,c*y.b+d*y.d};
    }
    bool operator==(const Matrix&) const = default;
};

void matrices(std::mt19937& rng) {
    for (int n : {1,2,7,24,25,63,64,65,1000,7777}) {
        QuotientAlgebra<Matrix> ref(n);
        QuotientSeries<Matrix,Naive<Matrix>> q(n,{},64);
        auto f = q.zero(), g = q.zero();
        for (auto* v : {&f,&g}) for (auto& x : *v) x = Matrix(rng(),rng(),rng(),rng());
        f[0] = Matrix(1,2,0,1);
        Matrix inv(1,-2,0,1);
        auto l = ref.product(f,g), r = ref.product(g,f);
        assert(l == q.product(f,g) && r == q.product(g,f));
        assert(q.solve_left(f,l,inv) == g && q.solve_right(f,r,inv) == g);
        assert(q.inverse(f,inv) == ref.inverse(f,inv));
        auto x = f;
        x[0] = Matrix(0);
        auto y = q.compose(g,x), z = q.zero();
        for (auto it = g.rbegin(); it != g.rend(); ++it) {
            z = ref.product(z,x);
            for (auto& a : z) a = a+*it;
        }
        assert(y == z);
    }
}

void compare(std::uint64_t n,std::mt19937& rng,int limit = 1<<23) {
    QuotientAlgebra<F> ref(n);
    Series q(n,{},limit);
    V a = q.zero(), b = a;
    for (auto* v : {&a,&b}) for (F& x : *v) x = rng();
    if (a[0] == F(0)) a[0] = 7;
    V c = ref.product(a,b);
    assert(q.product(a,b) == c);
    assert(q.square(a) == ref.product(a,a));
    assert(q.solve_left(a,c) == b);
    assert(q.solve_right(a,c) == b);
    assert(q.inverse(a) == ref.inverse(a,a[0].inv()));
}

template<class Q>
void fps(const Q& q,std::mt19937& rng) {
    auto add = [](V a,const V& b) {
        for (int i = 0; i < int(a.size()); ++i) a[i] += b[i];
        return a;
    };
    V f = q.zero();
    for (F& x : f) x = rng();
    f[0] = 0;
    auto g = add(q.one(),f);
    assert(q.exp(q.log(g)) == g && q.log(q.exp(f)) == f);
    assert(q.square(q.sqrt(g)) == g && q.pow(q.root(g,3),3) == g);
    assert(q.pow_unit(g,13) == q.pow(g,13));
    assert(q.pow(f,0) == q.one() && q.pow(f,q.degree()+1) == q.zero());
    assert(q.pow(g,-3) == q.inverse(q.pow(g,3)));
    assert(q.pow(q.one(),std::numeric_limits<long long>::min()) == q.one());
    assert(add(q.square(q.sin(f)),q.square(q.cos(f))) == q.one());
    assert(q.compose({},f) == q.zero());
    V c(q.degree()+6), y = q.zero();
    for (F& t : c) t = rng();
    for (auto it = c.rbegin(); it != c.rend(); ++it) {
        y = q.product(y,f);
        for (F& v : y) v += *it;
    }
    assert(q.compose(c,f) == y);
    g[0] = 3;
    for (auto& x : {g,f}) {
        V sum = q.zero(), p = q.one();
        for (int k = 0; k <= 18; ++k) {
            assert(q.geometric_sum(x,k) == sum);
            assert(q.pow(x,k) == p);
            sum = add(sum,p);
            p = q.product(p,x);
        }
    }
}

int main() {
    std::mt19937 rng(46819);
    for (int n = 1; n <= 1000; ++n) compare(n,rng);
    for (int i = 0; i < 100; ++i) compare(1+rng()%50000,rng);
    for (int m : {32,64,100,255,512,1000}) {
        for (int u : {m*m,m*(m+1)}) for (int n : {u-1,u,u+1}) compare(n,rng);
    }
    compare(1000003,rng,512);
    compare(100000000,rng);
    matrices(rng);
    for (int n : {1,2,9,23,64,100,1000,2026}) {
        fps(Series(n),rng);
        fps(QuotientSeries<F>(n),rng);
    }
    Series q(123);
    auto fails = [](auto f) {
        try { f(); assert(false); } catch (const std::invalid_argument&) {}
    };
    fails([&]{ q.product(q.one(),{}); });
    fails([&]{ q.log(q.zero()); });
    fails([&]{ q.exp(q.one()); });
    fails([&]{ q.compose({},q.one()); });
    fails([&]{ q.inverse(q.one(),2); });
    fails([&]{ q.inverse({}); });
    fails([&]{ q.pow({},0); });
    fails([&]{ Series bad(5,{},32); });
    try { q.inverse(q.zero()); assert(false); } catch (const std::domain_error&) {}
    std::cout << "quotient series passed\n";
}
