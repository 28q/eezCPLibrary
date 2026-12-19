#include "../daily/fps/FormalPowerSeries.hpp"
#include "../daily/fps/ImplicitAlgebraicSeries.hpp"
#include "../daily/math/ModInt.hpp"
#include "../daily/math/PerfectPowerPairs.hpp"
#include "../daily/math/TensorGridInterpolation.hpp"
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <random>
#include <span>
#include <vector>

using namespace eez::daily;
using F=ModInt<101>;
using P=std::vector<F>;

template<class T>
std::vector<T> brute_product(std::span<const T> a,std::span<const T> b,std::size_t n) {
    std::vector<T> c(n,T{0});
    for(std::size_t i=0;i<std::min(a.size(),n);++i)
        for(std::size_t j=0;j<std::min(b.size(),n-i);++j) c[i+j]+=a[i]*b[j];
    return c;
}

bool is_power(std::int64_t x,unsigned k) {
    if(x==0) return true;
    if(x<0 && k%2==0) return false;
    auto a=static_cast<std::uint64_t>(x<0?-x:x);
    if(k==1 || a==1) return true;
    for(std::uint64_t b=2;b<=a/b;++b) {
        auto p=std::uint64_t{1};
        for(unsigned i=0;i<k;++i) {
            if(p>a/b) { p=0;break; }
            p*=b;
        }
        if(p==a) return true;
    }
    return false;
}

