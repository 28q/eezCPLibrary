// https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationRoundAndWeightedTransforms.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationRoundAndWeightedTransforms.hpp
#pragma once
#include "detail/PermutationInput.hpp"
#include "../data-structure/FenwickTree.hpp"
#include <algorithm>
#include <array>
#include <cstdint>
#include <cstdlib>
#include <limits>
#include <map>
#include <numeric>
#include <optional>
namespace eez::daily::arrangement {
struct AdjacentRoundVariationPlan {std::int64_t cost{};std::vector<Swap> swaps;};
inline AdjacentRoundVariationPlan minimize_variation_one_adjacent_round(const std::vector<int>& a) {
    int n=detail::size(a.size());if(!n)return {};
    constexpr std::int64_t inf=std::numeric_limits<std::int64_t>::max()/2;
    auto dist=[](int x,int y){return std::llabs(std::int64_t(x)-y);};
    std::vector<std::array<std::int64_t,2>> dp(n+1,{inf,inf});std::vector<std::array<int,2>> prv(n+1,{-1,-1});
    dp[0][0]=0;
    for(int i=0;i<n;++i)for(int s=0;s<2;++s){
        if(dp[i][s]==inf)continue;
        for(int t=0;t<2;++t){int e=i+t+1;if(e>n)continue;
            auto v=dp[i][s]+(i?dist(a[i-s-1],a[i+t]):0)+(t?dist(a[i],a[i+1]):0);
            if(v<dp[e][t]){dp[e][t]=v;prv[e][t]=s;}
        }
    }
    int s=dp[n][1]<dp[n][0];AdjacentRoundVariationPlan r{dp[n][s],{}};
    for(int i=n;i>0;){if(s)r.swaps.emplace_back(i-2,i-1);int prev=prv[i][s];i-=s+1;s=prev;}
    std::reverse(r.swaps.begin(),r.swaps.end());return r;
}
inline bool permutation_can_generate_by_bilateral_neighbor_copy(const std::vector<int>& p,const std::vector<int>& a) {
    detail::permutation(p);int n=detail::size(p.size());if(a.size()!=p.size())return false;
    std::vector<int> pos(n);for(int i=0;i<n;++i)pos[p[i]]=i;
    int last=-1,value=-1;for(int x:a){if(x<0||x>=n)return false;if(x==value)continue;if(pos[x]<=last)return false;last=pos[x];value=x;}return true;
}
struct MaximalSortWindowCompletion {Interval window;std::vector<int> permutation;};
inline MaximalSortWindowCompletion maximize_sort_window_by_completion(std::vector<int> p) {
    int n=detail::size(p.size());std::vector<unsigned char> used(n);std::vector<int> missing,slots,fixed;
    for(int i=0;i<n;++i){int x=p[i];if(x==-1)slots.push_back(i);
        else{if(x<0||x>=n||used[x])throw std::invalid_argument("invalid partial permutation");used[x]=1;}}
    for(int x=0;x<n;++x)if(!used[x])missing.push_back(x);
    for(int i=0;i<int(slots.size());++i){p[slots[i]]=missing[i];if(slots[i]==missing[i])fixed.push_back(slots[i]);}
    if(fixed.size()>=2){int v=p[fixed[0]];for(int j=1;j<int(fixed.size());++j)p[fixed[j-1]]=p[fixed[j]];p[fixed.back()]=v;}
    else if(fixed.size()==1&&slots.size()>1){int j=slots[0]==fixed[0]?slots[1]:slots[0];std::swap(p[j],p[fixed[0]]);}
    int l=0,r=n;while(l<n&&p[l]==l)++l;while(r>l&&p[r-1]==r-1)--r;
    return {{l,r},std::move(p)};
}
struct DescendingStalinPreparation {std::vector<int> deleted;int first_retained=-1;};
inline DescendingStalinPreparation minimum_deletion_before_descending_stalin(const std::vector<int>& a) {
    int n=detail::size(a.size());if(!n)return {};
    auto all=a;std::sort(all.begin(),all.end());all.erase(std::unique(all.begin(),all.end()),all.end());
    eez::daily::FenwickTree<int> f(all.size());int best=n,first=0;
    for(int i=n-1;i>=0;--i){int x=int(std::lower_bound(all.begin(),all.end(),a[i])-all.begin());
        int cost=i+f.sum(x+1,all.size());if(cost<=best){best=cost;first=i;}f.add(x,1);}
    DescendingStalinPreparation r;r.first_retained=first;for(int i=0;i<n;++i)if(i<first||a[i]>a[first])r.deleted.push_back(i);return r;
}
inline std::optional<int> queue_front_reinsert_sort_rounds(const std::vector<int>& a) {
    if(a.empty())return 0;
    auto it=std::min_element(a.begin(),a.end());
    if(!std::is_sorted(it,a.end()))return std::nullopt;
    return int(it-a.begin());
}
struct CoupledInversionOrderPlan {std::uint64_t inversions{};std::vector<int> source_order;};
inline CoupledInversionOrderPlan minimize_total_inversions_of_two_permutations(const std::vector<int>& a,const std::vector<int>& b) {
    detail::permutation(a);detail::permutation(b);if(a.size()!=b.size())throw std::invalid_argument("size mismatch");
    int n=detail::size(a.size());CoupledInversionOrderPlan r;r.source_order.resize(n);
    for(int i=0;i<n;++i)r.source_order[a[i]]=i;
    eez::daily::FenwickTree<int> f(n);int j=0;for(int i:r.source_order){r.inversions+=std::uint64_t(j-f.prefix_sum(b[i]+1));f.add(b[i],1);++j;}return r;
}
inline std::vector<std::vector<int>> batched_sorted_move_to_end_plan(const std::vector<int>& p,int k) {
    detail::permutation(p);int n=detail::size(p.size());if(k<=0||k>n)throw std::invalid_argument("invalid batch width");
    int t=0;for(int x:p)if(x==t)++t;
    int rounds=(n-t+k-1)/k;std::vector<std::vector<int>> r;if(!rounds)return r;
    if(std::int64_t(rounds)*k<=n){
        for(int l=n-rounds*k;l<n;l+=k){std::vector<int> block(k);std::iota(block.begin(),block.end(),l);r.push_back(std::move(block));}
    }else{
        int rem=n-(rounds-1)*k;std::vector<int> first;for(int x=0;x<rem;++x)first.push_back(x);
        for(int x=n-(k-rem);x<n;++x)first.push_back(x);
        r.push_back(std::move(first));
        for(int l=rem;l<n;l+=k){std::vector<int> block(k);std::iota(block.begin(),block.end(),l);r.push_back(std::move(block));}
    }return r;
}
} // namespace eez::daily::arrangement
