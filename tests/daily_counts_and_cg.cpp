#include "../daily/convolution/ntt998.hpp"
#include "../daily/linear-algebra/PreconditionedConjugateGradient.hpp"
#include "../daily/linear-algebra/SemiringPowerSums.hpp"
#include "../daily/math/EulerianNumbers.hpp"
#include "../daily/math/ModInt.hpp"
#include "../daily/math/PartialBellPolynomials.hpp"
#include <algorithm>
#include <array>
#include <cassert>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <numeric>
#include <random>
#include <span>
#include <vector>

using namespace eez::daily;
using F=ModInt<101>;
using U=std::uint64_t;
using R=long double;
using V=std::vector<R>;

int main() {
    std::mt19937_64 rng(500919);
    for(std::size_t n=0;n<=9;++n) {
        std::vector<std::size_t> p(n);
        std::iota(p.begin(),p.end(),0);
        std::vector<U> want(n?n:1);
        do {
            std::size_t k=0;
            for(std::size_t i=1;i<n;++i) k+=p[i-1]>p[i];
            ++want[k];
        } while(std::next_permutation(p.begin(),p.end()));
        assert(eulerian_numbers<U>(n)==want);
    }
    const auto naive=[](const auto& a,const auto& b) {
        std::vector<F> c(a.size()+b.size()-1);
        for(std::size_t i=0;i<a.size();++i) for(std::size_t j=0;j<b.size();++j) c[i+j]+=a[i]*b[j];
        return c;
    };
    for(std::size_t n=0;n<=99;++n) assert(eulerian_numbers_fast<F>(n,naive)==eulerian_numbers<F>(n));
    bool bad=false;
    try { (void)eulerian_numbers_fast<F>(100,naive); }
    catch(const std::domain_error&) { bad=true; }
    assert(bad);
    {
        constexpr std::size_t n=100000;
        using N=ntt998::mint;
        const auto a=eulerian_numbers_fast<N>(n,ntt998::convolution);
        N sum=0,fact=1;
        for(std::size_t i=0;i<n;++i) {
            assert(a[i]==a[n-i-1]);
            sum+=a[i];
            fact*=N(i+1);
        }
        assert(sum==fact && a.front()==N(1) && a.back()==N(1));
        assert(a[1]==N(2).pow(n)-N(n+1));
    }

    const auto conv=[](std::span<const F> a,std::span<const F> b) {
        std::vector<F> c(a.size()+b.size()-1);
        for(std::size_t i=0;i<a.size();++i) for(std::size_t j=0;j<b.size();++j) c[i+j]+=a[i]*b[j];
        return c;
    };
    FormalPowerSeries<F,decltype(conv)> fps(conv);
    for(int it=0;it<500;++it) {
        const std::size_t n=rng()%9,kmax=rng()%11;
        std::vector<F> w(rng()%9);
        for(auto& x:w) x=F(rng()%7);
        const auto got=partial_bell_polynomials<F>(w,n,kmax);
        for(std::size_t m=0;m<=n;++m) {
            std::vector<F> want(kmax+1);
            std::vector<std::size_t> sizes;
            const auto dfs=[&](auto&& self,std::size_t label)->void {
                if(label==m) {
                    if(sizes.size()>kmax) return;
                    F product=1;
                    for(auto s:sizes) product*=s<=w.size()?w[s-1]:F(0);
                    want[sizes.size()]+=product;
                    return;
                }
                for(std::size_t j=0;j<sizes.size();++j) {
                    ++sizes[j];self(self,label+1);--sizes[j];
                }
                sizes.push_back(1);self(self,label+1);sizes.pop_back();
            };
            dfs(dfs,0);
            assert(got[m]==want);
        }
        for(std::size_t k=0;k<=kmax;++k) {
            const auto column=partial_bell_column<F>(w,n,k,fps);
            for(std::size_t m=0;m<=n;++m) assert(column[m]==got[m][k]);
        }
    }
    {
        const std::vector<U> weight(10,1);
        const auto got=partial_bell_polynomials<U>(weight,10,10);
        constexpr std::array<U,11> bell{1,1,2,5,15,52,203,877,4140,21147,115975};
        for(std::size_t i=0;i<bell.size();++i)
            assert(std::accumulate(got[i].begin(),got[i].end(),U{0})==bell[i]);
    }

    using Matrix=std::array<U,4>;
    const auto plus=[](Matrix a,const Matrix& b) {
        for(std::size_t i=0;i<a.size();++i) a[i]+=b[i];
        return a;
    };
    const auto times=[](const Matrix& a,const Matrix& b) {
        Matrix out{};
        for(std::size_t i=0;i<2;++i) for(std::size_t j=0;j<2;++j)
            for(std::size_t k=0;k<2;++k) out[i*2+j]+=a[i*2+k]*b[k*2+j];
        return out;
    };
    const auto scale=[](Matrix a,U k) {
        for(auto& x:a) x*=k;
        return a;
    };
    const Matrix one{1,0,0,1},zero{};
    for(int t=0;t<1300;++t) {
        const Matrix a{rng(),rng(),rng(),rng()};
        const auto n=rng()%140;
        auto power=one,sum=zero,moment=zero;
        for(U i=0;i<n;++i) {
            sum=plus(sum,power);moment=plus(moment,scale(power,i));
            power=times(power,a);
        }
        const auto fast=semiring_power_sums(a,n,one,zero,plus,times,scale);
        const auto generic=semiring_power_sums(a,n,one,zero,plus,times);
        assert(fast.power==power && fast.sum==sum && fast.index_sum==moment);
        assert(generic.power==power && generic.sum==sum && generic.index_sum==moment);
    }
    {
        constexpr U n=std::numeric_limits<U>::max();
        const auto s=semiring_power_sums(one,n,one,zero,plus,times,scale);
        assert(s.power==one && s.sum==scale(one,n) && s.index_sum==scale(one,n*((n-1)/2)));
    }

    using Status=ConjugateGradientStatus;
    for(int it=0;it<750;++it) {
        const std::size_t n=1+rng()%16;
        std::vector<V> a(n,V(n));
        for(std::size_t i=0;i<n;++i)
            for(std::size_t j=0;j<i;++j) a[i][j]=a[j][i]=R(int(rng()%9)-4);
        for(std::size_t i=0;i<n;++i) {
            a[i][i]=R(1+rng()%4);
            for(std::size_t j=0;j<n;++j) if(i!=j) a[i][i]+=std::abs(a[i][j]);
        }
        V x(n),initial(n);
        for(auto& v:x) v=R(int(rng()%15)-8);
        for(auto& v:initial) v=R(int(rng()%13)-5);
        const auto apply=[&](std::span<const R> y) {
            V out(n);
            for(std::size_t i=0;i<n;++i) out[i]=std::inner_product(a[i].begin(),a[i].end(),y.begin(),R{0});
            return out;
        };
        const auto precond=[&](std::span<const R> y) {
            V out(n);
            for(std::size_t i=0;i<n;++i) out[i]=y[i]/a[i][i];
            return out;
        };
        const auto rhs=apply(x);
        ConjugateGradientOptions opt;
        opt.relative_tolerance=1e-12L;opt.residual_refresh=7;
        const auto got=preconditioned_conjugate_gradient(apply,precond,rhs,opt,initial);
        assert(got.status==Status::Converged);
        for(std::size_t i=0;i<n;++i) assert(std::abs(got.x[i]-x[i])<1e-8L);
        const auto rr=apply(got.x);
        R actual=0;
        for(std::size_t i=0;i<n;++i) actual=std::hypot(actual,rr[i]-rhs[i]);
        assert(actual==got.residual_norm);
    }
    {
        const std::size_t n=100000;
        const auto apply=[](std::span<const R> x) {
            V y(x.size());
            for(std::size_t i=0;i<x.size();++i) y[i]=x[i]*(i+1);
            return y;
        };
        const auto pre=[](std::span<const R> x) {
            V y(x.size());
            for(std::size_t i=0;i<x.size();++i) y[i]=x[i]/(i+1);
            return y;
        };
        V exact(n,3);
        const auto got=preconditioned_conjugate_gradient(apply,pre,apply(exact));
        assert(got.status==Status::Converged && got.iterations==1 && got.x==exact);
        const auto negative=[](std::span<const R> x) { return V{-x[0]}; };
        assert(conjugate_gradient(negative,V{1}).status==Status::Breakdown);
        ConjugateGradientOptions opt;
        opt.max_iterations=0;
        assert(conjugate_gradient(apply,V{1},opt).status==Status::IterationLimit);
        assert(conjugate_gradient(apply,V{0},opt).status==Status::Converged);
    }
}
