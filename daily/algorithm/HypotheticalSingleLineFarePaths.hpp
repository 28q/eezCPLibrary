#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/HypotheticalSingleLineFarePaths.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/HypotheticalSingleLineFarePaths.hpp.html
#include "detail/TransportTree.hpp"
#include "../tree/OfflineLCA.hpp"
#include <array>
#include <map>
#include <utility>

namespace eez::daily {
struct HypotheticalSingleLineFarePaths {
    struct Query{int from,to,color;std::uint32_t replacement;};
    static std::vector<std::uint64_t> solve(std::span<const int> p,std::span<const int> color,std::span<const std::uint32_t> length,std::span<const Query> queries){
        using namespace transport_detail;Tree t(p);check(p.size()==color.size()&&p.size()==length.size());int q=size(queries.size());
        std::vector<std::pair<int,int>> ends;for(auto x:queries)ends.emplace_back(x.from,x.to);auto l=offline_lca(p,ends);
        std::vector<std::vector<std::pair<int,int>>> at(t.n);for(int i=0;i<q;++i){
            at[queries[i].from].emplace_back(i,0);at[queries[i].to].emplace_back(i,1);at[l[i]].emplace_back(i,2);}
        std::vector<std::array<U,3>> vals(q);std::map<int,std::pair<U,U>> f;U sum=0;std::vector<std::pair<int,bool>> stack{{t.root,false}};
        while(!stack.empty()){auto[u,exit]=stack.back();stack.pop_back();if(exit){if(p[u]>=0){auto &x=f[color[u]];--x.first;x.second-=length[u];sum-=length[u];}continue;}
            if(p[u]>=0){auto &x=f[color[u]];++x.first;x.second+=length[u];sum+=length[u];}
            for(auto [i,j]:at[u]){const auto [c,w]=f[queries[i].color];vals[i][j]=sum-w+c*queries[i].replacement;}
            stack.emplace_back(u,true);for(int v:t.child[u])stack.emplace_back(v,false);
        }
        std::vector<U> ans;for(auto[a,b,c]:vals)ans.push_back((a-c)+(b-c));return ans;
    }
};
} // namespace eez::daily
