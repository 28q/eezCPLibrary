#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ProperIntervalCrossingTree.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ProperIntervalCrossingTree.hpp.html
#include "detail/TransportTree.hpp"
#include "../data-structure/UnionFind.hpp"
#include <set>
#include <utility>

namespace eez::daily {
struct ProperIntervalCrossingTree {
    using Interval=std::pair<std::int64_t,std::int64_t>;
    static bool is_tree(std::vector<Interval> a){
        int n=transport_detail::size(a.size());transport_detail::check(n>0);std::set<std::int64_t>ends;
        for(auto[l,r]:a)transport_detail::check(l<r&&ends.insert(l).second&&ends.insert(r).second);
        std::sort(a.begin(),a.end());std::set<std::pair<std::int64_t,int>>open;UnionFind uf(n);
        for(int i=0;i<n;++i){auto[l,r]=a[i];while(!open.empty()&&open.begin()->first<l)open.erase(open.begin());
            for(auto it=open.begin();it!=open.end()&&it->first<r;++it)if(!uf.merge(i,it->second))return false;
            open.emplace(r,i);
        }
        return uf.component_count()==1;
    }
};
} // namespace eez::daily
