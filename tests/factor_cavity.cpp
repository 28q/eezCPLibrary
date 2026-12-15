#include "../fast/dp/FactorCavity.hpp"
#include <algorithm>
#include <cassert>
#include <functional>
#include <numeric>
#include <random>
#include <vector>

using namespace eez::fast::factor;
struct Mod {
    using value_type = int;
    int zero() const { return 0; }
    int one() const { return 1; }
    int add(int a,int b) const { return (a+b)%7; }
    int mul(int a,int b) const { return a*b%7; }
};

template<class Ops> static void check(const std::vector<int>& dims,
    const std::vector<Factor<typename Ops::value_type>>& f,const std::vector<int>& p, Ops ops) {
    using T = typename Ops::value_type;
    const auto a = evaluate(dims,f,p,ops);
    T z = ops.zero();
    std::vector<std::vector<T>> m,c;
    for (int d : dims) m.emplace_back(d,ops.zero());
    for (const auto& g : f) c.emplace_back(g.values.size(),ops.zero());
    auto count = std::accumulate(dims.begin(),dims.end(),1,std::multiplies<int>{});
    for (int mask = 0; mask < count; ++mask) {
        auto code = mask;
        std::vector<int> x(dims.size());
        for (std::size_t i = 0; i < dims.size(); ++i) {
            x[i] = code%dims[i];
            code /= dims[i];
        }
        std::vector<std::size_t> index;
        for (const auto& g : f) {
            std::size_t id = 0;
            for (int v : g.scope) id = id*dims[v]+x[v];
            index.push_back(id);
        }
        for (std::size_t omit = 0; omit <= f.size(); ++omit) {
            T s = ops.one();
            for (std::size_t j = 0; j < f.size(); ++j)
                if (omit != j) s = ops.mul(s,f[j].values[index[j]]);
            if (omit < f.size()) {
                auto& q = c[omit][index[omit]];
                q = ops.add(q,s);
            } else {
                z = ops.add(z,s);
                for (std::size_t j = 0; j < dims.size(); ++j) m[j][x[j]] = ops.add(m[j][x[j]],s);
            }
        }
    }
    assert(z == a.total && m == a.marginal && c == a.context);
}

template<class Error,class F> static void rejects(F f) {
    try { f(); } catch (const Error&) { return; }
    assert(false);
}

int main() {
    Mod mod;
    check({},std::vector<Factor<int>>{}, {},mod);
    check({3,2,1},std::vector<Factor<int>>{{{}, {0}}, {{},{6}}, {{1,0},{1,2,3,4,5,6}}}, {2,0,1},mod);
    std::mt19937 rng(30963);
    for (int t = 0; t < 1900; ++t) {
        const int n = int(rng()%7), m = int(rng()%10);
        std::vector<int> a(n),p(n);
        for (int& x : a) x = 1+int(rng()%3);
        std::iota(p.begin(),p.end(),0);
        std::shuffle(p.begin(),p.end(),rng);
        std::vector<Factor<int>> f(m);
        for (auto& g : f) {
            int count = 1;
            for (int v = 0; v < n; ++v) if (rng()%3 == 0) {
                g.scope.push_back(v);
                count *= a[v];
            }
            std::shuffle(g.scope.begin(),g.scope.end(),rng);
            g.values.resize(count);
            for (int& x : g.values) x = int(rng()%7);
        }
        check(a,f,p,mod);
        if (!f.empty()) {
            const auto a0 = evaluate(a,f,p,mod);
            const auto i = rng()%f.size();
            int expected = 0;
            for (std::size_t j = 0; j < f[i].values.size(); ++j) {
                f[i].values[j] = int(rng()%7);
                expected = mod.add(expected,mod.mul(f[i].values[j],a0.context[i][j]));
            }
            assert(evaluate(a,f,p,mod).total == expected);
        }
    }
    struct MinPlus {
        using value_type = long long;
        static long long zero() { return 1000000; }
        static long long one() { return 0; }
        static long long add(long long a,long long b) { return std::min(a,b); }
        static long long mul(long long a,long long b) { return a == zero() || b == zero() ? zero() : a+b; }
    };
    check({2,3,2},std::vector<Factor<long long>>{{{0,2},{5,MinPlus::zero(),-2,6}},{{1},{4,-5,7}}},
        {2,1,0},MinPlus{});
    assert(evaluate({}, {}, {}, mod,0).total == 1);
    rejects<std::invalid_argument>([&]{evaluate({0}, {}, {0},mod);});
    rejects<std::invalid_argument>([&]{evaluate({2,2}, {}, {0,0},mod);});
    rejects<std::invalid_argument>([&]{evaluate({2}, {{{0,0},{1,2,3,4}}}, {0},mod);});
    rejects<std::invalid_argument>([&]{evaluate({2}, {{{0},{1}}}, {0},mod);});
    rejects<std::out_of_range>([&]{evaluate({2}, {{{1},{1,2}}}, {0},mod);});
    rejects<std::length_error>([&]{evaluate({2,2}, {}, {0,1},mod,3);});
    rejects<std::length_error>([&]{evaluate({}, {{{},{1}},{{},{2}}}, {},mod,1);});
    rejects<std::length_error>([&]{evaluate({3,3,3}, {{{0,1},std::vector<int>(9,1)},{{0,2},std::vector<int>(9,1)}}, {0,1,2},mod,20);});
    const int n = 50000;
    std::vector<int> dims(n,2),p(n);
    std::iota(p.begin(),p.end(),0);
    std::vector<Factor<int>> f;
    for (int i = 1; i < n; ++i) f.push_back({{i-1,i},{1,0,0,1}});
    auto a = evaluate(dims,f,p,mod);
    assert(a.total == 2 && a.marginal[n-1] == std::vector<int>({1,1}));
    assert(a.context[n/2] == std::vector<int>({1,1,1,1}));
}
