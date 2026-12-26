#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/HeaviestChildTreePromotions.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/HeaviestChildTreePromotions.hpp.html
#include "detail/TransportTree.hpp"
#include <set>
#include <utility>

namespace eez::daily {
class HeaviestChildTreePromotions{
    int root_;std::vector<int>p,sz;std::vector<std::int64_t>sum;std::vector<std::set<std::pair<int,int>>>children;
    void valid(int v)const{transport_detail::check(v>=0&&static_cast<std::size_t>(v)<p.size());}
public:
    HeaviestChildTreePromotions(const std::vector<int>&parent,const std::vector<std::int32_t>&weight)
        :root_(-1),p(parent),sz(parent.size(),1),sum(weight.begin(),weight.end()),children(parent.size()){
        using namespace transport_detail;check(parent.size()==weight.size());if(parent.empty())return;Tree t(parent);root_=t.root;
        for(auto it=t.order.rbegin();it!=t.order.rend();++it){int v=*it;if(p[v]>=0){sz[p[v]]+=sz[v];sum[p[v]]+=sum[v];children[p[v]].emplace(-sz[v],v);}}}
    int root()const{return root_;}
    int parent_of(int v)const{valid(v);return p[v];}
    int subtree_size(int v)const{valid(v);return sz[v];}
    std::int64_t subtree_weight(int v)const{valid(v);return sum[v];}
    int promote(int v){valid(v);if(children[v].empty())return -1;int u=children[v].begin()->second,par=p[v];
        children[v].erase(children[v].begin());if(par>=0)children[par].erase({-sz[v],v});
        int whole=sz[v];auto mass=sum[v];sz[v]-=sz[u];sum[v]-=sum[u];sz[u]=whole;sum[u]=mass;
        p[u]=par;p[v]=u;children[u].emplace(-sz[v],v);if(par<0)root_=u;else children[par].emplace(-sz[u],u);return u;}
};
} // namespace eez::daily
