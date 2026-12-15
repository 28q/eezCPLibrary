#include "../daily/linear-algebra/AlternatingForm.hpp"
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <iostream>
#include <limits>
#include <random>
#include <stdexcept>
#include <vector>

using eez::daily::reduce_alternating_form;

template<int P>
struct F {
    int x;
    explicit F(int v) : x((v % P + P) % P) {}
    friend F operator+(F a, F b) { return F(a.x + b.x); }
    friend F operator-(F a, F b) { return F(a.x - b.x); }
    friend F operator*(F a, F b) { return F(a.x * b.x); }
    friend bool operator==(F, F) = default;
    F inv() const {
        for (int j = 1; j < P; ++j) if (x * j % P == 1) return F(j);
        throw std::domain_error("not a nonzero field element");
    }
};

template<class M>
static std::size_t gaussian(std::size_t n, std::vector<M> a) {
    std::size_t rank = 0;
    for (std::size_t k = 0; k < n; ++k) {
        std::size_t j = rank;
        while (j < n && a[j*n+k] == M(0)) ++j;
        if (j == n) continue;
        for (std::size_t x = k; x < n; ++x) std::swap(a[j*n+x], a[rank*n+x]);
        const M inv = a[rank*n+k].inv();
        for (std::size_t i = rank + 1; i < n; ++i) {
            const M f = a[i*n+k]*inv;
            for (std::size_t x = k; x < n; ++x) a[i*n+x] = a[i*n+x] - f*a[rank*n+x];
        }
        ++rank;
    }
    return rank;
}

template<class M>
static M expand(std::size_t n, const std::vector<M>& a) {
    if (n % 2) return M(0);
    const auto f = [&](const auto& self, const std::vector<std::size_t>& left) -> M {
        if (left.empty()) return M(1);
        M result(0);
        for (std::size_t j = 1; j < left.size(); ++j) {
            if (a[left[0]*n+left[j]] == M(0)) continue;
            std::vector<std::size_t> next;
            for (std::size_t i = 1; i < left.size(); ++i) if (i != j) next.push_back(left[i]);
            const M c = a[left[0]*n+left[j]]*self(self, next);
            result = j % 2 ? result + c : result - c;
        }
        return result;
    };
    std::vector<std::size_t> indices(n);
    for (std::size_t i = 0; i < n; ++i) indices[i] = i;
    return f(f, indices);
}

static std::size_t cases, congruence;
template<int P>
static void test(std::mt19937& rng) {
    using M = F<P>;
    for (int t = 0; t < 1200; ++t) {
        const std::size_t n = rng() % 11;
        std::vector<M> a(n*n, M(0));
        for (std::size_t i = 0; i < n; ++i)
            for (std::size_t j = i+1; j < n; ++j) {
                if (t % 4 == 0 && (rng() % 2 || i == 0 || j == n - 1)) continue;
                a[i*n+j] = M(rng() % P);
                a[j*n+i] = M(0) - a[i*n+j];
            }
        int calls = 0;
        const auto got = reduce_alternating_form<M>(n, a, M(0), M(1),
            [&](M x) { ++calls; return x.inv(); }, true);
        assert(got.basis && got.basis->size() == n*n);
        assert(got.rank() == gaussian(n, a) && static_cast<std::size_t>(calls) == got.pivots.size());
        assert(got.pfaffian == expand(n, a));
        const auto& q = *got.basis;
        assert(gaussian(n, q) == n);
        std::vector<M> aq(n*n, M(0));
        for (std::size_t i = 0; i < n; ++i)
            for (std::size_t j = 0; j < n; ++j)
                for (std::size_t k = 0; k < n; ++k) aq[i*n+j] = aq[i*n+j] + a[i*n+k]*q[k*n+j];
        for (std::size_t i = 0; i < n; ++i)
            for (std::size_t j = 0; j < n; ++j) {
                M val(0), expected(0);
                for (std::size_t k = 0; k < n; ++k) val = val + q[k*n+i]*aq[k*n+j];
                if (i < got.rank() && (i ^ 1U) == j)
                    expected = i % 2 ? M(0) - got.pivots[i/2] : got.pivots[i/2];
                assert(val == expected);
                if (j >= got.rank()) assert(aq[i*n+j] == M(0));
                ++congruence;
            }
        if (t % 5 == 0) {
            const auto light = reduce_alternating_form<M>(n, a, M(0), M(1), [](M x) { return x.inv(); });
            assert(!light.basis && light.pivots == got.pivots && light.pfaffian == got.pfaffian);
        }
        ++cases;
    }
}

int main() {
    std::mt19937 rng(180331);
    test<2>(rng); test<3>(rng); test<5>(rng); test<101>(rng);
    using M = F<2>;
    const auto inv = [](M x) { return x.inv(); };
    for (const auto& a : {std::vector<M>{M(1), M(0), M(0), M(0)}, std::vector<M>{M(0), M(1), M(0), M(0)},
                         std::vector<M>{M(0), M(0)}}) {
        bool bad = false;
        try { (void)reduce_alternating_form<M>(2, a, M(0), M(1), inv); }
        catch (const std::invalid_argument&) { bad = true; }
        assert(bad);
    }
    bool bad = false;
    try { (void)reduce_alternating_form<M>(std::numeric_limits<std::size_t>::max(), {}, M(0), M(1), inv); }
    catch (const std::invalid_argument&) { bad = true; }
    assert(bad);
    std::cout << cases << " rank/Pfaffian forms and " << congruence << " congruence entries\n";
}
