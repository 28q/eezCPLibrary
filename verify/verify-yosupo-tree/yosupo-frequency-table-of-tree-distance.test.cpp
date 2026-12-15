#define PROBLEM "https://judge.yosupo.jp/problem/frequency_table_of_tree_distance"
#include "../../daily/tree/TreeDistanceConvolution.hpp"
#include "../../daily/convolution/ntt998.hpp"

#include <cstdint>
#include <iostream>
#include <tuple>

namespace ntt=eez::daily::ntt998;
using U=std::uint64_t;
using Mint=ntt::mint;
using Span=std::span<const U>;

// In this verifier only, histogram mass on either side is <= 200,000.
// Splitting by 4096 makes all limb products exact under one NTT modulus.
static std::vector<U> exact(Span a,Span b) {
    const std::size_t n=a.size()+b.size()-1;
    std::vector<U> out(n);
    if(std::min(a.size(),b.size())<=32) {
        for(std::size_t i=0;i<a.size();++i) for(std::size_t j=0;j<b.size();++j)
            out[i+j]+=a[i]*b[j];
        return out;
    }
    const bool square=std::equal(a.begin(),a.end(),b.begin(),b.end());
    auto mul=[&](const std::vector<Mint>& x,const std::vector<Mint>& y) {
        return square?ntt::square(x):ntt::convolution(x,y);
    };
    U sa=0,sb=0,ma=0,mb=0;
    for(U x:a) {sa+=x;ma=std::max(ma,x);}
    for(U x:b) {sb+=x;mb=std::max(mb,x);}
    if(std::min(ma*sb,mb*sa)<ntt::mod) {
        auto c=mul(std::vector<Mint>(a.begin(),a.end()),std::vector<Mint>(b.begin(),b.end()));
        for(std::size_t i=0;i<n;++i) out[i]=c[i].val();
        return out;
    }
    constexpr U base=4096;
    auto split=[](Span x) {
        std::vector<Mint> lo,hi,both;
        for(U v:x) {
            lo.emplace_back(v%base); hi.emplace_back(v/base);
            both.emplace_back(v%base+v/base);
        }
        return std::tuple{std::move(lo),std::move(hi),std::move(both)};
    };
    auto [a0,a1,a2]=split(a);
    auto [b0,b1,b2]=split(b);
    auto lo=mul(a0,b0),hi=mul(a1,b1),both=mul(a2,b2);
    for(std::size_t i=0;i<n;++i) {
        U cross=(both[i]-lo[i]-hi[i]).val();
        out[i]=lo[i].val()+base*cross+base*base*hi[i].val();
    }
    return out;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n;
    if (!(std::cin>>n)) return 0;
    std::vector<std::pair<int,int>> edges(n-1);
    for(auto& [u,v]:edges) std::cin>>u>>v;
    const std::vector<U> one(n,1);
    auto ans=eez::daily::tree_distance_convolution<U>(edges,one,one,0,exact);
    for(int i=1;i<n;++i) std::cout<<ans[i]/2<<(i+1==n?'\n':' ');
    if(n==1) std::cout<<'\n';
}
