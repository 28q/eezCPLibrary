#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoStrideAncestorPaintingExpectation.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoStrideAncestorPaintingExpectation.hpp.html
#include "detail/TransportTree.hpp"
#include <utility>

namespace eez::daily {
struct TwoStrideAncestorPaintingExpectation {
    static std::vector<int> visits(const std::vector<int>& p,int step) {
        using namespace transport_detail;Tree t(p);check(step>0);std::vector<int>ancestor(t.n,-1),path,counts(t.n,1);
        std::vector<std::pair<int,bool>>stack{{t.root,false}};while(!stack.empty()){auto[v,end]=stack.back();stack.pop_back();if(end){path.pop_back();continue;}
            if(t.depth[v]>=step)ancestor[v]=path[t.depth[v]-step];
            path.push_back(v);stack.emplace_back(v,true);for(int u:t.child[v])stack.emplace_back(u,false);}
        for(auto it=t.order.rbegin();it!=t.order.rend();++it)if(ancestor[*it]>=0)counts[ancestor[*it]]+=counts[*it];
        return counts;
    }
    static long double expected(const std::vector<int>& p,int a,int b) {
        auto x=visits(p,a),y=visits(p,b);long double n=p.size(),ans=0;
        for(std::size_t i=0;i<x.size();++i){long double px=x[i]/n,py=y[i]/n;ans+=px+py*(1-px);}return ans;
    }
};
} // namespace eez::daily
