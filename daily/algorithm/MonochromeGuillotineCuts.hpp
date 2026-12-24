#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MonochromeGuillotineCuts.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/MonochromeGuillotineCuts.hpp.html
#include "detail/grid_operation_base.inc"
namespace eez::daily::board {
struct GuillotineCut{int top,left,bottom,right;bool horizontal;int boundary;};
enum class CutVerdict{solved,state_limit};
struct GuillotinePlan{CutVerdict verdict;std::vector<GuillotineCut> cuts;};
// Cut one current rectangular piece across completely. Terminal pieces must be monochrome.
inline GuillotinePlan monochrome_guillotine_cuts(const Matrix& q,std::size_t max_states=1000000){
    auto [h,w]=detail::shape(q);if(!h||!w)return {CutVerdict::solved,{}};
    bool same=true;for(auto const& r:q)for(auto v:r)if(v!=q[0][0])same=false;
    if(same)return {CutVerdict::solved,{}};
    using U=std::uint64_t;auto count=[](int n){return U(n)*(n+U(1))/2;};auto hr=count(h),wc=count(w);
    if(hr>max_states/wc)return {CutVerdict::state_limit,{}};
    auto id=[](int n,int a,int b){return U(a)*(2*U(n)-a+1)/2+(b-a-1);};
    auto ix=[&](int t,int l,int b,int r){return static_cast<std::size_t>(id(h,t,b)*wc+id(w,l,r));};
    using G=std::vector<std::vector<int>>;G dh(h,std::vector<int>(w)),dv=dh;
    for(int i=0;i<h;++i){int x=0,y=0;for(int j=0;j<w;++j){x+=(i&&q[i][j]!=q[i-1][j]);y+=(j&&q[i][j]!=q[i][j-1]);dh[i][j]=x+(i?dh[i-1][j]:0);dv[i][j]=y+(i?dv[i-1][j]:0);}}
    auto rect=[](const G& v,int t,int l,int b,int r){if(t==b||l==r)return false;
        auto pref=[&](int y,int x)->std::int64_t{return y&&x?v[y-1][x-1]:0;};return pref(b,r)-pref(t,r)-pref(b,l)+pref(t,l)!=0;};
    struct Node{int cost,cut;};std::vector<Node> dp(static_cast<std::size_t>(hr*wc));
    for(int a=1;a<=h;++a)for(int b=1;b<=w;++b)for(int t=0;t<=h-a;++t)for(int l=0;l<=w-b;++l){
        int y=t+a,x=l+b;auto& n=dp[ix(t,l,y,x)];if(!rect(dh,t+1,l,y,x)&&!rect(dv,t,l+1,y,x))continue;
        n.cost=std::numeric_limits<int>::max();
        for(int k=t+1;k<y;++k){int z=1+dp[ix(t,l,k,x)].cost+dp[ix(k,l,y,x)].cost;if(z<n.cost)n={z,k};}
        for(int k=l+1;k<x;++k){int z=1+dp[ix(t,l,y,k)].cost+dp[ix(t,k,y,x)].cost;if(z<n.cost)n={z,-k};}
    }
    struct Box{int t,l,b,r;};std::vector<Box> todo{{0,0,h,w}};GuillotinePlan out{CutVerdict::solved,{}};
    while(!todo.empty()){auto [t,l,b,r]=todo.back();todo.pop_back();int k=dp[ix(t,l,b,r)].cut;if(!k)continue;
        out.cuts.push_back({t,l,b,r,k>0,std::abs(k)});if(k>0){todo.push_back({k,l,b,r});todo.push_back({t,l,k,r});}else {k=-k;todo.push_back({t,k,b,r});todo.push_back({t,l,b,k});}}
    return out;
}
}
