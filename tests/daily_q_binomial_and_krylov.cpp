#include "../daily/math/GaussianBinomial.hpp"
#include "../daily/linear-algebra/MatrixKrylov.hpp"
#include "../daily/math/ModInt.hpp"
#include <algorithm>
#include <bit>
#include <cassert>
#include <cstdint>
#include <limits>
#include <random>
#include <vector>

using namespace eez::daily;

void q_binomial(){
    for(unsigned p:{2u,3u,5u,7u,11u,17u,31u,37u,97u,251u,998244353u,4294967291u}) {
        for(unsigned q0=0;q0<std::min(21u,p);++q0)
            for(unsigned q:{q0,p-1}) {
                GaussianBinomialPrime g(p,q,90);
                std::vector<unsigned> powers(91,1),prev(91),cur(91);
                for(unsigned i=1;i<=90;++i)powers[i]=std::uint64_t(powers[i-1])*q%p;
                prev[0]=1;
                assert(g.choose(0,0)==1&&g.choose(0,1)==0);
                for(unsigned n=1;n<=90;++n){
                    cur[0]=1;
                    for(unsigned k=1;k<=n;++k)
                        cur[k]=(std::uint64_t(prev[k])+std::uint64_t(powers[n-k])*prev[k-1])%p;
                    for(unsigned k=0;k<=n;++k)assert(g.choose(n,k)==cur[k]);
                    prev.swap(cur);
                }
            }
    }
    using M=ModInt<12>;
    for(unsigned n=0;n<=12;++n)
        for(unsigned q=0;q<12;++q){
            auto row=gaussian_binomial_row(n,n,M{q},M{0},M{1});
            std::vector<M> enum_row(n+1,0);
            for(unsigned mask=0;mask<(1u<<n);++mask){
                unsigned seen=0,inversions=0;
                for(unsigned i=0;i<n;++i)
                    if((mask>>i)&1)++seen;else inversions+=seen;
                enum_row[seen]+=M{q}.pow(inversions);
            }
            assert(row==enum_row);
        }
}

using F=ModInt<7>;
template<class T>
std::vector<T> mat_mul(unsigned n,const std::vector<T>& a,const std::vector<T>& b){
    std::vector<T> c(n*n,0);
    for(unsigned i=0;i<n;++i)
        for(unsigned j=0;j<n;++j)
            for(unsigned k=0;k<n;++k)c[i*n+j]+=a[i*n+k]*b[k*n+j];
    return c;
}
unsigned rank(unsigned n,std::vector<std::vector<F>> a){
    unsigned r=0;
    for(unsigned j=0;j<n;++j){
        auto i=r;
        while(i<a.size()&&a[i][j]==F{0})++i;
        if(i==a.size())continue;
        a[i].swap(a[r]);
        const F u=a[r][j].inv();
        for(unsigned k=r+1;k<a.size();++k){
            F t=a[k][j]*u;
            for(unsigned l=j;l<n;++l)a[k][l]-=t*a[r][l];
        }
        ++r;
    }
    return r;
}
void krylov(std::mt19937_64& rng) {
    for(unsigned t=0;t<2100;++t){
        const unsigned n=rng()%9;
        std::vector<F> a(n*n),start(n);
        for(auto& x:a)x=rng()%7;
        for(auto& x:start)x=t%10 ? rng()%7 : 0;
        auto matvec=[&](const std::vector<F>& a0,std::span<const F> v){
            std::vector<F> w(n,0);
            for(unsigned i=0;i<n;++i)for(unsigned j=0;j<n;++j)w[i]+=a0[i*n+j]*v[j];
            return w;
        };
        auto apply=[&](std::span<const F> v){return matvec(a,v);};
        MatrixKrylov<F> m(start,0,1,apply,[](F v){return v.inv();});
        const auto d=m.recurrence().size();
        std::vector<std::vector<F>> powers;
        auto v=start;
        for(std::size_t k=0;k<d;++k){powers.push_back(v);v=apply(v);}
        assert(rank(n,powers)==d);
        std::vector<F> combination(n,0);
        for(std::size_t k=0;k<d;++k)for(unsigned j=0;j<n;++j)
            combination[j]+=powers[k][j]*m.recurrence()[k];
        assert(combination==v);
        v=start;
        for(unsigned k=0;k<25;++k){assert(v==m.power(k));v=apply(v);}
        std::uint64_t k=t%3 ? rng() : std::numeric_limits<std::uint64_t>::max();
        v=start;auto base=a;
        for(auto j=k;j;j>>=1){
            if(j&1)v=matvec(base,v);
            base=mat_mul(n,base,base);
        }
        assert(v==m.power(k));
    }
}
int main(){
    q_binomial();
    std::mt19937_64 rng(20261219);krylov(rng);
}
