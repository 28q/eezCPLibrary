#include "../fast/geometry/OrthogonalSegmentMatching.hpp"
#include <cassert>
#include <iostream>
#include <random>
using S=eez::fast::OrthogonalSegmentMatching;
using I=S::I64;using Hs=std::vector<S::Horizontal>;using Vs=std::vector<S::Vertical>;
static bool contact(S::Horizontal h,S::Vertical v){
    return h.l<=v.x && v.x<=h.r && v.b<=h.y && h.y<=v.t;
}
static int brute(const Hs& h,const Vs& v){
    std::vector<int> mate(v.size(),-1);
    std::vector<bool> seen(v.size());
    auto dfs=[&](auto&& dfs,int u)->bool{
        for(int j=0;j<int(v.size());++j)if(!seen[j] && contact(h[u],v[j])){
            seen[j]=true;
            if(mate[j]<0 || dfs(dfs,mate[j])){mate[j]=u;return true;}
        }
        return false;
    };
    int m=0;
    for(int u=0;u<int(h.size());++u){std::fill(seen.begin(),seen.end(),false);m+=dfs(dfs,u);}
    return m;
}
static void certificate(const Hs& h,const Vs& v,const S::Result& ans,int want,bool check_all=true){
    assert(ans.horizontal_mate.size()==h.size() && ans.vertical_mate.size()==v.size());
    assert(ans.size==want && ans.horizontal_cover.size()+ans.vertical_cover.size()==std::size_t(want));
    int cardinal=0;
    std::vector<bool> lc(h.size()),rc(v.size());
    for(int i:ans.horizontal_cover){assert(i>=0 && i<int(h.size()) && !lc[i]);lc[i]=true;}
    for(int i:ans.vertical_cover){assert(i>=0 && i<int(v.size()) && !rc[i]);rc[i]=true;}
    for(int i=0;i<int(h.size());++i){
        int j=ans.horizontal_mate[i];
        assert(j>=-1 && j<int(v.size()));
        if(j>=0){++cardinal;assert(ans.vertical_mate[j]==i && contact(h[i],v[j]));}
        if(check_all)for(int k=0;k<int(v.size());++k)if(contact(h[i],v[k]))assert(lc[i] || rc[k]);
    }
    for(int j=0;j<int(v.size());++j){
        int u=ans.vertical_mate[j];assert(u>=-1 && u<int(h.size()));
        if(u>=0)assert(ans.horizontal_mate[u]==j);
    }
    assert(cardinal==want);
}
static void check(const Hs& h,const Vs& v){
    int best=brute(h,v);
    certificate(h,v,S::solve(h,v,{0,3'000'000}),best);
    certificate(h,v,S::solve(h,v,{3,3'000'000}),best);
    certificate(h,v,S::solve(h,v),best);
}
int main(){
    std::mt19937_64 gen(1280849);
    for(int t=0;t<4600;++t){
        Hs h(gen()%30);Vs v(gen()%30);
        auto x=[&]()->I{
            if(t%13==0 && gen()%4==0)return gen()%2?INT64_MIN:INT64_MAX;
            return I(gen()%41)-20;
        };
        for(auto& p:h){I a=x(),b=x();p={std::min(a,b),std::max(a,b),x()};}
        for(auto& p:v){I a=x(),b=x();p={x(),std::min(a,b),std::max(a,b)};}
        if(t%5==0 && h.size()>1)h[0]=h[1];
        if(t%7==0 && v.size()>1)v[0]=v[1];
        check(h,v);
    }
    check(Hs{ {INT64_MIN,INT64_MAX,INT64_MIN},{INT64_MAX,INT64_MAX,0},
              {5,5,5},{5,5,5} },
          Vs{ {INT64_MIN,INT64_MIN,INT64_MAX},{INT64_MAX,0,0},{5,5,5} });
    check(Hs{},Vs{ {0,0,0} });check(Hs{ {0,0,0} },Vs{});
    check(Hs(60,{0,0,0}),Vs(51,{0,0,0}));
    {
        int n=9000;Hs h;Vs v;h.reserve(n);v.reserve(n);
        for(int i=0;i<n;++i){
            h.push_back(i==n-1?S::Horizontal{0,0,0}:S::Horizontal{i,i+1,0});v.push_back({i,0,0});
        }
        auto out=S::solve(h,v,{0,12'000'000});
        certificate(h,v,out,n,false);
        assert(int(out.horizontal_cover.size())==n && out.vertical_cover.empty());
    }
    bool bad=false;
    try{(void)S::solve(Hs{ {1,0,0} },Vs{});}catch(const std::invalid_argument&){bad=true;}
    assert(bad);bad=false;
    try{(void)S::solve(Hs{},Vs{ {0,1,0} });}catch(const std::invalid_argument&){bad=true;}
    assert(bad);bad=false;
    try{(void)S::solve(Hs(3,{0,0,0}),Vs(3,{0,0,0}),{1,5});}catch(const std::length_error&){bad=true;}
    assert(bad);
    certificate(Hs(3,{0,0,0}),Vs(3,{0,0,0}),S::solve(Hs(3,{0,0,0}),Vs(3,{0,0,0}),{9,0}),3);
    std::cout<<"4600 random cases x3 routes with full matching/cover proof, extrema and 9000-step alternating control passed\n";
}
