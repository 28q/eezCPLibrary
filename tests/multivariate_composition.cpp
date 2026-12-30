#include "../fast/fps/MultivariateComposition.hpp"
#include <cassert>
#include <iostream>
#include <random>

using Plan = eez::fast::MultivariateCompositionPlan;
using F = Plan::mint;
using Vec = Plan::Vec;
using Shape = std::vector<int>;

// Independent oracle: reject products that overflow any digit.
Vec multiply(const Vec& a, const Vec& b, const Shape& shape) {
    int n = int(a.size());
    Vec c(n);
    for (int i = 0; i < n; ++i) for (int j = 0; j < n-i; ++j) {
        int x = i, y = j;
        bool ok = true;
        for (int d : shape) {
            if (x%d+y%d >= d) { ok = false; break; }
            x /= d;
            y /= d;
        }
        if (ok) c[i+j] += a[i]*b[j];
    }
    return c;
}

F dot(const Vec& a, const Vec& b) {
    assert(a.size() == b.size());
    F r = 0;
    for (std::size_t i = 0; i < a.size(); ++i) r += a[i]*b[i];
    return r;
}

std::mt19937 rng(20261230);
Vec random_vec(int n) {
    Vec a(n);
    for (auto& x : a) x = rng();
    return a;
}

void check(const Shape& shape, int m, int mode) {
    int n = 1;
    for (int d : shape) n *= d;
    Vec g = random_vec(n), f = random_vec(m), w = random_vec(n);
    if (mode == 0) g[0] = 0;
    if (mode == 1) std::fill(g.begin()+1,g.end(),F{});
    Plan plan(g,shape);
    Vec power(n), expected(n), p(m);
    power[0] = 1;
    for (int j = 0; j < m; ++j) {
        for (int i = 0; i < n; ++i) expected[i] += f[j]*power[i];
        p[j] = dot(w,power);
        power = multiply(power,g,shape);
    }
    assert(plan.compose(f) == expected);
    assert(plan.project(w,m) == p);
    assert(plan.compose({0,1}) == g);
    assert(plan.compose({}) == Vec(n));
    assert(plan.project(w,1) == Vec{w[0]});
    assert(plan.project(w,0).empty());
}

template<class Error, class Fn>
void rejects(Fn f) {
    try { f(); } catch (const Error&) { return; }
    assert(false);
}

int main() {
    using eez::fast::multivariate_compose;
    assert((multivariate_compose({1,2,3},{1,1,1,0},{2,2}) == Vec{6,8,8,6}));
    check({},67,2);
    check({1,1},0,0);
    check({3,1,5,2},90,2);
    check({9,7},42,0);
    check({2,2,2,2,2,2},24,2);
    check({70},83,2);
    for (int t = 0; t < 1000; ++t) {
        Shape s;
        int k = rng()%6, n = 1;
        for (int i = 0; i < k; ++i) {
            int d = 1+rng()%std::min(7,60/n);
            s.push_back(d);
            n *= d;
        }
        check(s,rng()%21,t%5);
    }
    for (Shape s : {Shape{1024}, Shape{32,32}, Shape{7,5,4,6}, Shape(10,2)}) {
        int n = 1;
        for (int d : s) n *= d;
        Vec f = random_vec(n+7), g = random_vec(n), w = random_vec(n);
        Plan plan(g,s);
        assert(dot(plan.compose(f),w) == dot(f,plan.project(w,f.size())));
    }
    // Full 3^10 box: [x^a] (1+sum x_i)^m = (m)_|a| / product(a_i!).
    {
        const int n = 59049, m = 65535;
        Vec g(n), f(m+1);
        g[0] = f[m] = 1;
        for (int i = 1; i < n; i *= 3) g[i] = 1;
        auto h = multivariate_compose(f,g,Shape(10,3));
        const F half = F(2).inv();
        for (int i = 0; i < n; ++i) {
            F expected = 1;
            int k = m;
            for (int x = i; x; x /= 3) {
                if (x%3 == 2) expected *= half;
                for (int j = 0; j < x%3; ++j) expected *= k--;
            }
            assert(h[i] == expected);
        }
    }
    rejects<std::invalid_argument>([]{ Plan({1},{0}); });
    rejects<std::invalid_argument>([]{ Plan({1},{-1}); });
    rejects<std::invalid_argument>([]{ Plan({1},{2}); });
    rejects<std::length_error>([]{ Plan({},{Plan::max_volume,2}); });
    rejects<std::invalid_argument>([]{ Plan({1},{}).project({},1); });
    rejects<std::length_error>([]{ Plan({1},{}).project({1},Plan::max_terms+1); });
    std::cout << "multivariate composition OK\n";
}
