#include "../fast/data-structure/OfflineSubarrayFoldCounts.hpp"
#include <array>
#include <cassert>
#include <iostream>
#include <numeric>
#include <random>
using U=std::uint64_t;
using I=std::int64_t;
using S=eez::fast::OfflineSubarrayFoldCounts<U>;
static const auto gcd_op=[](U a,U b){return std::gcd(a,b);};

template<class T,class Op> static void check(const std::vector<T>& a,
     const std::vector<typename eez::fast::OfflineSubarrayFoldCounts<T>::BandQuery>& qs,
     Op op,typename eez::fast::OfflineSubarrayFoldCounts<T>::Options opts={}){
    using F=eez::fast::OfflineSubarrayFoldCounts<T>;
    auto result=F::bands(a,qs,op,opts);
    std::vector<typename F::ExactQuery> exact;
    for(auto q:qs)exact.push_back({q.l,q.r,q.low});
    auto discrete=F::exact(a,exact,op,opts);
    for(std::size_t j=0;j<qs.size();++j){
        auto q=qs[j];I ans=0,eq=0;
        for(int l=q.l;l<q.r;++l){
            T v=a[l];
            for(int r=l;r<q.r && r-l<opts.max_length;++r){
                if(r>l)v=op(v,a[r]);
                if(r-l+1>=opts.min_length){
                    if(q.low<=v && v<=q.high)++ans;
                    if(v==q.low)++eq;
                }
            }
        }
        assert(result[j]==ans && discrete[j]==eq);
    }
}
int main(){
    const auto bor=[](U x,U y){return x|y;};
    const auto band=[](U x,U y){return x&y;};
    // Encode functions on {0,1,2} by their three images, compose in input order.
    const auto compose=[](U f,U g){
        constexpr std::array<U,3> p={1,3,9};U v=0;
        for(int i=0;i<3;++i){U fi=f/p[i]%3;v+=p[i]*(g/p[fi]%3);}
        return v;
    };
    std::mt19937_64 rng(4438109);
    for(int n=0,p=1;n<=5;++n,p*=4)for(int x=0;x<p;++x){
        std::vector<U>a(n);int z=x;
        for(auto& v:a){v=z%4;z/=4;}
        std::vector<S::BandQuery> qs;
        for(int l=0;l<=n;++l)for(int r=l;r<=n;++r)
            qs.push_back({l,r,U(l%3),U(r%4)});
        check(a,qs,gcd_op,{1,5});
        check(a,qs,bor,{2,4});
    }
    for(int j=0;j<1200;++j){
        int n=1+rng()%53;
        std::vector<U>a(n);
        for(auto& v:a)v=j%6?U(rng()%97):rng();
        if(j%13==0){a[0]=0;a.back()=UINT64_MAX;}
        std::vector<S::BandQuery> q(15+rng()%47);
        for(auto& v:q){
            int l=rng()%(n+1),r=l+rng()%(n-l+1);
            U x=j%6?U(rng()%100):rng(),y=j%6?U(rng()%100):rng();
            if(j%4==0)x=0;
            if(j%3==0)y=UINT64_MAX;
            v={l,r,x,y};
        }
        int k=1+rng()%12,u=k+rng()%29;
        if(j%4==0)check(a,q,gcd_op,{k,u});
        else if(j%4==1)check(a,q,bor,{k,u});
        else if(j%4==2)check(a,q,band,{k,u});
        else {for(auto& v:a)v%=27;check(a,q,compose,{k,u});}
    }
    for(int j=0;j<83;++j){
        using F=eez::fast::OfflineSubarrayFoldCounts<I>;
        int n=95+rng()%185;
        std::vector<I>a(n);
        for(auto& v:a)v=I(rng()%11)-5;
        a[0]=INT64_MIN;a[n-1]=INT64_MAX;
        std::vector<F::BandQuery> q(48);
        for(int i=0;i<int(q.size());++i){
            int l=i%3?rng()%(n/4):0,r=i%3?n-rng()%(n/4):n;
            q[i]={l,r,i%3?I(rng()%11)-5:INT64_MIN,i%2?I(rng()%11)-5:INT64_MAX};
        }
        const auto min_op=[](I x,I y){return std::min(x,y);};
        check(a,q,min_op,{3,63});
    }
    {
        // ICPC Vietnam National 2022 GCD query: positions converted to half-open.
        const std::vector<U> a{3,9,6,2,8,4};
        const std::vector<S::BandQuery> q{ {0,5,0,3}, {1,4,0,3}, {0,5,0,4}, {1,6,0,2}, {0,6,0,1} };
        assert(S::bands(a,q,gcd_op)==std::vector<I>({12,4,12,9,6}));
    }
    {
        int n=180000;
        std::vector<U> a(n,0);
        std::vector<S::BandQuery> q(20,{0,n,0,1});
        q[1]={1,n,1,UINT64_MAX}; q[3]={8000,n-10,0,11};
        auto v=S::bands(a,q,gcd_op);
        assert(v[0]==I(n)*(n+1)/2 && !v[1]);
        I width=n-10-8000;
        assert(v[3]==width*(width+1)/2);
    }
    bool caught=false;
    try{(void)S::bands(std::vector<U>(80,1),std::vector<S::BandQuery>(5,{0,80,0,3}),gcd_op,{1,80,80,2});}
        catch(const std::length_error&){caught=true;}
    assert(caught);caught=false;
    try{(void)S::exact(std::vector<U>(80,1),std::vector<S::ExactQuery>(5,{0,80,1}),gcd_op,{1,80,3,999});}
        catch(const std::length_error&){caught=true;}
    assert(caught);caught=false;
    try{(void)S::bands(std::vector<U>{1},std::vector<S::BandQuery>{ {1,0,10,0} },gcd_op);}
        catch(const std::out_of_range&){caught=true;}
    assert(caught);caught=false;
    try{(void)S::exact(std::vector<U>{1},{},gcd_op,{0,200});}
        catch(const std::invalid_argument&){caught=true;}
    assert(caught);
    std::cout<<"2730 exhaustive alphabet batches, 1283 random batches, official sample, large counts and guard cases passed\n";
}
