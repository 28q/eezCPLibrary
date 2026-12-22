#include "../fast/string/MinCostBackcopyParse.hpp"
#include <cassert>
#include <iostream>
#include <random>
using S=eez::fast::MinCostBackcopyParse;using I=S::I64;using W=S::Wide;
using V=std::vector<I>;using T=std::vector<S::Tier>;
static W all_edges(const V& a,const V& literal,const T& tiers){
    int n=int(a.size()); W inf=W(1)<<120;std::vector<W> d(n+1,inf);d[0]=0;
    for(int p=0;p<n;++p){
        d[p+1]=std::min(d[p+1],d[p]+literal[p]);
        for(const auto& t:tiers) for(int src=0;src<p;++src){
            int dist=p-src;
            if(dist<t.min_distance || dist>t.max_distance)continue;
            W v=d[p]+t.base;
            for(int l=1;l<=std::min(t.max_length,n-p) && (t.allow_overlap || l<=dist);++l){
                if(a[p+l-1]!=a[src+l-1])break;
                v+=t.per_symbol;
                if(l>=t.min_length)d[p+l]=std::min(d[p+l],v);
            }
        }
    }
    return d[n];
}
static W decode(const V& a,const V& w,const T& tiers,const S::Result& r) {
    V got; W paid=0;
    for(auto step:r.tokens){
        int p=int(got.size());
        assert(step.start==p && step.length>=1 && (int)a.size()-p>=step.length);
        if(step.tier==-1){
            assert(step.source==-1 && step.length==1);
            got.push_back(a[p]);paid+=w[p];
        } else {
            assert(step.tier>=0 && step.tier<(int)tiers.size());
            assert(step.source>=0 && step.source<p);
            const auto t=tiers[step.tier];
            int dist=p-step.source;
            assert(t.min_distance<=dist && dist<=t.max_distance);
            assert(t.min_length<=step.length && step.length<=t.max_length);
            assert(t.allow_overlap || step.length<=dist);
            for(int l=0;l<step.length;++l){
                assert(step.source+l<(int)got.size());
                int pos=step.source+l; I symbol=got[pos];got.push_back(symbol);
            }
            paid+=W(t.base)+W(t.per_symbol)*step.length;
        }
    }
    assert(got==a);return paid;
}
static void check(const V& a,const V& w,const T& tiers) {
    W want=all_edges(a,w,tiers);
    auto r=S::solve(a,w,tiers);
    assert(r.cost==want && decode(a,w,tiers,r)==want);
    r=S::solve(a,w,tiers,{false,8'000'000});
    assert(r.cost==want && r.tokens.empty());
}
int main(){
    std::mt19937_64 rng(2026122207);
    for(int n=0;n<=8;++n)for(int mask=0;mask<(1<<n);++mask){
        V a(n),w(n);
        for(int i=0;i<n;++i){a[i]=mask>>i&1;w[i]=i%5-2;}
        for(bool overlap:{false,true}) {
            check(a,w,{{ {1,99,1,99,-1,0,overlap}, {2,4,1,3,3,-2,true} }});
            check(a,w,{{ {1,1,2,3,-5,1,overlap}, {1,2,1,4,0,-1,false} }});
        }
    }
    for(int rep=0;rep<1700;++rep){
        const int n=15+rng()%49,sigma=1+rng()%7;
        V a(n),w(n);
        for(auto& x:a)x=rng()%sigma;
        for(auto& x:w)x=I(rng()%37)-16;
        T t;
        for(int j=0;j<1+rep%5;++j){
            int lo=1+rng()%24,hi=lo+rng()%57,k=1+rng()%6,u=k+rng()%15;
            if(rep%6==0)hi=std::numeric_limits<int>::max();
            if(rep%5==0)u=std::numeric_limits<int>::max();
            t.push_back({lo,hi,k,u,I(rng()%29)-11,I(rng()%15)-8,(rng()&1)!=0});
        }
        if(rep%11==0){a[0]=INT64_MIN;a[1]=INT64_MAX;w[1]=INT64_MIN;t[0].base=INT64_MIN;t[0].per_symbol=INT64_MAX;}
        if(rep%17==0){w[0]=INT64_MAX; t[0].base=INT64_MAX;t[0].per_symbol=INT64_MIN;}
        check(a,w,t);
    }
    for(bool overlap:{false,true}){
        V a(73,-2),w(a.size(),INT64_MAX);
        T tiers{ {1,73,1,INT32_MAX,INT64_MAX,INT64_MIN,overlap}, {1,1,1,99,INT64_MIN,-7,overlap} };
        check(a,w,tiers);
    }
    check(V{0,1,0,0,0,1},V(6,2),T{ {1,1,1,30,2,0,true}, {2,99,1,30,1,0,true} });
    check(V{0,0,0,0},V(4,2),T{ {1,4,1,4,2,0,false} });
    V w(7,4);
    std::string_view s("a\0b\xff" "a\0b",7);
    V symbols{97,0,98,255,97,0,98};
    T tiers{ {1,16,1,7,1,1,true} };
    assert(S::solve(s,w,tiers).cost==S::solve(symbols,w,tiers).cost);
    bool caught=false;
    try{(void)S::solve(s,w,tiers,{false,0});}catch(const std::length_error&){caught=true;}assert(caught);
    caught=false;try{(void)S::solve(s,{});}catch(const std::invalid_argument&){caught=true;}assert(caught);
    caught=false;try{(void)S::solve(std::string_view{}, {},T{ {0,1,1,1,0,0,false} });}
        catch(const std::invalid_argument&){caught=true;}assert(caught);
    std::cout<<"2044 exhaustive binary configurations, 1700 weighted oracles, sequential decoding and guard tests passed\n";
}
