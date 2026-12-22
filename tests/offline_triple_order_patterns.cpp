#include "../fast/data-structure/OfflineTripleOrderPatterns.hpp"
#include <cassert>
#include <iostream>
#include <random>
using S=eez::fast::OfflineTripleOrderPatterns;
using W=S::Wide; using I=std::int64_t; using Q=std::vector<S::Query>;
using M=S::Method;using R=std::vector<S::Counts>;
template<class T> static R brute(const std::vector<T>& a,const Q& q){
    R ans(q.size());
    for(std::size_t x=0;x<q.size();++x){
        auto [l,r]=q[x];
        for(int i=l;i<r;++i)for(int j=i+1;j<r;++j)for(int k=j+1;k<r;++k){
            if(a[i]==a[j] || a[j]==a[k] || a[i]==a[k])continue;
            std::array<int,3> perm{};
            const T v[3]{a[i],a[j],a[k]};
            for(int p=0;p<3;++p)for(int z=0;z<3;++z)perm[p]+=v[z]<v[p];
            auto p=perm[0]*2+(perm[1]>perm[2]);
            ++ans[x][p];
        }
    }
    return ans;
}
template<class T> static void check(const std::vector<T>& a,const Q& q){
    const auto want=brute(a,q);
    for(auto m:{M::automatic,M::direct,M::mo})
        assert(S::solve(std::span<const T>(a),q,m)==want);
}
template<class T> concept FitsWidth=requires(std::span<const T> s,std::span<const S::Query> q){ S::solve(s,q); };
static_assert(FitsWidth<std::uint64_t> && !FitsWidth<__int128_t> && !FitsWidth<__uint128_t>);
int main(){
    check(std::vector<I>{0,1,0},Q{ {0,3} });
    check(std::vector<I>{INT64_MIN,INT64_MAX,0,INT64_MIN},Q{ {0,4},{0,3},{1,4} });
    check(std::vector<std::uint64_t>{UINT64_MAX,0,7,8,UINT64_MAX},Q{ {0,5},{1,4} });
    for(int n=0,p=1;n<=7;++n,p*=3){
        Q q;for(int l=0;l<=n;++l)for(int r=l;r<=n;++r)q.push_back({l,r});
        for(int t=0;t<p;++t){
            int x=t;std::vector<int>a(n);
            for(auto& y:a){y=x%3;x/=3;}
            check(a,q);
        }
    }
    std::mt19937_64 gen(5809371);
    for(int t=0;t<1600;++t){
        int n=gen()%67,sigma=1+gen()%37;
        std::vector<I>a(n);
        for(auto& x:a)x=I(gen()%sigma)-20;
        if(!a.empty() && t%6==0){a[0]=INT64_MIN;a.back()=INT64_MAX;}
        if(t%8==0)std::sort(a.begin(),a.end());
        if(t%11==0)std::sort(a.rbegin(),a.rend());
        Q q(12+gen()%57);
        for(auto& x:q){x.l=gen()%(n+1);x.r=x.l+gen()%(n-x.l+1);}
        check(a,q);
    }
    {
        const int n=4'000'000;
        std::vector<int> a(n);std::iota(a.begin(),a.end(),0);
        auto b=S::solve(std::span<const int>(a),Q{ {0,n}, {2,n-1}, {0,0} });
        assert(b[0][0]==W(n)*(n-1)*(n-2)/6 && b[0][0]>INT64_MAX);
        assert(b[1][0]==W(n-3)*(n-4)*(n-5)/6 && b[2]==S::Counts{});
    }
    bool bad=false;try{(void)S::solve(std::span<const int>(),Q{ {0,1} });}
        catch(const std::out_of_range&){bad=true;}
    assert(bad);bad=false;
    try{(void)S::solve(std::span<const int>(),Q{},static_cast<M>(99));}
        catch(const std::invalid_argument&){bad=true;}
    assert(bad);
    std::cout<<"3280 exhaustive and 1600 signed batches, all six exact bins through three routes, >i64 monotone control passed\n";
}
