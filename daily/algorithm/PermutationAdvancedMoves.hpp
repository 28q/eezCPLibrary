// https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationAdvancedMoves.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationAdvancedMoves.hpp
#pragma once
#include "detail/PermutationInput.hpp"
#include "InversionCount.hpp"
#include "../data-structure/LazySegmentTree.hpp"
#include <algorithm>
#include <cstdint>
#include <map>
#include <numeric>
#include <optional>
#include <set>
#include <vector>

namespace eez::daily::arrangement {
// Inversions may be swapped at ANY distance, always in the decreasing direction.
inline bool arbitrary_inversion_swaps_reachable(const std::vector<int>& p,const std::vector<int>& q) {
    if(p.size()!=q.size()) return false;
    detail::permutation(p);detail::permutation(q);int n=int(p.size());
    auto tree=eez::daily::make_lazy_segment_tree<int>(std::vector<int>(n),n+1,
        [](int a,int b){return std::min(a,b);},[](int f,int s){return s+f;},[](int a,int b){return a+b;});
    for(int i=0;i<n;++i) {
        tree.apply(q[i],n,1);tree.apply(p[i],n,-1);
        if(tree.all_fold()<0) return false;
    }
    return true;
}
struct ArbitraryInversionSwapPlan {bool reachable,complete;std::vector<Swap> moves;};
inline ArbitraryInversionSwapPlan arbitrary_inversion_swap_plan(std::vector<int> p,const std::vector<int>& q,
        std::size_t move_budget=1000000) {
    if(!arbitrary_inversion_swaps_reachable(p,q)) return {false,true,{}};
    std::vector<Swap> moves;int n=int(p.size());
    for(int i=0;i<n;++i) while(p[i]!=q[i]) {
        if(moves.size()>=move_budget) return {true,false,std::move(moves)};
        int j=i+1;
        while(j<n&&(p[j]<q[i]||p[j]>=p[i])) ++j;
        if(j==n) throw std::logic_error("inversion swap invariant");
        std::swap(p[i],p[j]);moves.emplace_back(i,j);
    }
    return {true,true,std::move(moves)};
}

// A location can participate only while its current token weighs less than cap[i].
inline std::optional<std::vector<Swap>> minimum_capacity_guarded_sort(std::vector<int> p,
        const std::vector<int>& cap,const std::vector<int>& weight) {
    detail::permutation(p);int n=int(p.size());
    if(cap.size()!=p.size()||weight.size()!=p.size()) throw std::invalid_argument("capacity shape");
    std::vector<int> pos(n),order(n);std::iota(order.begin(),order.end(),0);
    for(int i=0;i<n;++i) {
        if(p[i]!=i&&weight[p[i]]>=cap[i]) return std::nullopt;
        pos[p[i]]=i;
    }
    std::sort(order.begin(),order.end(),[&](int i,int j){return cap[i]<cap[j];});
    std::vector<Swap> ops;
    for(int i:order) if(p[i]!=i) {
        int j=pos[i],x=p[i];std::swap(p[i],p[j]);pos[i]=i;pos[x]=j;ops.emplace_back(i,j);
    }
    return ops;
}

// At step t insert the chosen zero-based position j itself at position j.
inline std::optional<std::vector<int>> position_valued_insertion_history(const std::vector<int>& goal) {
    int n=detail::size(goal.size());using X=std::pair<int,int>;
    std::vector<X> data;data.reserve(n);
    for(int i=0;i<n;++i) {
        if(goal[i]<0||goal[i]>i) return std::nullopt;
        data.emplace_back(goal[i]-i,i);
    }
    const X dead{-2*n-1,-1};
    auto tree=eez::daily::make_lazy_segment_tree<int>(std::move(data),dead,
        [](X a,X b){return std::max(a,b);},[](int f,X s){s.first+=f;return s;},[](int a,int b){return a+b;});
    std::vector<int> ops;
    for(int t=0;t<n;++t) {
        auto [d,i]=tree.all_fold();
        if(d!=0||i<0) return std::nullopt;
        ops.push_back(goal[i]);tree.set(i,dead);tree.apply(i+1,n,1);
    }
    std::reverse(ops.begin(),ops.end());return ops;
}

// Select l<r with equal endpoint VALUES; rotate [l,r] left by one.
inline bool equal_endpoint_left_rotations_reachable(const std::vector<int>& a,const std::vector<int>& b) {
    if(a.size()!=b.size()) return false;
    int n=detail::size(a.size()),i=n-1,j=n-1;
    std::map<int,int> reserve;
    while(i>=0) {
        if(j>=0&&a[i]==b[j]) {--i;--j;}
        else if(j>=0&&j+1<n&&b[j]==b[j+1]) {++reserve[b[j]];--j;}
        else if(reserve[a[i]]>0) {--reserve[a[i]];--i;}
        else return false;
    }
    return j<0;
}

struct DisjointSwapLexOrder {std::vector<int> permutation;std::vector<Swap> swaps;};
// At most k arbitrary swaps and no position may participate twice.
inline DisjointSwapLexOrder least_permutation_disjoint_swap_budget(std::vector<int> p,std::uint64_t k) {
    detail::permutation(p);int n=int(p.size());std::vector<int> pos(n);
    std::vector<unsigned char> used(n);std::set<int> avail;std::vector<Swap> ops;
    for(int i=0;i<n;++i){pos[p[i]]=i;avail.insert(i);}
    for(int i=0;i<n;++i) if(!used[i]) {
        int x=p[i],v=*avail.begin();
        if(k&&v<x) {
            int j=pos[v];used[j]=1;std::swap(p[i],p[j]);ops.emplace_back(i,j);avail.erase(v);--k;
        }
        avail.erase(x);
    }
    return {std::move(p),std::move(ops)};
}

struct ArbitraryLexBoundPlan {std::vector<int> result;std::vector<Swap> swaps;};
// Minimum arbitrary swaps to make p lexicographically strictly smaller than q.
inline std::optional<ArbitraryLexBoundPlan> minimum_arbitrary_swaps_below_lex_bound(
        std::vector<int> p,const std::vector<int>& q) {
    if(p.size()!=q.size()) return std::nullopt;
    detail::permutation(p);detail::permutation(q);int n=int(p.size());
    std::vector<int> pos(n),start(n),end(n);std::iota(start.begin(),start.end(),0);end=start;
    std::set<int> unused;
    for(int i=0;i<n;++i){pos[p[i]]=i;unused.insert(i);}
    int cost=0,best=n+1,cut=-1,want=-1;
    // Earlier fixed targets are directed arcs from original token positions to
    // their required destinations. Open paths have unique free head and tail.
    for(int i=0;i<n;++i) {
        int close_value=p[end[i]];
        if(close_value<q[i]) {
            if(cost<best){best=cost;cut=i;want=close_value;}
        } else if(!unused.empty()&&*unused.begin()<q[i]&&cost+1<best) {
            best=cost+1;cut=i;want=*unused.begin();
        }
        int src=pos[q[i]],tail=end[i];
        if(src!=tail) {
            ++cost; int head=start[src];end[head]=tail;start[tail]=head;
        }
        unused.erase(q[i]);
    }
    if(cut<0) return std::nullopt;
    std::vector<Swap> ops;
    for(int i=0;i<=cut;++i) {
        int v=i==cut?want:q[i];
        if(p[i]!=v) {
            int j=pos[v],old=p[i];std::swap(p[i],p[j]);pos[v]=i;pos[old]=j;ops.emplace_back(i,j);
        }
    }
    return ArbitraryLexBoundPlan{std::move(p),std::move(ops)};
}

// Binary input, arbitrary swaps; each operation crosses any pair of positions.
inline std::optional<std::vector<Swap>> minimum_binary_alternating_arbitrary_swaps(const std::vector<int>& a) {
    int n=detail::size(a.size());for(int x:a)if(x!=0&&x!=1)throw std::invalid_argument("binary sequence");
    std::optional<std::vector<Swap>> best;
    for(int bit:{0,1}) {
        std::vector<int> wrong[2];
        for(int i=0;i<n;++i) if(a[i]!=(bit^(i&1))) wrong[a[i]].push_back(i);
        if(wrong[0].size()!=wrong[1].size()) continue;
        std::vector<Swap> moves;
        for(std::size_t j=0;j<wrong[0].size();++j)moves.emplace_back(wrong[0][j],wrong[1][j]);
        if(!best||moves.size()<best->size()) best=std::move(moves);
    }
    return best;
}

struct WeightedReinsertionSort {
    std::int64_t cost;
    std::vector<int> kept; // increasing VALUES which never move
};
inline WeightedReinsertionSort minimum_weighted_reinsertion_sort(const std::vector<int>& p,
        const std::vector<int>& any,const std::vector<int>& front,const std::vector<int>& back) {
    detail::permutation(p);int n=int(p.size());
    if(any.size()!=p.size()||front.size()!=p.size()||back.size()!=p.size()) throw std::invalid_argument("cost shape");
    std::vector<int> pos(n),parent(n,-1);
    std::vector<std::int64_t> pref(n+1),left(n+1),right(n+1),dp(n);
    for(int i=0;i<n;++i) {
        if(any[i]<0||front[i]<0||back[i]<0) throw std::invalid_argument("negative movement cost");
        pos[p[i]]=i;pref[i+1]=pref[i]+any[i];left[i+1]=left[i]+std::min(any[i],front[i]);
    }
    for(int i=n-1;i>=0;--i)right[i]=right[i+1]+std::min(any[i],back[i]);
    if(!n)return {0,{}};
    using Entry=std::pair<std::int64_t,int>;
    const Entry inf{std::int64_t(1)<<60,-1};
    auto op=[](Entry a,Entry b){return std::min(a,b);};
    eez::daily::SegmentTree<Entry,decltype(op)> tree(n,inf,op);
    std::int64_t best=inf.first;int finish=-1;
    for(int i=0;i<n;++i) {
        dp[i]=left[i];
        auto t=tree.fold(0,pos[i]);
        if(t.second>=0&&pref[i]+t.first<dp[i]) {dp[i]=pref[i]+t.first;parent[i]=t.second;}
        tree.set(pos[i],{dp[i]-pref[i+1],i});
        if(dp[i]+right[i+1]<best){best=dp[i]+right[i+1];finish=i;}
    }
    std::vector<int> anchors;
    for(int i=finish;i>=0;i=parent[i])anchors.push_back(i);
    std::reverse(anchors.begin(),anchors.end());
    return {best,std::move(anchors)};
}

struct StableMergeInversionPlan {std::uint64_t inversions;std::vector<bool> from_second;};
// Merge two fixed sequences without changing either one's internal order.
inline StableMergeInversionPlan minimum_inversion_stable_merge(const std::vector<int>& a,const std::vector<int>& b,
        std::size_t cell_budget=10000000) {
    int n=detail::size(a.size()),m=detail::size(b.size());
    if(std::size_t(n+1)>cell_budget/std::size_t(m+1)) throw std::length_error("merge DP cell budget");
    std::vector<unsigned char> parent(std::size_t(n+1)*(m+1));
    std::vector<std::uint64_t> prev(m+1),cur(m+1);
    std::vector<int> greater_a(m);
    for(int j=1;j<=m;++j)parent[j]=2;
    for(int i=1;i<=n;++i) {
        for(int j=0;j<m;++j) greater_a[j]+=a[i-1]>b[j];
        int greater_b=0;cur[0]=0;parent[std::size_t(i)*(m+1)]=1;
        for(int j=1;j<=m;++j) {
            greater_b+=b[j-1]>a[i-1];
            auto x=prev[j]+greater_b,y=cur[j-1]+greater_a[j-1];
            if(x<=y){cur[j]=x;parent[std::size_t(i)*(m+1)+j]=1;}
            else {cur[j]=y;parent[std::size_t(i)*(m+1)+j]=2;}
        }
        prev.swap(cur);
    }
    std::vector<bool> order;
    for(int i=n,j=m;i||j;) {
        bool b_side=parent[std::size_t(i)*(m+1)+j]==2;
        order.push_back(b_side);if(b_side)--j;else --i;
    }
    std::reverse(order.begin(),order.end());
    return {prev[m]+eez::daily::inversion_count(a)+eez::daily::inversion_count(b),std::move(order)};
}
} // namespace eez::daily::arrangement
