#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ComplementPairErasure.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ComplementPairErasure.hpp.html
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
// Delete adjacent pairs whose values sum to h. Returned pairs are original IDs.
inline std::optional<std::vector<std::pair<std::size_t,std::size_t>>> complement_pair_erasure(
        std::span<const int> p,std::span<const int> q,std::int64_t h){
    if(q.size()>p.size() || (p.size()-q.size())%2)return std::nullopt;
    std::map<std::pair<std::size_t,int>,std::size_t> trie;
    std::vector<std::pair<std::size_t,int>> node(1);
    auto next=[&](std::size_t s,int x){
        if(s && std::int64_t(node[s].second)+x==h)return node[s].first;
        auto key=std::pair{s,x};auto [it,fresh]=trie.emplace(key,node.size());
        if(fresh)node.push_back(key);
        return it->second;
    };
    std::vector<std::size_t> before(p.size()+1);
    for(std::size_t i=0;i<p.size();++i)before[i+1]=next(before[i],p[i]);
    std::vector<bool> keep(p.size());std::size_t pos=0,state=0;
    for(int x:q){
        while(pos<p.size() && (p[pos]!=x || before[pos]!=state))++pos;
        if(pos==p.size())return std::nullopt;
        keep[pos++]=true;state=next(state,x);
    }
    if(before.back()!=state)return std::nullopt;
    std::vector<std::pair<std::size_t,std::size_t>> ans;
    std::vector<std::size_t> stack;
    for(std::size_t i=0;i<p.size();++i){
        if(keep[i]){stack.clear();continue;}
        if(!stack.empty() && std::int64_t(p[stack.back()])+p[i]==h){
            ans.emplace_back(stack.back(),i);stack.pop_back();
        }else stack.push_back(i);
    }
    return ans;
}
}  // namespace eez::daily
