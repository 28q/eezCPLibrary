#include "../fast/linear-algebra/HafnianMinors.hpp"
#include <bit>
#include <cassert>
#include <random>

struct Two {
    int v;
    explicit Two(int x) : v(x&1) {}
    friend bool operator==(Two a,Two b) = default;
    friend Two operator+(Two a,Two b) { return Two(a.v^b.v); }
    friend Two operator-(Two a,Two b) { return a+b; }
    friend Two operator*(Two a,Two b) { return Two(a.v&b.v); }
};

template<class T>
static T brute(const std::vector<std::vector<T>>& a,unsigned live) {
    if (!live) return T(1);
    const int v = std::countr_zero(live);
    live &= live-1;
    T ans(0);
    for (unsigned b = live; b; b &= b-1) {
        const int u = std::countr_zero(b);
        ans = ans+a[v][u]*brute(a,live^(1u<<u));
    }
    return ans;
}

template<class T>
static void run(const std::vector<std::vector<T>>& a) {
    const int n = int(a.size());
    const auto full = (1u<<n)-1;
    const auto r = eez::fast::hafnian_minors(a);
    assert(int(r.minors.size()) == n && r.value == brute(a,full) && r.value == eez::fast::hafnian(a));
    for (int i = 0; i < n; ++i) {
        assert(int(r.minors[i].size()) == n && r.minors[i][i] == T(0));
        T sum(0);
        for (int j = 0; j < n; ++j) if (i != j) {
            assert(r.minors[i][j] == brute(a,full^(1u<<i)^(1u<<j)));
            sum = sum+a[i][j]*r.minors[i][j];
        }
        assert(sum == r.value);
    }
}

template<class E,class F> static void rejects(F f) {
    try { f(); } catch (const E&) { return; }
    assert(false);
}

int main() {
    run(std::vector<std::vector<long long>>{});
    run(std::vector<std::vector<long long>>(2,std::vector<long long>(2)));
    // All simple unweighted labelled graphs on four vertices.
    for (int mask = 0; mask < 64; ++mask) {
        std::vector a(4,std::vector<long long>(4));
        int k = 0;
        for (int j = 1; j < 4; ++j) for (int i = 0; i < j; ++i)
            a[i][j] = a[j][i] = (mask>>k++)&1;
        run(a);
    }
    std::mt19937 r(507);
    for (int t = 0; t < 440; ++t) {
        int n = 2*int(r()%6);
        std::vector a(n,std::vector<long long>(n));
        std::vector b(n,std::vector<Two>(n,Two(0)));
        for (int j = 1; j < n; ++j) for (int i = 0; i < j; ++i) {
            const int w = int(r()%9)-4;
            a[i][j] = a[j][i] = w;
            b[i][j] = b[j][i] = Two(w);
        }
        run(a);
        run(b);
    }
    std::vector a(16,std::vector<long long>(16,1));
    for (int i = 0; i < 16; ++i) a[i][i] = 0;
    auto z = eez::fast::hafnian_minors(a);
    assert(z.value == 2027025 && z.minors[2][3] == 135135);
    rejects<std::invalid_argument>([]{eez::fast::hafnian(std::vector<std::vector<int>>{{0}});});
    rejects<std::invalid_argument>([]{eez::fast::hafnian_minors(std::vector<std::vector<int>>{{0,1},{0,0}});});
    rejects<std::invalid_argument>([]{eez::fast::hafnian(std::vector<std::vector<int>>{{0,0},{0,1}});});
    rejects<std::invalid_argument>([]{eez::fast::hafnian_minors(std::vector<std::vector<int>>{{0},{0,0}});});
    rejects<std::length_error>([]{eez::fast::hafnian(std::vector<std::vector<int>>(62));});
}
