#include "../daily/math/SummatoryDeconvolution.hpp"

#include <array>
#include <cassert>
#include <limits>
#include <random>
#include <vector>

using eez::daily::summatory_deconvolution;
using U=std::uint64_t;
using V=long long;

struct Matrix {
    std::array<V,4> a{};
    friend Matrix operator+(Matrix x,Matrix y) {
        for(int i=0;i<4;++i) x.a[i]+=y.a[i];
        return x;
    }
    friend Matrix operator-(Matrix x,Matrix y) {
        for(int i=0;i<4;++i) x.a[i]-=y.a[i];
        return x;
    }
    friend Matrix operator*(Matrix x,Matrix y) {
        return Matrix{{x.a[0]*y.a[0]+x.a[1]*y.a[2],x.a[0]*y.a[1]+x.a[1]*y.a[3],
                       x.a[2]*y.a[0]+x.a[3]*y.a[2],x.a[2]*y.a[1]+x.a[3]*y.a[3]}};
    }
    friend bool operator==(const Matrix&,const Matrix&)=default;
};
int main() {
    std::mt19937 rng(6874311);
    for (int t=0;t<1800;++t) {
        int n=t<512?t:int(rng()%700);
        int b=0;
        while((b+1)*(b+1)<=n) ++b;
        if(t%3==1) b+=rng()%(n-b+1);
        if(t%3==2) b=n;
        std::vector<V> f(n+1),g(n+1),h(n+1),F(n+1),G(n+1),H(n+1);
        for(int i=1;i<=n;++i) {
            f[i]=int(rng()%21)-10;
            g[i]=i==1?1:int(rng()%37)-18;
        }
        for(int i=1;i<=n;++i) for(int j=1;i*j<=n;++j) h[i*j]+=f[i]*g[j];
        for(int i=1;i<=n;++i) {
            F[i]=F[i-1]+f[i]; G[i]=G[i-1]+g[i]; H[i]=H[i-1]+h[i];
        }
        auto gsum=[&](U i){ assert(i<=U(n)); return G[i]; };
        auto hsum=[&](U i){ assert(i<=U(n)); return H[i]; };
        assert(summatory_deconvolution(n,std::span<const V>(F.data(),b+1),gsum,hsum)==F[n]);
        if(b && b*b<=n) {
            bool rejected=false;
            try { summatory_deconvolution(n,std::span<const V>(F.data(),b),gsum,hsum); }
            catch(const std::invalid_argument&) { rejected=true; }
            assert(rejected);
        }
    }

    for(int t=0;t<70;++t) {
        constexpr int n=64,b=8;
        std::vector<Matrix> f(n+1),g(n+1),h(n+1),F(n+1),G(n+1),H(n+1);
        for(int i=1;i<=n;++i) {
            for(auto& x:f[i].a) x=int(rng()%11)-5;
            for(auto& x:g[i].a) x=int(rng()%17)-8;
        }
        g[1]=Matrix{{1,0,0,1}};
        for(int i=1;i<=n;++i) for(int j=1;i*j<=n;++j)
            h[i*j]=h[i*j]+g[i]*f[j];
        for(int i=1;i<=n;++i) {
            F[i]=F[i-1]+f[i]; G[i]=G[i-1]+g[i]; H[i]=H[i-1]+h[i];
        }
        assert(summatory_deconvolution(n,std::span<const Matrix>(F.data(),b+1),
            [&](U x){return G[x];},[&](U x){return H[x];})==F[n]);
    }

    // f=mu, g=1 gives h=delta_1. Compute each mu independently by factoring.
    constexpr U n=1000000,b=1000;
    std::vector<V> mobius(n+1);
    for (U i=1;i<=n;++i) {
        U x=i; V mu=1;
        for(U p=2;p<=x/p;++p) if(x%p==0) {
            x/=p;
            if(x%p==0) {mu=0;break;}
            mu=-mu;
        }
        if(x>1) mu=-mu;
        mobius[i]=mobius[i-1]+mu;
    }
    auto G=[](U x){return V(x);};
    auto H=[](U x){return V(x>0);};
    assert(summatory_deconvolution(n,std::span<const V>(mobius.data(),b+1),G,H)==mobius[n]);
    bool rejected=false;
    try { summatory_deconvolution(0,std::span<const V>(),G,H); }
    catch(const std::invalid_argument&) { rejected=true; }
    assert(rejected);
    rejected=false;
    try { summatory_deconvolution(std::numeric_limits<U>::max(),std::span<const V>(mobius.data(),b+1),G,H); }
    catch(const std::invalid_argument&) { rejected=true; }
    assert(rejected);
}
