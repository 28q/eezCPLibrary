// https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationLocalRearrangementQueries.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationLocalRearrangementQueries.hpp
#pragma once
#include "PermutationRestrictedMovePlans.hpp"
#include <algorithm>
#include <cstdint>
#include <limits>
#include <numeric>
#include <optional>
#include <set>
#include <vector>

namespace eez::daily::arrangement {
// Destroy the condition that each consecutive requested label occurs in
// increasing position order and at distance <=d. Return shortest adjacent swaps.
inline std::optional<std::vector<int>> minimum_adjacent_swaps_to_break_bounded_subsequence(
        const std::vector<int>& p,const std::vector<int>& subsequence,int d) {
    detail::permutation(p);int n=int(p.size());if(d<1)throw std::invalid_argument("positive gap bound");
    std::vector<unsigned char> seen(n);
    for(int x:subsequence){if(x<0||x>=n||seen[x])throw std::invalid_argument("distinct subsequence labels");seen[x]=1;}
    if(subsequence.size()<2)return std::nullopt;
    auto pos=move_detail::inverse(p);int best=n+1,left=0,right=0;bool widen=false;
    for(int i=1;i<int(subsequence.size());++i){
        int l=pos[subsequence[i-1]],r=pos[subsequence[i]],gap=r-l;
        if(gap<=0||gap>d)return std::vector<int>{};
        if(gap<best){best=gap;left=l;right=r;widen=false;}
        if(d<n-1&&d+1-gap<best){best=d+1-gap;left=l;right=r;widen=true;}
    }
    std::vector<int> out;
    if(!widen){for(int i=right-1;i>=left;--i)out.push_back(i);}
    else{int a=std::min(left,best);for(int i=left-1;i>=left-a;--i)out.push_back(i);
        for(int i=right;i<right+best-a;++i)out.push_back(i);}
    return out;
}

// Circular listening starts at index 0. Delete the second of two consecutively
// heard items iff coprime, then forget all old listening history.
inline std::vector<int> circular_coprime_erasure_order(const std::vector<int>& a) {
    int n=detail::size(a.size());for(int x:a)if(x<=0)throw std::invalid_argument("positive playlist genre");
    std::vector<int> next(n);std::set<int> bad;std::vector<int> out;if(!n)return out;
    for(int i=0;i<n;++i){next[i]=(i+1)%n;if(std::gcd(a[i],a[next[i]])==1)bad.insert(i);}
    int current=0;
    while(!bad.empty()){
        auto it=bad.lower_bound(current);if(it==bad.end())it=bad.begin();
        int u=*it,v=next[u];bad.erase(it);out.push_back(v);if(u==v)break;
        bad.erase(v);next[u]=next[v];current=next[u];if(std::gcd(a[u],a[next[u]])==1)bad.insert(u);
    }
    return out;
}

// s[i] is the sum of position i over the N arrays obtained by independently
// sorting each prefix 1,2,...,N of the same unknown binary array.
inline std::optional<std::vector<int>> binary_array_from_prefix_sort_sums(const std::vector<int>& s) {
    int n=detail::size(s.size());if(!n)return std::vector<int>{};
    std::int64_t sum=0;for(int x:s){if(x<0||x>n)return std::nullopt;sum+=x;}
    if(sum%n)return std::nullopt;
    int ones=int(sum/n),active=0;std::vector<int> expires(n),a(n);
    for(int i=n-1;i>=0;--i){
        if(ones<0||ones>i+1)return std::nullopt;
        int value=s[i]-active;
        if(i==0){if(value!=ones)return std::nullopt;a[i]=ones;}
        else if(value==i+(ones>0)&&ones>0)a[i]=1;
        else if(value==(ones>0))a[i]=0;
        else return std::nullopt;
        if(ones){++active;++expires[i+1-ones];}
        active-=expires[i];ones-=a[i];
    }
    return ones==0?std::optional<std::vector<int>>(std::move(a)):std::nullopt;
}

// Two involutions: A exchanges all adjacent pairs (2i,2i+1);
// B exchanges the two equal halves. Return shortest words in these letters.
inline std::optional<std::vector<int>> minimum_global_pair_half_swap_sort(const std::vector<int>& p) {
    detail::permutation(p);int len=int(p.size());if(len%2)throw std::invalid_argument("even permutation required");
    if(!len)return std::vector<int>{};
    int n=len/2;std::vector<int> product(len),cycle_id(len,-1),where(len);std::vector<std::vector<int>> cycles;
    auto A=[](int i){return i^1;};auto B=[&](int i){return i<n?i+n:i-n;};
    for(int i=0;i<len;++i)product[i]=B(A(i));
    for(int i=0;i<len;++i)if(cycle_id[i]<0){
        int group=int(cycles.size());cycles.emplace_back();
        for(int j=i;cycle_id[j]<0;j=product[j]){cycle_id[j]=group;where[j]=int(cycles.back().size());cycles.back().push_back(j);}
    }
    int order=int(cycles.front().size());for(auto& c:cycles)if(int(c.size())!=order)throw std::logic_error("global swap order");
    int best=2*len+1,begin=0;
    for(int odd=0;odd<=1;++odd){
        int x=odd?A(p[0]):p[0];if(cycle_id[x]!=cycle_id[0])continue;
        int k=(where[x]-where[0]+order)%order;bool ok=true;
        for(int i=0;i<len;++i){auto const& c=cycles[cycle_id[i]];int want=c[(where[i]+k)%order];if(odd)want=A(want);if(want!=p[i]){ok=false;break;}}
        if(!ok)continue;
        int forward=2*k+odd,backward=2*(order-k)-odd;
        if(forward<best){best=forward;begin=0;}
        if(backward<best){best=backward;begin=1;}
    }
    if(best>2*len)return std::nullopt;
    std::vector<int> plan(best);for(int i=0;i<best;++i)plan[i]=(begin+i)%2;return plan;
}

struct PrefixSpanReorderResult {std::uint64_t cost;std::vector<int> values;};
// Choose order minimizing sum over prefixes of (maximum-minimum).
inline PrefixSpanReorderResult minimum_prefix_span_sum_reorder(std::vector<int> a,int limit=5000) {
    int n=detail::size(a.size());if(n>limit||n>10000)throw std::length_error("prefix span quadratic limit");
    if(!n)return {0,{}};
    std::sort(a.begin(),a.end());std::vector<std::uint64_t> dp(n);std::vector<unsigned char> parent(std::size_t(n)*n);
    auto id=[&](int l,int r){return std::size_t(l)*n+r;};
    for(int len=2;len<=n;++len)for(int l=0,r=l+len-1;r<n;++l,++r){
        if(dp[l+1]<dp[l]){parent[id(l,r)]=1;dp[l]=dp[l+1];}
        dp[l]+=std::uint64_t(std::int64_t(a[r])-a[l]);
    }
    PrefixSpanReorderResult out{dp[0],{}};
    for(int l=0,r=n-1;l<=r;){if(l==r){out.values.push_back(a[l]);break;}if(parent[id(l,r)])out.values.push_back(a[l++]);else out.values.push_back(a[r--]);}
    std::reverse(out.values.begin(),out.values.end());return out;
}
} // namespace eez::daily::arrangement