int main() {
    auto conv=[](std::span<const F> a,std::span<const F> b) {
        return brute_product(a,b,a.size()+b.size()-1);
    };
    auto sqrt=[](F x)->std::optional<F> {
        for(unsigned i=0;i<101;++i) if(F(i)*F(i)==x) return F(i);
        return std::nullopt;
    };
    FormalPowerSeries<F,decltype(conv)> fps(conv);
    std::mt19937 rng(77178);
    for(int it=0;it<700;++it) {
        const std::size_t n=1+rng()%42;
        P a(n),g(n),inverse(n);
        for(auto& x:a) x=F(rng()%101);
        a[0]=0;g[0]=1;
        for(std::size_t i=1;i<n;++i) {
            for(std::size_t j=1;j<=i;++j) g[i]+=F(j)*a[j]*g[i-j];
            g[i]/=F(i);
        }
        assert(fps.exponential(a,n)==g);
        assert(fps.logarithm(g,n)==a);
        a[0]=1+rng()%100;
        inverse[0]=a[0].inv();
        for(std::size_t i=1;i<n;++i) {
            for(std::size_t j=1;j<=i;++j) inverse[i]-=a[j]*inverse[i-j];
            inverse[i]*=inverse[0];
        }
        assert(fps.inverse(a,n)==inverse);
        const auto zero=std::min<std::size_t>(n,rng()%5);
        std::fill_n(a.begin(),zero,F{0});
        const auto k=rng()%13;
        P want{1};want.resize(n);
        for(unsigned j=0;j<k;++j) want=brute_product<F>(want,a,n);
        assert(fps.power(a,k,n)==want);
        if(zero) assert(fps.power(a,std::numeric_limits<std::uint64_t>::max(),n)==P(n));
        const auto sq=brute_product<F>(a,a,n);
        const auto r=fps.square_root(sq,n,sqrt);
        assert(r && brute_product<F>(*r,*r,n)==sq);
    }
    assert(!fps.square_root(P{0,1},2,sqrt));
    assert(!fps.square_root(P{2},1,sqrt));
    assert(fps.square_root(P{},3,sqrt).value()==P(3,F(0)));
    assert(fps.power(P{},0,3)==P({1,0,0}));
    {
        using R=ModInt<8>;
        auto mult=[](std::span<const R> a,std::span<const R> b) {
            return brute_product(a,b,a.size()+b.size()-1);
        };
        FormalPowerSeries<R,decltype(mult)> r(mult);
        const std::vector<R> a{3,7,2,4,1,5};
        auto expected=brute_product<R>(a,r.inverse(a,a.size()),a.size());
        assert(expected==std::vector<R>({1,0,0,0,0,0}));
        bool rejected=false;
        try { (void)r.logarithm(std::vector<R>{1,1},5); }
        catch(const std::domain_error&) { rejected=true; }
        assert(rejected);
        const std::vector<std::vector<R>> f{{0,1},{1},{1}};
        const auto y=implicit_algebraic_series(r,f,R{0},30);
        const auto sq=brute_product<R>(y,y,30);
        for(std::size_t i=0;i<y.size();++i) assert(sq[i]+y[i]+R(i==1)==R(0));
    }
    for(int it=0;it<450;++it) {
        const std::size_t n=1+rng()%23,d=1+rng()%5;
        P y(n);
        for(auto& x:y) x=F(rng()%101);
        std::vector<P> f(d+1,P(n));
        F dc=0;
        for(std::size_t j=1;j<=d;++j) {
            for(auto& x:f[j]) x=F(rng()%101);
            dc+=F(j)*f[j][0]*y[0].pow(j-1);
        }
        if(dc==F(0)) f[1][0]+=1;
        P yi{1};
        for(std::size_t j=1;j<=d;++j) {
            yi=brute_product<F>(yi,y,n);
            const auto t=brute_product<F>(f[j],yi,n);
            for(std::size_t i=0;i<n;++i) f[0][i]-=t[i];
        }
        assert(implicit_algebraic_series(fps,f,y[0],n)==y);
    }

    for(int it=0;it<400;++it) {
        const std::size_t d=rng()%5;
        std::vector<P> axes(d);
        std::size_t volume=1;
        for(auto& axis:axes) {
            axis.resize(1+rng()%4);
            const auto b=rng()%101;
            for(std::size_t i=0;i<axis.size();++i) axis[i]=F(b+i*17);
            volume*=axis.size();
        }
        P coefficient(volume),grid(volume);
        for(auto& x:coefficient) x=F(rng()%101);
        const auto point_at=[&](std::size_t i) {
            P pt(d);
            for(auto a=d;a-- >0;) { pt[a]=axes[a][i%axes[a].size()];i/=axes[a].size(); }
            return pt;
        };
        const auto truth=[&](const P& x,std::size_t derivative) {
            F ans=0;
            for(std::size_t i=0;i<volume;++i) {
                auto q=i;
                F product=coefficient[i];
                for(auto j=d;j-- >0;) {
                    const auto e=q%axes[j].size();
                    q/=axes[j].size();
                    if(j==derivative) product=e?product*F(e)*x[j].pow(e-1):F(0);
                    else product*=x[j].pow(e);
                }
                ans+=product;
            }
            return ans;
        };
        for(std::size_t i=0;i<volume;++i) grid[i]=truth(point_at(i),d);
        const TensorGridInterpolation<F> t(axes,grid);
        for(auto i:{0U,1U,2U,3U,4U}) {
            auto pt=point_at(rng()%volume);
            if(i && d) pt[rng()%d]=F(rng()%101);
            const auto vg=t.evaluate(pt);
            assert(vg.value==truth(pt,d));
            for(std::size_t j=0;j<d;++j) assert(vg.gradient[j]==truth(pt,j));
        }
    }

    for(int it=0;it<1300;++it) {
        std::vector<std::int64_t> a(rng()%32);
        for(auto& x:a) x=static_cast<int>(rng()%81)-40;
        for(unsigned k=1;k<=9;++k) {
            std::uint64_t count=0;
            for(std::size_t i=0;i<a.size();++i)
                for(std::size_t j=0;j<i;++j) count+=is_power(a[i]*a[j],k);
            assert(perfect_power_pairs(a,k)==count);
        }
    }
    {
        const auto min=std::numeric_limits<std::int64_t>::min();
        const std::vector<std::int64_t> a{min,min,2,-2,0,1,-1};
        assert(perfect_power_pairs(a,126)==7);
        assert(perfect_power_pairs(a,127)==7);
        assert(perfect_power_pairs(a,128)==6);
        const std::vector<std::int64_t> b{min,-2,2};
        assert(perfect_power_pairs(b,64)==1);
    }
}
