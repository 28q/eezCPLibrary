#include "../fast/convolution/SetPartitions.hpp"
#include <cassert>
#include <random>

namespace sp = eez::fast::set_partitions;
template<int M> struct R {
    int x;
    R(int v = 0) : x((v%M+M)%M) {}
    R& operator+=(R b) { x = (x+b.x)%M; return *this; }
    R& operator-=(R b) { x = (x-b.x+M)%M; return *this; }
    friend R operator*(R a,R b) { return a.x*b.x; }
    friend bool operator==(R,R) = default;
};

template<class T> static void test(std::mt19937& rng,int n) {
    using V = std::vector<T>;
    int count = 1<<n;
    V f(count),w(count),c(n+1);
    for (int s = 1; s < count; ++s) f[s] = int(rng()%120)-60;
    for (auto& x : w) x = int(rng()%120)-60;
    for (auto& x : c) x = int(rng()%120)-60;
    V ans(count),projection(n+1);
    std::vector<V> partitions(count,V(n+1));
    partitions[0][0] = 1;
    for (int s = 1; s < count; ++s) {
        int bit = s&-s, rest = s^bit;
        for (int z = rest;; z = (z-1)&rest) {
            for (int k = 1; k <= n; ++k)
                partitions[s][k] += f[z|bit]*partitions[rest^z][k-1];
            if (!z) break;
        }
    }
    for (int s = 0; s < count; ++s)
        for (int k = 0; k <= n; ++k) {
            ans[s] += c[k]*partitions[s][k];
            projection[k] += w[s]*partitions[s][k];
        }
    assert(sp::transform(f,c) == ans && sp::project(f,w) == projection);
    V e = sp::exp(f);
    assert(sp::log(e) == f && e == sp::transform(f,V(n+1,1)));
    f[0] = int(rng()%120)-60;
    V coeff(int(rng()%14)),actual(count);
    for (auto& x : coeff) x = int(rng()%120)-60;
    V p(count);p[0] = 1;
    auto powers = sp::power_projection(f,w,int(coeff.size()));
    for (std::size_t j = 0; j < coeff.size(); ++j) {
        T oracle(0);
        for (int s = 0; s < count; ++s) {
            actual[s] += coeff[j]*p[s];
            oracle += w[s]*p[s];
        }
        assert(oracle == powers[j]);
        V q(count);
        for (int s = 0; s < count; ++s)
            for (int t = s;; t = (t-1)&s) {
                q[s] += p[t]*f[s^t];
                if (!t) break;
            }
        p.swap(q);
    }
    assert(actual == sp::compose(f,coeff));
}

template<class F> static void rejects(F f) {
    try { f(); } catch (const std::invalid_argument&) { return; }
    assert(false);
}
int main() {
    std::mt19937 rng(33035);
    for (int i = 0; i < 300; ++i) {test<R<2>>(rng,i%7);test<R<12>>(rng,i%8);}
    for (int i = 0; i < 4; ++i) test<R<101>>(rng,10);
    using V = std::vector<R<12>>;
    rejects([]{sp::exp(V{});});
    rejects([]{sp::exp(V{0,0,0});});
    rejects([]{sp::exp(V{1});});
    rejects([]{sp::log(V{2});});
    rejects([]{sp::transform(V{0,1},V{5});});
    rejects([]{sp::project(V{1},V{0});});
    rejects([]{sp::project(V{0,0},V{0});});
    rejects([]{sp::power_projection(V{0},V{1},-1);});
    assert(sp::power_projection(V{7},V{1},0).empty());
}
