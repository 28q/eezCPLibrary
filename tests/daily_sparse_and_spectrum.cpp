#include "../daily/convolution/FourierTransform.hpp"
#include "../daily/fps/PolynomialProductMany.hpp"
#include "../daily/fps/SparseFormalPowerSeries.hpp"
#include "../daily/linear-algebra/SymmetricTridiagonalSpectrum.hpp"
#include "../daily/math/ModInt.hpp"
#include <algorithm>
#include <cassert>
#include <cmath>
#include <cstddef>
#include <limits>
#include <numbers>
#include <optional>
#include <random>
#include <stdexcept>
#include <utility>
#include <vector>

using namespace eez::daily;
using F=ModInt<101>;
using P=std::vector<F>;
using R=long double;

template<class T>
std::vector<T> naive(const std::vector<T>& a,const std::vector<T>& b,std::size_t n) {
    std::vector<T> g(n);
    for(std::size_t i=0;i<a.size() && i<n;++i)
        for(std::size_t j=0;j<b.size() && j<n-i;++j) g[i+j]+=a[i]*b[j];
    return g;
}

std::vector<R> jacobi(const std::vector<R>& d,const std::vector<R>& e) {
    const auto n=d.size();
    std::vector<std::vector<R>> a(n,std::vector<R>(n));
    for(std::size_t i=0;i<n;++i) {
        a[i][i]=d[i];
        if(i) a[i-1][i]=a[i][i-1]=e[i-1];
    }
    for(unsigned step=0;step<10000;++step) {
        std::size_t p=0,q=0;
        R best=0;
        for(std::size_t i=0;i<n;++i) for(auto j=i+1;j<n;++j)
            if(std::abs(a[i][j])>best) { best=std::abs(a[i][j]);p=i;q=j; }
        if(best<1e-16L) break;
        const auto theta=std::atan2(2*a[p][q],a[q][q]-a[p][p])/2;
        const auto c=std::cos(theta),s=std::sin(theta);
        const auto x=a[p][p],y=a[p][q],z=a[q][q];
        a[p][p]=c*c*x-2*s*c*y+s*s*z;
        a[q][q]=s*s*x+2*s*c*y+c*c*z;
        a[p][q]=a[q][p]=0;
        for(std::size_t k=0;k<n;++k) if(k!=p && k!=q) {
            const auto u=a[k][p],v=a[k][q];
            a[k][p]=a[p][k]=c*u-s*v;
            a[k][q]=a[q][k]=s*u+c*v;
        }
    }
    std::vector<R> out(n);
    for(std::size_t i=0;i<n;++i) out[i]=a[i][i];
    std::sort(out.begin(),out.end());
    return out;
}

