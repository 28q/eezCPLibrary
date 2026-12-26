// https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationOrderOptimization.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationOrderOptimization.hpp
#pragma once
#include "detail/PermutationInput.hpp"
#include "../data-structure/FenwickTree.hpp"
#include <algorithm>
#include <cstdint>
#include <deque>
#include <optional>
#include <vector>

namespace eez::daily::arrangement {
struct ConsecutiveValueSpan {int width,first_value;Interval interval;};
// Choose k consecutive labels, minimize the span (max position-min position).
inline std::optional<ConsecutiveValueSpan> minimum_consecutive_value_span(const std::vector<int>& p,int k) {
    detail::permutation(p);int n=int(p.size());
    if(k<=0||k>n) return std::nullopt;
    std::vector<int> pos(n);
    for(int i=0;i<n;++i) pos[p[i]]=i;
    std::deque<int> low,high;ConsecutiveValueSpan best{n,-1,{0,0}};
    for(int v=0;v<n;++v) {
        while(!low.empty()&&low.front()<=v-k) low.pop_front();
        while(!high.empty()&&high.front()<=v-k) high.pop_front();
        while(!low.empty()&&pos[low.back()]>pos[v]) low.pop_back();
        while(!high.empty()&&pos[high.back()]<pos[v]) high.pop_back();
        low.push_back(v);high.push_back(v);
        if(v+1>=k) {
            int l=pos[low.front()],r=pos[high.front()],w=r-l;
            if(w<best.width) best={w,v-k+1,{l,r+1}};
        }
    }
    return best;
}

struct TwoLISOrder {int score;std::vector<int> column_order;};
// A,B permutations of [0,N); reorder both rows by one common column order.
inline TwoLISOrder maximum_common_column_lis_sum(const std::vector<int>& a,const std::vector<int>& b) {
    if(a.size()!=b.size()) throw std::invalid_argument("row size");
    detail::permutation(a);detail::permutation(b);int n=int(a.size());
    std::vector<int> pos(n),tails;
    for(int i=0;i<n;++i)pos[a[i]]=i;
    for(int i:pos) {
        auto it=std::lower_bound(tails.begin(),tails.end(),b[i]);
        if(it==tails.end()) tails.push_back(b[i]); else *it=b[i];
    }
    return {n+int(tails.size()),std::move(pos)};
}

struct DivisibleSubsequencePlan {std::vector<Swap> positions;};
// Equal-length subsequences such that (Q[j]+1) is a multiple of (P[i]+1).
inline DivisibleSubsequencePlan longest_divisible_permutation_subsequence(
        const std::vector<int>& p,const std::vector<int>& q) {
    if(p.size()!=q.size()) throw std::invalid_argument("permutation lengths");
    detail::permutation(p);detail::permutation(q);int n=int(p.size());
    struct Node {int i,j;std::size_t previous;};
    const std::size_t none=std::size_t(-1);
    std::vector<Node> nodes;std::vector<int> tails;std::vector<std::size_t> tail_nodes;
    std::vector<int> pos(n),current;
    for(int j=0;j<n;++j)pos[q[j]]=j;
    for(int i=0;i<n;++i) {
        current.clear();int a=p[i]+1;
        for(int x=a;x<=n;x+=a) current.push_back(pos[x-1]);
        std::sort(current.rbegin(),current.rend());
        for(int j:current) {
            auto it=std::lower_bound(tails.begin(),tails.end(),j);
            std::size_t len=std::size_t(it-tails.begin()),id=nodes.size();
            nodes.push_back({i,j,len?tail_nodes[len-1]:none});
            if(it==tails.end()){tails.push_back(j);tail_nodes.push_back(id);}
            else {*it=j;tail_nodes[len]=id;}
        }
    }
    DivisibleSubsequencePlan out;
    if(!tail_nodes.empty()) {
        for(std::size_t k=tail_nodes.back();k!=none;k=nodes[k].previous)
            out.positions.emplace_back(nodes[k].i,nodes[k].j);
        std::reverse(out.positions.begin(),out.positions.end());
    }
    return out;
}

struct RankedReversalOutcome {std::vector<int> permutation;Interval interval;};
// Sort the results of all N(N+1)/2 nonempty reversed intervals, including
// N copies of the identity (length 1). rank is zero-based.
inline std::optional<RankedReversalOutcome> ranked_single_reversal(std::vector<int> p,std::uint64_t rank) {
    detail::permutation(p);int n=int(p.size());
    auto total=std::uint64_t(n)*(n+1)/2;
    if(rank>=total) return std::nullopt;
    FenwickTree<int> suffix(n);std::vector<int> lower(n),pos(n);
    std::uint64_t low_total=0;
    for(int i=n-1;i>=0;--i) {
        pos[p[i]]=i;lower[i]=suffix.prefix_sum(p[i]);low_total+=lower[i];suffix.add(p[i],1);
    }
    if(rank>=low_total&&rank<low_total+std::uint64_t(n)) {
        int i=int(rank-low_total);return RankedReversalOutcome{std::move(p),{i,i+1}};
    }
    int l=-1,rank_inside=0;
    if(rank<low_total) {
        for(int i=0;i<n;++i) {
            if(rank<std::uint64_t(lower[i])){l=i;rank_inside=int(rank);break;}
            rank-=std::uint64_t(lower[i]);
        }
    } else {
        rank-=low_total+std::uint64_t(n);
        for(int i=n-1;i>=0;--i) {
            int higher=n-i-1-lower[i];
            if(rank<std::uint64_t(higher)){l=i;rank_inside=lower[i]+int(rank);break;}
            rank-=std::uint64_t(higher);
        }
    }
    std::vector<int> present(n);
    for(int i=l+1;i<n;++i) present[p[i]]=1;
    FenwickTree<int> choices(std::move(present));
    int value=int(choices.lower_bound(rank_inside+1)),r=pos[value];
    std::reverse(p.begin()+l,p.begin()+r+1);
    return RankedReversalOutcome{std::move(p),{l,r+1}};
}
} // namespace eez::daily::arrangement
