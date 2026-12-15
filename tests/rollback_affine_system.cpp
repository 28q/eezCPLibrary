#include "../daily/math/rollback_affine_system.hpp"
#include <cassert>
#include <random>

template<int P>
struct F {
    int x;
    F(int v) : x((v % P + P) % P) {}
    F& operator-=(F b) { return *this = x - b.x; }
    F& operator*=(F b) { return *this = x * b.x; }
    friend F operator-(F a, F b) { return a -= b; }
    friend F operator*(F a, F b) { return a *= b; }
    friend bool operator==(F, F) = default;
    F inv() const { assert(x); return x; }
};

template<int P>
void run() {
    using V = std::vector<F<P>>;
    using Sys = eez::daily::RollbackAffineSystem<F<P>>;
    std::mt19937 rng(20261130 + P);
    for (int d = 0; d <= 5; ++d) {
        std::vector<V> all(1, V{});
        for (int i = 0; i < d; ++i) {
            std::vector<V> next;
            for (auto x : all) for (int v = 0; v < P; ++v) {
                x.emplace_back(v);
                next.push_back(x);
                x.pop_back();
            }
            all.swap(next);
        }
        auto dot = [](const V& x, const V& y) {
            int sum = 0;
            for (std::size_t i = 0; i < x.size(); ++i) sum += x[i].x * y[i].x;
            return F<P>(sum);
        };
        Sys s(d);
        std::vector<std::pair<V, F<P>>> rows;
        auto verify = [&](bool all_forms) {
            std::vector<V> sol;
            int homogeneous = 0;
            for (const auto& x : all) {
                bool matches = true, kernel = true;
                for (const auto& [a, b] : rows) {
                    const auto y = dot(a, x);
                    matches &= y == b;
                    kernel &= y == F<P>(0);
                }
                if (matches) sol.push_back(x);
                homogeneous += kernel;
            }
            int rank = d;
            while (homogeneous > 1) {
                assert(homogeneous % P == 0);
                homogeneous /= P;
                --rank;
            }
            assert(s.rank() == rank);
            assert(s.consistent() == !sol.empty());
            auto got = s.solution();
            assert(got.has_value() == !sol.empty());
            if (got) {
                for (const auto& [a, b] : rows) assert(dot(a, *got) == b);
                auto check = [&](const V& form) {
                    const auto value = dot(form, sol[0]);
                    const auto actual = s.forced(form);
                    for (const auto& x : sol) if (dot(form, x) != value) {
                        assert(!actual);
                        return;
                    }
                    assert(actual && *actual == value);
                };
                if (all_forms) for (const auto& form : all) check(form);
                else for (int i = 0; i < 10; ++i) check(all[rng() % all.size()]);
            } else {
                try { s.forced(all[0]); assert(false); }
                catch (const std::logic_error&) {}
            }
        };
        verify(true);
        const auto start = s.snapshot();
        s.add(V(d, 0), 1);
        const auto once = s.snapshot();
        s.add(V(d, 0), 1);
        rows = {{V(d, 0), 1}, {V(d, 0), 1}};
        verify(true);
        s.rollback(once);
        rows.pop_back();
        verify(true);
        s.rollback(start);
        rows.clear();
        verify(true);
        for (int t = 0; t < 400; ++t) {
            if (!rows.empty() && (rows.size() > 12 || rng() % 3 == 0)) {
                const auto k = rng() % (rows.size() + 1);
                s.rollback(k);
                rows.erase(rows.begin() + k, rows.end());
            } else {
                const auto& a = all[rng() % all.size()];
                const F<P> b = int(rng() % P);
                s.add(a, b);
                rows.emplace_back(a, b);
            }
            assert(s.snapshot() == rows.size());
            verify(t % 17 == 0);
        }
        try { s.rollback(s.snapshot() + 1); assert(false); }
        catch (const std::invalid_argument&) {}
        try { s.add(V(d + 1, 0), 0); assert(false); }
        catch (const std::invalid_argument&) {}
        try { s.forced(V(d + 1, 0)); assert(false); }
        catch (const std::invalid_argument&) {}
    }
}

int main() {
    run<2>();
    run<3>();
}
