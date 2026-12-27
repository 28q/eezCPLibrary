#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SingleCompanyConnectivityCounts.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SingleCompanyConnectivityCounts.hpp.html
#include "detail/TransportTree.hpp"
#include "../data-structure/UnionFind.hpp"
#include <cmath>
#include <map>
#include <utility>

namespace eez::daily {
struct SingleCompanyConnectivityCounts {
    using Pair=std::pair<int,int>;struct Road{int a,b,company;};
    static std::vector<int> count(int n,std::span<const Road> roads,std::span<const Pair> query){
        using namespace transport_detail;check(n>=0);(void)size(roads.size());std::map<int,std::vector<Pair>> groups;std::map<Pair,int> answers;
        for(auto[u,v,c]:roads){check(0<=u&&u<n&&0<=v&&v<n);groups[c].emplace_back(u,v);}auto key=[&](int u,int v){return Pair{std::min(u,v),std::max(u,v)};};
        for(auto[u,v]:query){check(0<=u&&u<n&&0<=v&&v<n&&u!=v);answers.emplace(key(u,v),0);}
        auto threshold=std::size_t(std::sqrt(double(roads.size())))+1;for(auto&[c,e]:groups){(void)c;std::vector<int> vs;for(auto[u,v]:e){vs.push_back(u);vs.push_back(v);}
            std::sort(vs.begin(),vs.end());vs.erase(std::unique(vs.begin(),vs.end()),vs.end());UnionFind uf(size(vs.size()));
            auto idx=[&](int u){auto it=std::lower_bound(vs.begin(),vs.end(),u);return it!=vs.end()&&*it==u?int(it-vs.begin()):-1;};
            for(auto[u,v]:e)uf.merge(idx(u),idx(v));
            if(e.size()<=threshold){std::vector<std::vector<int>>members(vs.size());for(std::size_t i=0;i<vs.size();++i)members[uf.leader(int(i))].push_back(vs[i]);
                for(auto&v:members)for(std::size_t i=0;i<v.size();++i)for(std::size_t j=0;j<i;++j){auto it=answers.find({v[j],v[i]});if(it!=answers.end())++it->second;}}
            else{for(auto&[p,a]:answers){int u=idx(p.first),v=idx(p.second);if(u>=0&&v>=0&&uf.same(u,v))++a;}}}
        std::vector<int>r;for(auto[u,v]:query)r.push_back(answers.at(key(u,v)));
        return r;
    }
};
} // namespace eez::daily
