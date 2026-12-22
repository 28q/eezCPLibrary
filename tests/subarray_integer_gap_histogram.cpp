#include "../fast/data-structure/SubarrayIntegerGapHistogram.hpp"
#include <cassert>
#include <iostream>
#include <random>
#include <set>
using S=eez::fast::SubarrayIntegerGapHistogram;
using I=S::I64;using W=S::Wide;using V=std::vector<I>;
static V brute(const V& a,int k,S::Options o){
    V out(std::size_t(k)+1);
    int n=int(a.size());
    for(int l=0;l<n;++l){
        std::set<I> vals;
        for(int r=l;r<n && r-l<o.max_length;++r){
            vals.insert(a[r]);
            int len=r-l+1, d=int(vals.size());
            if(len>=o.min_length && len-d<=o.max_duplicate_surplus){
                W gap=W(*vals.rbegin())-*vals.begin()+1-d;
                if(gap<=k)++out[int(gap)];
            }
        }
    }
    return out;
}
static void check(const V& a,int k,S::Options o={}){
    assert(S::solve(a,k,o)==brute(a,k,o));
}
static I length_count(int n,int l,int u){
    if(u<l)return 0;
    return I(u-l+1)*(2*I(n)+2-l-u)/2;
}
int main(){
    for(int n=0,p=1;n<=7;++n,p*=3)for(int idx=0;idx<p;++idx){
        V a(n);int z=idx;
        for(auto& x:a){x=z%3==2?5:z%3;z/=3;}
        check(a,4);
        check(a,4,{2,5,1});
    }
    std::mt19937_64 rng(1228741);
    for(int j=0;j<2600;++j){
        int n=(j%6==0 ? 1 : j%3==0 ? 40 : 65)+rng()%49;
        int amax=j%5==0?2:j%5==1?12:j%5==2?15:43;
        V a(n);
        for(auto& v:a) v=I(rng()%amax)-amax/2;
        if(j%7==0){a[0]=INT64_MIN;a[n-1]=INT64_MAX;}
        if(j%11==0)for(int i=0;i<n;++i)a[i]=I(i)*1009;
        int l=1+rng()%20,u=l+rng()%52,d=rng()%60,k=rng()%17;
        if(j%4==0){l=1;u=INT32_MAX;d=INT32_MAX;}
        if(j%9==0)u=std::max(l,13);
        check(a,k,{l,u,d});
    }
    int n=85000;V a(n,7);
    assert(S::solve(a,3)==V({I(n)*(n+1)/2,0,0,0}));
    assert(S::solve(a,3,{5,19,11})==V({length_count(n,5,12),0,0,0}));
    std::iota(a.begin(),a.end(),I(-2000000000000));
    assert(S::solve(a,2)==V({I(n)*(n+1)/2,0,0}));
    std::reverse(a.begin(),a.end());
    assert(S::solve(a,2,{9,1050,0})==V({length_count(n,9,1050),0,0}));
    for(int i=0;i<n;++i)a[i]=INT64_MIN+I(i)*1000000;
    a[n-1]=INT64_MAX;
    assert(S::solve(a,8)[0]==n);
    assert(S::solve(a,0,{2,INT32_MAX,0})[0]==0);
    assert(S::solve(V{0,2,1},2)==V({5,1,0}));
    assert(S::solve(V{INT64_MIN,INT64_MAX},1)==V({2,0}));
    assert(S::solve(V{0,1},2,{3,5,9})==V({0,0,0}));
    auto length_error=[](const V& v,int k,S::Options o){
        bool ok=false;
        try{(void)S::solve(v,k,o);}catch(const std::length_error&){ok=true;}
        assert(ok);
    };
    length_error(a,13,{1,INT32_MAX,INT32_MAX,13});
    length_error(a,3,{1,INT32_MAX,INT32_MAX,50});
    length_error(V{4},INT32_MAX,{});
    bool invalid=false;
    try{(void)S::solve(V{},0,{3,2,-1});}catch(const std::invalid_argument&){invalid=true;}
    assert(invalid);
    std::cout<<"6560 ternary configurations, 2600 independent set oracles, and large/width/guard cases passed\n";
}
