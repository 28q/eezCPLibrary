#include "../fast/convolution/MultiMinPlus.hpp"
#include <cassert>
#include <iostream>

using namespace eez::fast;
using V = std::vector<long long>;
using F = std::vector<V>;
using M = MultiMinPlusMode;
constexpr auto X = multi_min_plus_inf;

static V reference(const F& f) {
    V a{0};
    for (const auto& b : f) {
        if (b.empty()) return {};
        V next(a.size()+b.size()-1, X);
        for (int k = 0; k < int(next.size()); ++k)
            for (int j = 0; j <= k && j < int(b.size()); ++j)
                if (k-j < int(a.size()) && a[k-j] != X && b[j] != X)
                    next[k] = std::min(next[k], a[k-j]+b[j]);
        a.swap(next);
    }
    return a;
}
static int checked;
static void check(const F& f) {
    V want = reference(f);
    for (auto m : {M::Naive, M::Auto, M::Deterministic, M::Randomized}) {
        auto got = multi_min_plus(f,m,checked+100);
        if (got != want) {
            std::cerr << "mismatch case " << checked << " mode " << int(m) << "\n";
            for (int i = 0; i < int(std::min(got.size(),want.size())); ++i)
                if (got[i]!=want[i]) { std::cerr << i << ' ' << got[i] << ' ' << want[i] << "\n"; break; }
            std::abort();
        }
    }
    ++checked;
}

int main() {
    check({}); check({{}}); check({{X}, {}, {1}}); check({{1,2},{X,X}});
    check({{X,-1,X,4,X},{X,X,2,X,1},{X,5,X}});
    check({{X-1,-X+1},{0}}); check({{X,7,X},{-8},{12}});
    check({{0,9,1},{X,0,X,-1,X,2},{2,1,1,4},{0,X,X,1}});
    for (auto f : {F{{X-2},{2}},F{{std::numeric_limits<long long>::min()}}}) {
        bool bad = false;
        try { (void)multi_min_plus(f); } catch (const std::overflow_error&) { bad = true; }
        assert(bad);
    }
    for (int mask=0; mask<19683; ++mask) {
        int t=mask;
        F f(3,V(3));
        for (auto& a:f) for (auto& x:a) {
            x = t%3 == 0 ? X : t%3-2;
            t/=3;
        }
        check(f);
    }
    std::mt19937 rng(39645);
    for (int n=32; n<=180; ++n) {
        V a(n);
        for (auto& x:a) x = rng()%3 ? int(rng()%20)-10 : X;
        auto got = multi_min_plus_detail::sliding_min(a);
        for (int i=0; i<=n-32; ++i)
            assert(got[i]==*std::min_element(a.begin()+i,a.begin()+i+32));
    }
    rng.seed(39645);
    for (int z=0; z<4000; ++z) {
        F f(1+rng()%15);
        for (auto& a : f) {
            int n = 1+rng()%19;
            a.resize(n,X);
            if (rng()%3 == 0) {
                int d = 1+rng()%5, step = -6, val = int(rng()%10);
                for (int i=rng()%n; i<n; i+=d) {
                    a[i]=val; step+=int(rng()%5); val+=step;
                }
            } else {
                for (auto& x:a) if (rng()%4) x=int(rng()%23)-11;
                a[rng()%n]=int(rng()%11)-5;
            }
        }
        check(f);
    }
    for (int z=0; z<70; ++z) {
        F f(74,V(13,X));
        for (int i=0; i<74; ++i) {
            int d=1+int(rng()%6), step=-6, v=int(rng()%10);
            for (int j=0; j<13; j+=d) {
                f[i][j]=v; step+=int(rng()%5); v+=step;
            }
            if (i<9) f[i][3]=int(rng()%20)-10;
        }
        check(f);
    }
    for (int b : {5,9,17,31,45}) {
        F f(2*b-4,V(b+1));
        for (int i=0; i<int(f.size()); ++i) {
            f[i][0]=0;
            for (int j=1; j<=b; ++j)
                f[i][j]=j==(i<b-3 ? b : b-2) ? i+1 : b*b*b;
        }
        check(f);
        for (auto& a:f) for (auto& x:a) if (x==b*b*b) x=X;
        check(f);
    }
    for (int z=0; z<12; ++z) {
        F f(100+z,V(9));
        for (auto& a:f) {
            for (auto& x:a) x=rng()%4 ? int(rng()%31)-15 : X;
            a[0]=0; a[8]=1;
        }
        check(f);
    }
    // Many ties and holes.
    for (int z=0; z<2; ++z) {
        F f(240,V(33));
        for (auto& a:f) {
            for (auto& x:a) x=z && rng()%3 ? X : int(rng()%11)-5;
            a[0]=0; a[32]=1; a[7]=4;
        }
        check(f);
    }
    // B=96, 384 factors: the randomized radius is strictly below B^2.
    // With costs [0,1,...,1,0], each nonmultiple only needs one interior term.
    {
        F f(384,V(97,1));
        for (auto& a:f) a.front()=a.back()=0;
        auto got=multi_min_plus(f,M::Randomized,731);
        assert(got.size()==384*96+1);
        for (int i=0; i<int(got.size()); ++i) assert(got[i]==int(i%96!=0));
    }
    // Explicit sparse traversal with a moving window and unreachable outputs.
    F sparse(130,V(7,X));
    for (auto& a:sparse) a[0]=0, a[6]=int(rng()%31);
    sparse[0][1]=2;
    check(sparse);
    std::cout << checked << " inputs passed in all four modes\n";
}
