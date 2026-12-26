// https://28q.github.io/eezCPLibrary/daily/algorithm/SmallPermutationMoveDistances.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SmallPermutationMoveDistances.hpp
#pragma once
#include "detail/PermutationInput.hpp"
#include <algorithm>
#include <cstdint>
#include <optional>
#include <queue>
#include <unordered_map>
#include <vector>

namespace eez::daily::arrangement {
namespace small_move_detail {
using Code=std::uint64_t;
inline Code encode(const std::vector<int>& p) {
    detail::permutation(p);int n=int(p.size());
    if(n>9)throw std::length_error("exact small permutation move distance N>9");
    Code out=0;for(int i=0;i<n;++i)out|=Code(p[i])<<(4*i);return out;
}
inline Code exchange(Code x,int i,int j) {
    Code d=((x>>(4*i))^(x>>(4*j)))&15;
    return x^(d<<(4*i))^(d<<(4*j));
}
struct Parent {Code prev;unsigned move;};
inline std::vector<unsigned> path(Code from,Code to,const std::unordered_map<Code,Parent>& parents) {
    std::vector<unsigned> moves;
    for(;from!=to;to=parents.at(to).prev)moves.push_back(parents.at(to).move);
    std::reverse(moves.begin(),moves.end());return moves;
}
} // namespace small_move_detail

struct WeightedBoundarySwapPlan {std::uint64_t cost;std::vector<int> swaps;};
// Adjacent exchange of i,i+1 costs price[i], independent of the current labels.
inline WeightedBoundarySwapPlan weighted_boundary_adjacent_swap_distance(const std::vector<int>& a,
        const std::vector<int>& b,const std::vector<std::uint32_t>& price) {
    using namespace small_move_detail;
    if(a.size()!=b.size()||price.size()!=(a.empty()?0:a.size()-1))throw std::invalid_argument("boundary cost shape");
    Code s=encode(a),t=encode(b);int n=int(a.size());
    using Pair=std::pair<Code,Code>;std::priority_queue<Pair,std::vector<Pair>,std::greater<Pair>> q;
    std::unordered_map<Code,Code> dist;std::unordered_map<Code,Parent> parent;
    q.emplace(0,s);dist[s]=0;
    while(!q.empty()) {
        auto [d,x]=q.top();q.pop();if(d!=dist.at(x))continue;if(x==t){auto moves=path(s,t,parent);return {d,std::vector<int>(moves.begin(),moves.end())};}
        for(int i=0;i<n-1;++i){
            Code y=exchange(x,i,i+1),nd=d+price[i];auto it=dist.find(y);
            if(it==dist.end()||nd<it->second){dist[y]=nd;parent[y]={x,unsigned(i)};q.emplace(nd,y);}
        }
    }
    throw std::logic_error("adjacent exchanges are connected");
}

// Each round swaps any nonempty set of vertex-disjoint ADJACENT pairs.
inline std::vector<std::vector<int>> minimum_parallel_adjacent_swap_rounds(const std::vector<int>& a,
        const std::vector<int>& b) {
    using namespace small_move_detail;
    if(a.size()!=b.size())throw std::invalid_argument("parallel round shape");
    Code s=encode(a),t=encode(b);int n=int(a.size());
    if(s==t)return {};
    std::vector<unsigned> matchings;
    for(unsigned m=1;m<(1U<<(n-1));++m)if(!(m&(m<<1)))matchings.push_back(m);
    std::unordered_map<Code,Parent> parent;std::vector<Code> q{s};parent[s]={s,0};
    for(std::size_t h=0;h<q.size();++h) {
        Code x=q[h];if(x==t)break;
        for(unsigned m:matchings){Code y=x;for(int i=0;i<n-1;++i)if(m&(1U<<i))y=exchange(y,i,i+1);
            if(parent.try_emplace(y,Parent{x,m}).second)q.push_back(y);
        }
    }
    auto masks=path(s,t,parent);std::vector<std::vector<int>> ans;
    for(unsigned m:masks){std::vector<int> round;for(int i=0;i<n-1;++i)if(m&(1U<<i))round.push_back(i);ans.push_back(std::move(round));}
    return ans;
}

// Each reversal must have exactly K consecutive positions. Return shortest plan,
// or nullopt when the fixed operation cannot reach the target.
inline std::optional<std::vector<int>> minimum_fixed_width_reversals(const std::vector<int>& a,
        const std::vector<int>& b,int k) {
    using namespace small_move_detail;
    if(a.size()!=b.size())throw std::invalid_argument("fixed reversal shape");
    Code s=encode(a),t=encode(b);int n=int(a.size());
    if(k<1||k>n)throw std::invalid_argument("fixed reversal width");
    if(s==t)return std::vector<int>{};
    std::unordered_map<Code,Parent> parent;std::vector<Code> q{s};parent[s]={s,0};
    for(std::size_t h=0;h<q.size();++h) {
        Code x=q[h];if(x==t){auto moves=path(s,t,parent);return std::vector<int>(moves.begin(),moves.end());}
        for(int l=0;l+k<=n;++l){Code y=x;for(int i=0;i<k/2;++i)y=exchange(y,l+i,l+k-1-i);
            if(parent.try_emplace(y,Parent{x,unsigned(l)}).second)q.push_back(y);
        }
    }
    return std::nullopt;
}
} // namespace eez::daily::arrangement
