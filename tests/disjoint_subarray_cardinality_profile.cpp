#include "../fast/dp/DisjointSubarrayCardinalityProfile.hpp"
#include <cassert>
#include <iostream>
#include <random>
using S=eez::fast::DisjointSubarrayCardinalityProfile;
using I=S::I64;using W=S::Wide;using V=std::vector<I>;
constexpr W inf=W(1)<<120;
static std::vector<W> subset_brute(const V& a){
    const int n=int(a.size());
    std::vector<W> best(n+1,-inf);
    for(int mask=0;mask<(1<<n);++mask){
        int runs=0,items=0;W value=0;
        for(int i=0;i<n;++i)if(mask>>i&1){
            ++items;value+=a[i];
            if(!i || !(mask>>(i-1)&1))++runs;
        }
        for(int k=runs;k<=items;++k)best[k]=std::max(best[k],value);
    }
    return best;
}
static std::vector<W> rolling(const V& a) {
    int n=int(a.size());
    std::vector<W> prev(n+1),now(n+1,-inf),out(n+1);
    for(int k=1;k<=n;++k){
        W end=-inf;now[k-1]=-inf;
        for(int i=k;i<=n;++i){
            end=std::max(end,prev[i-1])+a[i-1];
            now[i]=std::max(now[i-1],end);
        }
        out[k]=now[n];prev.swap(now);
    }
    return out;
}
static W reproduce(const V& a,const std::vector<S::Segment>& plan){
    int end=0;W score=0;
    for(auto [l,r]:plan){
        assert(end<=l && l<r && r<=int(a.size()));
        for(int i=l;i<r;++i)score+=a[i];
        end=r;
    }
    return score;
}
static void check(const V& a,const std::vector<W>& ref){
    const S s(a), only(a,false);
    int n=int(a.size());W best=0;
    assert(s.size()==n && int(s.exact_scores().size())==n+1);
    for(int k=n;k>=0;--k){
        assert(s.exact_score(k)==ref[k] && only.exact_score(k)==ref[k]);
        auto x=s.plan_exact(k);
        assert(int(x.size())==k && reproduce(a,x)==ref[k]);
    }
    for(int k=0;k<=n;++k){
        best=std::max(best,ref[k]);
        assert(s.at_most(k)==best);
    }
    for(I fee:{I(INT64_MIN),I(-9),I(-1),I(0),I(1),I(12),I(INT64_MAX)})for(int cap:{0,n/3,n,n+1}){
        int arg=0;W worth=0;
        for(int k=0;k<=std::min(n,cap);++k){
            W v=ref[k]-W(k)*fee;
            if(v>worth){arg=k;worth=v;}
        }
        auto p=s.with_fee(fee,cap),q=only.with_fee(fee,cap);
        assert(p.segments==arg && p.score==worth && q.segments==arg && q.score==worth);
    }
}
int main(){
    for(int n=0,q=1;n<=7;++n,q*=3)for(int i=0;i<q;++i){
        V a(n);int z=i;
        for(int j=0;j<n;++j){a[j]=z%3-1;z/=3;}
        check(a,subset_brute(a));
    }
    std::mt19937_64 rng(1871902);
    for(int t=0;t<2400;++t){
        V a(rng()%12);
        for(auto& p:a)p=I(rng()%21)-10;
        if(t%7==0 && !a.empty())a[0]=INT64_MIN;
        if(t%9==0 && !a.empty())a.back()=INT64_MAX;
        check(a,subset_brute(a));
    }
    for(int t=0;t<220;++t){
        V a(40+rng()%124);
        for(auto& p:a){
            p=I(rng()%400)-215;
            if(t%7==0 && rng()%3==0)p=0;
            if(t%13==0 && rng()%4==0)p=p<0?INT64_MIN:INT64_MAX;
        }
        check(a,rolling(a));
    }
    {
        int n=100001,p=(n+1)/2;
        V a(n);
        for(int i=0;i<n;++i)a[i]=i%2?-1:1;
        const S x(a);assert(x.peak_cardinality()==p && x.exact_score(n)==1);
        for(int k:{1,23,p-1,p,p+1,n}){
            W y=k<=p?k:2*p-k;
            assert(x.exact_score(k)==y && reproduce(a,x.plan_exact(k))==y);
        }
        assert(x.with_fee(1).segments==0);
        assert(x.with_fee(-2).segments==n);
    }
    {
        V a{0,INT64_MIN,0,INT64_MAX,0,INT64_MIN,0,0};
        check(a,subset_brute(a));
        S s(a,false);
        assert(s.plan_exact(0).empty());
        bool caught=false;
        try{(void)s.plan_exact(1);}catch(const std::logic_error&){caught=true;}
        assert(caught);caught=false;
        try{(void)s.exact_score(9);}catch(const std::out_of_range&){caught=true;}
        assert(caught);caught=false;
        try{(void)s.with_fee(0,-1);}catch(const std::invalid_argument&){caught=true;}
        assert(caught);
    }
    std::cout<<"5680 exhaustive/random subset, 220 rolling optima, all witnesses and signed fees passed\n";
}
