#include <array>
#include <cassert>
#include <limits>
#include <numeric>
#include <random>
#include "../daily/convolution/DivisorConvolution.hpp"
using namespace eez::daily;
struct M {
    std::array<unsigned,4> a;
    bool operator==(const M&)const=default;
    friend M operator+(M x,M y){for(int i=0;i<4;++i)x.a[i]=(x.a[i]+y.a[i])%8;return x;}
    friend M operator-(M x,M y){for(int i=0;i<4;++i)x.a[i]=(x.a[i]+8-y.a[i])%8;return x;}
    friend M operator*(M x,M y){
        M z{};
        for(int i=0;i<2;++i)for(int j=0;j<2;++j)for(int k=0;k<2;++k)
            z.a[2*i+j]=(z.a[2*i+j]+x.a[2*i+k]*y.a[2*k+j])%8;
        return z;
    }
};
int main(){
    std::mt19937 rng(7741);
    using U=std::uint64_t;
    for(int t=0;t<1000;++t){
        const U q=t==0?std::numeric_limits<U>::max():1+rng()%1200;
        const DivisorLattice lattice(q);
        const auto ds=lattice.divisors();
        const auto fill=[&](std::size_t n){
            std::vector<M> a(n);
            for(auto& m:a) for(auto& x:m.a) x=rng()%8;
            return a;
        };
        auto a=fill(ds.size()),b=fill(ds.size());
        for(auto op:{DivisorFold::gcd,DivisorFold::lcm}){
            std::vector<M> ans(a.size());
            for(std::size_t i=0;i<a.size();++i) {
                assert(lattice.index(ds[i])==i);
                for(std::size_t j=0;j<b.size();++j){
                    const auto d=op==DivisorFold::gcd?std::gcd(ds[i],ds[j]):std::lcm(ds[i],ds[j]);
                    const auto k=lattice.index(d);
                    ans[k]=ans[k]+a[i]*b[j];
                }
            }
            assert(lattice.convolution(a,b,op)==ans);
            const U n=rng()%99;
            auto x=fill(n),y=fill(n);
            auto z=x;
            divisor_transform(z,op);
            divisor_transform<true>(z,op);
            assert(z==x);
            ans.assign(n,M{});
            for(U i=1;i<=n;++i)for(U j=1;j<=n;++j){
                const U d=op==DivisorFold::gcd?std::gcd(i,j):std::lcm(i,j);
                if(d<=n) ans[d-1]=ans[d-1]+x[i-1]*y[j-1];
            }
            assert(divisor_convolution(x,y,op)==ans);
        }
    }
    try{(void)DivisorLattice(0);assert(false);}catch(const std::invalid_argument&){}
    try{(void)DivisorLattice(72,11);assert(false);}catch(const std::length_error&){}
    try{(void)DivisorLattice(72).index(5);assert(false);}catch(const std::out_of_range&){}
    try{(void)divisor_convolution(std::vector<M>(1),std::vector<M>(),DivisorFold::gcd);assert(false);}
    catch(const std::invalid_argument&){}
}
