#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/DulmageMendelsohn.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/DulmageMendelsohn.hpp.html
#include "BipartiteMatching.hpp"
#include "StronglyConnectedComponents.hpp"
#include <cstddef>
#include <limits>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

struct DulmageMendelsohn {
    enum Kind { RightDeficient, Balanced, LeftDeficient };
    struct Block { Kind kind; std::vector<int> left,right; };
    std::vector<int> matching,left_block,right_block;
    std::vector<Block> blocks;
};

inline DulmageMendelsohn dulmage_mendelsohn(int nl,int nr,std::span<const std::pair<int,int>> edges) {
    if(nl<0 || nr<0) throw std::invalid_argument("negative bipartite size");
    if(nl>std::numeric_limits<int>::max()-nr-2) throw std::length_error("bipartite block size");
    const int n=nl+nr;
    const auto matching=bipartite_matching(nl,nr,edges);
    // Orient every edge L->R and add the reverse arcs of a maximum matching.
    std::vector<std::vector<int>> graph(n),reverse(n);
    auto arc=[&](int u,int v){graph[u].push_back(v);reverse[v].push_back(u);};
    for(auto [l,r]:edges) arc(l,nl+r);
    for(int e:matching.edge_ids) { auto [l,r]=edges[e];arc(nl+r,l); }
    std::vector<int> free_left,free_right;
    for(int l=0;l<nl;++l) if(matching.left_edge[l]<0) free_left.push_back(l);
    for(int r=0;r<nr;++r) if(matching.right_edge[r]<0) free_right.push_back(nl+r);
    auto reachable=[&](const auto& g,std::vector<int> seeds) {
        std::vector<bool> seen(n);
        for(int s:seeds) seen[s]=true;
        for(std::size_t i=0;i<seeds.size();++i) for(int v:g[seeds[i]]) if(!seen[v]) {
            seen[v]=true;seeds.push_back(v);
        }
        return seen;
    };
    auto left_deficient=reachable(graph,free_left);
    auto right_deficient=reachable(reverse,free_right);
    auto ids=scc_ids(graph);
    DulmageMendelsohn result{matching.edge_ids,std::vector<int>(nl),std::vector<int>(nr),{}};
    auto block=[&](DulmageMendelsohn::Kind kind) {
        int i=static_cast<int>(result.blocks.size());
        result.blocks.push_back({kind,{},{}});
        return i;
    };
    const int first=free_right.empty()?-1:block(DulmageMendelsohn::RightDeficient);
    std::vector<bool> is_core(ids.count);
    for(int v=0;v<n;++v)
        if(!left_deficient[v] && !right_deficient[v]) is_core[ids.id[v]]=true;
    std::vector<int> core(ids.count,-1);
    for(int c=0;c<ids.count;++c) if(is_core[c]) core[c]=block(DulmageMendelsohn::Balanced);
    const int last=free_left.empty()?-1:block(DulmageMendelsohn::LeftDeficient);
    for(int v=0;v<n;++v) {
        int i=left_deficient[v]?last:right_deficient[v]?first:core[ids.id[v]];
        if(v<nl) { result.left_block[v]=i;result.blocks[i].left.push_back(v); }
        else { result.right_block[v-nl]=i;result.blocks[i].right.push_back(v-nl); }
    }
    return result;
}

}  // namespace eez::daily
