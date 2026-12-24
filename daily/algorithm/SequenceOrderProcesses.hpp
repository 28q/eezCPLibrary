// https://28q.github.io/eezCPLibrary/daily/algorithm/SequenceOrderProcesses.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SequenceOrderProcesses.hpp
#pragma once
#include "detail/PermutationInput.hpp"
#include <algorithm>
#include <array>
#include <cstdint>
#include <deque>
#include <limits>
#include <map>
#include <numeric>
#include <optional>

namespace eez::daily::arrangement {
// All single omitted slots transforming p into q; equal-valued swaps stay distinct.
template<class T> std::vector<int> single_omission_swaps(const std::vector<T>& p,const std::vector<T>& q,
                                                         const std::vector<Swap>& swaps){
    const int n=detail::size(p.size()),m=detail::size(swaps.size());
    std::vector<int> at(n),pos(n);std::iota(at.begin(),at.end(),0);std::vector<Swap> tokens;tokens.reserve(m);
    for(auto [i,j]:swaps){if(i<0||j<0||i>=n||j>=n)throw std::invalid_argument("swap endpoint");
        tokens.emplace_back(at[i],at[j]);std::swap(at[i],at[j]);}
    if(p.size()!=q.size())return {};
    int bad=0;for(int i=0;i<n;++i){bad+=!(p[at[i]]==q[i]);pos[at[i]]=i;}
    std::vector<int> valid;
    for(int t=0;t<m;++t){auto [x,y]=tokens[t];int i=pos[x],j=pos[y],d=bad;
        if(i!=j){d-=!(p[x]==q[i]);d-=!(p[y]==q[j]);d+=!(p[y]==q[i]);d+=!(p[x]==q[j]);}
        if(!d)valid.push_back(t);}
    return valid;
}

// CF559B-style: at any even-length node swap its equal halves. Choices are restricted to the recursive tree.
template<class T> std::optional<std::vector<Interval>> recursive_half_swaps(const std::vector<T>& p,const std::vector<T>& q){
    if(p.size()!=q.size())return {};
    const int n=detail::size(p.size());std::vector<Interval> plan;if(!n)return plan;
    int width=n,leaves=1;while(width%2==0){width/=2;leaves*=2;}
    std::map<std::vector<T>,int> words;std::vector<int> x(2*leaves),y(2*leaves);
    auto assign=[&](const std::vector<T>& a,std::vector<int>& ids){for(int i=0;i<leaves;++i){
        std::vector<T> key(a.begin()+i*width,a.begin()+(i+1)*width);
        auto it=words.try_emplace(std::move(key),static_cast<int>(words.size())).first;ids[i+leaves]=it->second;}};
    assign(p,x);assign(q,y);
    for(int start=leaves/2;start;start/=2){std::map<Swap,int> codes;
        for(auto* ids:{&x,&y})for(int i=start;i<2*start;++i){
            auto [a,b]=std::minmax((*ids)[2*i],(*ids)[2*i+1]);auto v=codes.try_emplace({a,b},static_cast<int>(codes.size())).first;
            (*ids)[i]=v->second;}}
    if(x[1]!=y[1])return {};
    auto go=[&](auto&& self,int a,int b,int left,int len)->void{
        if(a>=leaves)return;
        bool flip=x[2*a]!=y[2*b]||x[2*a+1]!=y[2*b+1];
        self(self,2*a,2*b+int(flip),left,len/2);self(self,2*a+1,2*b+int(!flip),left+len/2,len/2);
        if(flip)plan.emplace_back(left,left+len);};
    go(go,1,1,0,n);return plan;
}

struct DihedralWalk{int moves;bool reverse_first;int shift_left;}; // negative means shift right
template<class T> std::optional<DihedralWalk> unit_rotations_and_reversal(const std::vector<T>& p,const std::vector<T>& q){
    if(p.size()!=q.size())return {};
    const int n=detail::size(p.size());if(n==0)return DihedralWalk{0,false,0};
    std::vector<int> fail(n);for(int i=1,j=0;i<n;++i){while(j&&!(q[j]==q[i]))j=fail[j-1];if(q[i]==q[j])++j;fail[i]=j;}
    std::optional<DihedralWalk> best;
    for(int rev=0;rev<2;++rev){for(int i=0,j=0;i<2*n-1;++i){const auto& a=p[rev?n-1-i%n:i%n];
        while(j&&!(a==q[j]))j=fail[j-1];
        if(a==q[j])++j;
        if(j==n){int k=i+1-n,s=k<=n-k?k:k-n,steps=rev+(s<0?-s:s);
            if(!best||steps<best->moves)best=DihedralWalk{steps,rev!=0,s};
            j=fail[j-1];}}}
    return best;
}

// Construct a permutation with a prescribed Reversort cost in O(N).
inline std::optional<std::vector<int>> reversort_engineer(int n,std::uint64_t cost){
    if(n<=0)throw std::invalid_argument("Reversort requires N>0");
    detail::size(static_cast<std::size_t>(n));
    const auto min=static_cast<std::uint64_t>(n-1),max=static_cast<std::uint64_t>(n)*(n+1)/2-1;
    if(cost<min||cost>max)return {};
    std::uint64_t extra=cost-min;std::deque<int> d{n-1};bool reverse=false;
    for(int i=n-2;i>=0;--i){if(reverse)d.push_back(i);else d.push_front(i);
        auto span=std::min<std::uint64_t>(n-1-i,extra);extra-=span;
        if(span==d.size()-1){reverse=!reverse;}
        else if(span){if(reverse){std::reverse(d.begin(),d.end());reverse=false;}
            std::reverse(d.begin(),d.begin()+static_cast<std::ptrdiff_t>(span)+1);}}
    if(reverse)return std::vector<int>(d.rbegin(),d.rend());
    return std::vector<int>(d.begin(),d.end());
}

// Each partition puts all values <= its threshold before the rest, stably.
template<class T> std::vector<T> minimum_stable_thresholds(const std::vector<T>& a){
    const int n=detail::size(a.size());std::map<T,Swap> occ;
    for(int i=0;i<n;++i){auto [it,fresh]=occ.try_emplace(a[i],i,i);if(!fresh)it->second.second=i;}
    std::vector<T> cuts;if(occ.empty())return cuts;
    auto prev=occ.begin(),cur=prev;
    while(++cur!=occ.end()){if(prev->second.second>cur->second.first)cuts.push_back(prev->first);prev=cur;}
    return cuts;
}
template<class T> std::optional<std::vector<int>> minimum_column_flips_to_increase(const std::vector<T>& a,
                                                                                     const std::vector<T>& b){
    if(a.size()!=b.size())return {};
    const int n=detail::size(a.size()),inf=n+1;if(!n)return std::vector<int>{};
    std::vector<std::array<int,2>> from(n);std::array<int,2> dp{0,1};
    for(int i=1;i<n;++i){std::array<int,2> next{inf,inf};
        for(int prev=0;prev<2;++prev)for(int f=0;f<2;++f){
            const auto& x0=prev?b[i-1]:a[i-1];const auto& y0=prev?a[i-1]:b[i-1];
            const auto& x1=f?b[i]:a[i];const auto& y1=f?a[i]:b[i];
            if(dp[prev]<inf&&x0<x1&&y0<y1&&dp[prev]+f<next[f]){next[f]=dp[prev]+f;from[i][f]=prev;}}
        dp=next;}
    int f=dp[1]<dp[0];if(dp[f]==inf)return {};
    std::vector<int> picks;for(int i=n-1;i>=0;--i){if(f)picks.push_back(i);if(i)f=from[i][f];}
    std::reverse(picks.begin(),picks.end());return picks;
}
template<class T> std::optional<std::vector<int>> increasing_spare_sort(std::vector<T> p,T spare){
    const int n=detail::size(p.size());int bad=0;
    auto inv=[&](int i){return i>=0&&i<n-1&&p[i+1]<p[i];};
    for(int i=0;i<n-1;++i)bad+=inv(i);
    std::vector<int> pos;
    for(int i=0;i<n&&bad;++i)if(spare<p[i]){bad-=inv(i-1)+inv(i);std::swap(spare,p[i]);pos.push_back(i);bad+=inv(i-1)+inv(i);}
    if(bad)return {};
    return pos;
}

// Full deterministic maximal-descending-run passes only; optional target need not be sorted.
inline std::optional<int> forced_pop_stack_time(std::vector<int> p,const std::vector<int>& target){
    detail::permutation(p);detail::permutation(target);if(p.size()!=target.size())return {};
    int n=static_cast<int>(p.size());
    for(int pass=0;;++pass){if(p==target)return pass;bool changed=false;
        for(int l=0;l<n;){int r=l+1;while(r<n&&p[r]<p[r-1])++r;
            if(r>l+1){std::reverse(p.begin()+l,p.begin()+r);changed=true;}l=r;}
        if(!changed)return {};
    }
}

// Fixed cost w[x]*w[y] each time adjacent labels x,y cross.
inline std::uint64_t adjacent_crossing_product_cost(const std::vector<int>& p,const std::vector<std::uint32_t>& w){
    detail::permutation(p);if(w.size()!=p.size())throw std::invalid_argument("weight count");
    const int n=static_cast<int>(p.size());std::vector<std::uint64_t> bit(n+1);std::uint64_t ans=0;
    for(int i=n-1;i>=0;--i){auto x=p[i];std::uint64_t s=0;for(int j=x;j>0;j-=j&-j)s+=bit[j];
        if(w[x]&&s>(std::numeric_limits<std::uint64_t>::max()-ans)/w[x])throw std::overflow_error("minimum crossing cost");
        ans+=s*w[x];for(int j=x+1;j<=n;j+=j&-j)bit[j]+=w[x];
    }
    return ans;
}
struct DoubleSort{std::vector<int> source_order;std::uint64_t swaps;};
// Adjacent columns move as a single pair. Both rows must end nondecreasing.
template<class T> std::optional<DoubleSort> double_sort_adjacent_columns(const std::vector<T>& a,const std::vector<T>& b){
    if(a.size()!=b.size())return {};
    const int n=detail::size(a.size());std::vector<int> order(n);std::iota(order.begin(),order.end(),0);
    std::sort(order.begin(),order.end(),[&](int i,int j){if(a[i]<a[j])return true;if(a[j]<a[i])return false;
        if(b[i]<b[j])return true;
        if(b[j]<b[i])return false;
        return i<j;});
    for(int i=1;i<n;++i)if(b[order[i]]<b[order[i-1]])return {};
    std::uint64_t inv=0;std::vector<int> bit(n+1);
    for(int i=n-1;i>=0;--i){for(int j=order[i];j>0;j-=j&-j)inv+=bit[j];for(int j=order[i]+1;j<=n;j+=j&-j)++bit[j];}
    return DoubleSort{std::move(order),inv};
}
} // namespace eez::daily::arrangement
