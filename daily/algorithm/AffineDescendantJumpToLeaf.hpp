#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AffineDescendantJumpToLeaf.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/AffineDescendantJumpToLeaf.hpp.html
#include "detail/TransportPreorder.hpp"
#include <optional>
#include <utility>

namespace eez::daily {
inline std::pair<std::vector<std::int64_t>,std::vector<int>> affine_descendant_jump_to_leaf(const std::vector<int>& p,const std::vector<std::int32_t>& a,const std::vector<std::int32_t>& b){
    using namespace transport_detail;Tree t(p);Preorder e(t);check(a.size()==p.size() && b.size()==p.size());using I=std::int64_t;
    U ma=0,mb=0;auto magnitude=[](I v){return U(v<0?-v:v);};for(int v=0;v<t.n;++v){ma=std::max(ma,magnitude(a[v]));mb=std::max(mb,magnitude(b[v]));}
    if(ma*mb>U(std::numeric_limits<I>::max())/U(t.n))throw std::overflow_error("affine fare bound");
    auto x=a;std::sort(x.begin(),x.end());x.erase(std::unique(x.begin(),x.end()),x.end());
    std::size_t base=1;while(base<p.size())base*=2;std::vector<std::size_t> root(2*base);
    struct Node{int line;std::size_t left=0,right=0;};std::vector<Node> hull{{-1,0,0}};
    std::vector<I> cost(t.n);std::vector<int> next(t.n,-1);
    auto value=[&](int line,std::int32_t at){return std::pair<I,int>{I(b[line])*at+cost[line],line};};
    auto put=[&](auto&& self,std::size_t node,std::size_t lo,std::size_t hi,int id)->std::size_t{
        if(node==0){hull.push_back({id,0,0});return hull.size()-1;}auto mid=lo+(hi-lo)/2;
        int cur=hull[node].line;if(value(id,x[mid])<value(cur,x[mid])){std::swap(id,cur);hull[node].line=cur;}
        if(hi-lo>1){if(value(id,x[lo])<value(cur,x[lo]))hull[node].left=self(self,hull[node].left,lo,mid,id);
            else if(value(id,x[hi-1])<value(cur,x[hi-1]))hull[node].right=self(self,hull[node].right,mid,hi,id);}
        return node;};
    for(auto it=t.order.rbegin();it!=t.order.rend();++it){int v=*it;auto at=std::size_t(std::lower_bound(x.begin(),x.end(),a[v])-x.begin());
        std::optional<std::pair<I,int>> best;auto probe=[&](std::size_t node){std::size_t lo=0,hi=x.size();
            while(node){auto val=value(hull[node].line,a[v]);if(!best || val<*best)best=val;if(hi-lo==1)break;
                auto mid=lo+(hi-lo)/2;if(at<mid){hi=mid;node=hull[node].left;}else{lo=mid;node=hull[node].right;}}};
        for(std::size_t l=base+e.first[v]+1,r=base+e.past[v];l<r;l/=2,r/=2){if(l%2)probe(root[l++]);if(r%2)probe(root[--r]);}
        if(best){cost[v]=best->first;next[v]=best->second;}
        for(auto i=base+e.first[v];i;i/=2)root[i]=put(put,root[i],0,x.size(),v);
    }
    return {std::move(cost),std::move(next)};
}
} // namespace eez::daily
