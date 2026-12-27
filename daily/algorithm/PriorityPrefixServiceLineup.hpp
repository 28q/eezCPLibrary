#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PriorityPrefixServiceLineup.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/PriorityPrefixServiceLineup.hpp.html
#include "detail/TransportTree.hpp"
#include "../graph/TopologicalSort.hpp"

namespace eez::daily {
struct PriorityPrefixServiceLineup {
    struct Result{std::size_t prefix;std::vector<int> order;};
    static Result solve(int n,const std::vector<std::vector<int>>&a){
        using transport_detail::check;check(n>=0);for(auto&r:a)for(int x:r)check(x>=0&&x<n);
        auto order=[&](std::size_t k,bool lex){std::vector<std::vector<int>>g(n);for(std::size_t i=0;i<k;++i)for(std::size_t j=1;j<a[i].size();++j)g[a[i][j-1]].push_back(a[i][j]);
            return topological_sort(g,lex);};
        std::size_t l=0,r=a.size();while(l<r){auto m=l+(r-l)/2+(r-l)%2;if(order(m,false).acyclic())l=m;else r=m-1;}
        return {l,order(l,true).order};
    }
};
} // namespace eez::daily