int main() {
    std::mt19937 rng(30573);
    using FPS=SparseFormalPowerSeries<F>;
    const auto sparse=[](const P& a) {
        std::vector<FPS::Term> terms;
        for(std::size_t i=0;i<a.size();++i) if(a[i]!=F(0)) terms.push_back({i,a[i]});
        return FPS(terms);
    };
    const auto root=[](F x)->std::optional<F> {
        for(unsigned i=0;i<101;++i) if(F(i)*F(i)==x) return F(i);
        return std::nullopt;
    };
    for(int rep=0;rep<1200;++rep) {
        const std::size_t n=1+rng()%50;
        P a(n),g(n),one(n);
        one[0]=g[0]=1;
        for(auto& x:a) if(rng()%4==0) x=rng()%101;
        a[0]=0;
        for(std::size_t i=1;i<n;++i) {
            for(std::size_t j=1;j<=i;++j) g[i]+=F(j)*a[j]*g[i-j];
            g[i]/=F(i);
        }
        assert(sparse(a).exponential(n)==g);
        assert(sparse(g).logarithm(n)==a);
        a[0]=1+rng()%100;
        assert(naive(a,sparse(a).inverse(n),n)==one);
        if(rep%2==0) a[0]=0;
        const auto k=rng()%12;
        auto expected=one;
        for(unsigned j=0;j<k;++j) expected=naive(expected,a,n);
        assert(sparse(a).power(k,n)==expected);
        if(a[0]==F(0)) assert(sparse(a).power(std::numeric_limits<std::uint64_t>::max(),n)==P(n));
        const auto sq=naive(a,a,n);
        const auto x=sparse(sq).square_root(n,root);
        assert(x && naive(*x,*x,n)==sq);
    }
    assert(!sparse(P{0,1}).square_root(3,root));
    assert(!sparse(P{2}).square_root(1,root));
    using R8=ModInt<8>;
    const std::vector<SparseFormalPowerSeries<R8>::Term> terms{{0,3},{2,7}};
    const std::vector<R8> a{3,0,7};
    auto prod=naive(a,SparseFormalPowerSeries<R8>(terms).inverse(80),80);
    assert(prod[0]==R8(1) && std::all_of(prod.begin()+1,prod.end(),[](R8 x){return x==R8(0);}));

    for(int rep=0;rep<1700;++rep) {
        std::vector<std::vector<R8>> factors(rng()%12);
        for(auto& f:factors) {
            f.resize(rng()%12);
            for(auto& x:f) x=R8(rng());
        }
        const std::size_t lim=rng()%42;
        std::vector<R8> want;
        if(lim) {
            want={1};
            for(const auto& f:factors) {
                if(f.empty() || want.empty()) { want.clear();break; }
                want=naive(want,f,std::min(lim,want.size()+f.size()-1));
            }
        }
        const auto got=polynomial_product_many(factors,[](const auto& x,const auto& y) {
            return naive(x,y,x.size()+y.size()-1);
        },lim);
        assert(got==want);
    }

    constexpr auto pi=std::numbers::pi_v<R>;
    for(std::size_t n=0;n<=140;++n) {
        std::vector<FourierComplex> a(n);
        for(auto& x:a) x={R(int(rng()%31)-15),R(int(rng()%31)-15)};
        const auto got=discrete_fourier_transform(a);
        for(std::size_t k=0;k<n;++k) {
            FourierComplex ref{0};
            for(std::size_t j=0;j<n;++j)
                ref+=a[j]*std::polar(1.0L,-2*pi*static_cast<R>((j*k)%n)/static_cast<R>(n));
            assert(std::abs(got[k]-ref)<1e-9L);
        }
        const auto round=discrete_fourier_transform(got,true);
        for(std::size_t i=0;i<n;++i) assert(std::abs(round[i]-a[i])<1e-10L);
    }
    for(int it=0;it<220;++it) {
        const std::size_t n=1+rng()%100,m=1+rng()%100;
        std::vector<R> a(n),b(m);
        for(auto& x:a) x=R(int(rng()%29)-14);
        for(auto& x:b) x=R(int(rng()%29)-14);
        const auto want=naive(a,b,n+m-1),got=real_convolution(a,b);
        for(std::size_t i=0;i<got.size();++i) assert(std::abs(got[i]-want[i])<1e-8L);
    }
    {
        const std::size_t n=65535;
        std::vector<FourierComplex> a(n);
        a[0]=3;
        const auto out=discrete_fourier_transform(a);
        for(const auto& x:out) assert(std::abs(x-FourierComplex(3))<1e-8L);
    }

    for(int it=0;it<1000;++it) {
        const std::size_t n=1+rng()%16;
        std::vector<R> d(n),e(n-1);
        for(auto& x:d) x=int(rng()%33)-16;
        for(auto& x:e) x=int(rng()%17)-8;
        const auto want=jacobi(d,e);
        const SymmetricTridiagonalSpectrum s(d,e);
        for(std::size_t k=0;k<n;++k) assert(std::abs(s.eigenvalue(k)-want[k])<1e-10L);
        for(std::size_t i=1;i<n;++i) if(want[i]-want[i-1]>1e-7L)
            assert(s.count_at_most((want[i]+want[i-1])/2)==i);
        assert(s.count_at_most(-1e10L)==0 && s.count_at_most(1e10L)==n);
    }
    {
        const std::size_t n=30000;
        const SymmetricTridiagonalSpectrum a(std::vector<R>(n,5),std::vector<R>(n-1,-2));
        for(const auto k:{0U,123U,17000U,29999U}) {
            const auto x=5-4*std::cos(pi*static_cast<R>(k+1)/static_cast<R>(n+1));
            assert(std::abs(a.eigenvalue(k)-x)<1e-10L);
        }
        const SymmetricTridiagonalSpectrum repeated({1,1,1},{0,0});
        assert(repeated.count_at_most(1)==3 && repeated.count_at_most(0)==0);
        const SymmetricTridiagonalSpectrum tiny({1e-150L,1e-150L},{1e-150L});
        assert(std::abs(tiny.eigenvalue(1)/1e-150L-2)<1e-10L);
    }
}
