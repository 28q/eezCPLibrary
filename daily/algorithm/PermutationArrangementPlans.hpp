// https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationArrangementPlans.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationArrangementPlans.hpp
#pragma once
#include <algorithm>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <numeric>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily::arrangement {
using Interval = std::pair<int,int>; // [first, second); Swap below uses two indices instead.
using Swap = std::pair<int,int>;
namespace detail {
inline int size(std::size_t n) {
    if(n > 100000000) throw std::length_error("arrangement: N exceeds 100000000");
    return static_cast<int>(n);
}
inline void permutation(const std::vector<int>& p) {
    const int n=size(p.size());
    std::vector<unsigned char> seen(n);
    for(int x:p) {
        if(x<0||x>=n||seen[x]) throw std::invalid_argument("not a permutation of [0,N)");
        seen[x]=1;
    }
}
} // namespace detail

// Each swap of items x,y costs w[x]+w[y]. p[i] is the target index of item at i.
inline std::uint64_t minimum_weighted_swap_cost(const std::vector<int>& p,
                                                 const std::vector<std::uint32_t>& w) {
    detail::permutation(p);
    if(p.size()!=w.size()) throw std::invalid_argument("weight count");
    if(p.empty()) return 0;
    const auto global=*std::min_element(w.begin(),w.end());
    std::vector<unsigned char> seen(p.size());
    std::uint64_t answer=0;
    for(int i=0;i<static_cast<int>(p.size());++i) if(!seen[i]){
        std::uint64_t k=0,sum=0,small=std::numeric_limits<std::uint32_t>::max();
        for(int v=i;!seen[v];v=p[v]){
            seen[v]=1;++k;sum+=w[v];small=std::min<std::uint64_t>(small,w[v]);
        }
        if(k>1) answer+=std::min(sum+(k-2)*small,sum+small+(k+1)*global);
    }
    return answer;
}

struct Gather { std::uint64_t cost; int left; int first_mark; }; // rank of selected mark in original line
inline std::optional<Gather> gather_k_marks(const std::vector<int>& marks,int k) {
    const int n=detail::size(marks.size());
    if(k<0) throw std::invalid_argument("negative k");
    std::vector<int> z;
    for(int i=0;i<n;++i){
        if(marks[i]!=0&&marks[i]!=1) throw std::invalid_argument("binary mask");
        if(marks[i]) z.push_back(i-static_cast<int>(z.size()));
    }
    if(k==0) return Gather{0,0,0};
    const int m=static_cast<int>(z.size()); if(k>m) return {};
    std::vector<std::int64_t> pref(m+1);
    for(int i=0;i<m;++i) pref[i+1]=pref[i]+z[i];
    Gather best{std::numeric_limits<std::uint64_t>::max(),0,0};
    for(int l=0;l+k<=m;++l){
        int r=l+k,h=l+k/2;std::int64_t v=z[h];
        const auto cost=static_cast<std::uint64_t>(v*(h-l)-(pref[h]-pref[l])+(pref[r]-pref[h])-v*(r-h));
        if(cost<best.cost) best={cost,z[h]+l,l};
    }
    return best;
}

inline std::vector<Swap> seat_couples(std::vector<int> seats){
    detail::permutation(seats);const int n=static_cast<int>(seats.size());
    if(n%2) throw std::invalid_argument("seat count must be even");
    std::vector<int> pos(n);
    for(int i=0;i<n;++i) pos[seats[i]]=i;
    std::vector<Swap> out;
    for(int i=0;i<n;i+=2){
        const int j=pos[seats[i]^1]; if(j==i+1) continue;
        pos[seats[i+1]]=j;pos[seats[j]]=i+1;
        std::swap(seats[i+1],seats[j]);out.emplace_back(i+1,j);
    }
    return out;
}

inline std::vector<Swap> join_permutation_cycles(const std::vector<int>& p){
    if(p.empty()) throw std::invalid_argument("one-cycle target requires a nonempty permutation");
    detail::permutation(p);std::vector<Swap> out;std::vector<unsigned char> seen(p.size());
    for(int i=0;i<static_cast<int>(p.size());++i) if(!seen[i]){
        if(i) out.emplace_back(0,i);
        for(int v=i;!seen[v];v=p[v]) seen[v]=1;
    }
    return out;
}

inline int minimum_left_to_right_swap_passes(const std::vector<int>& p){
    detail::permutation(p);
    int answer=0;
    for(int i=0;i<static_cast<int>(p.size());++i) answer=std::max(answer,i-p[i]);
    return answer;
}

// Signed labels ±1..±N; a flip reverses a prefix and negates its elements.
inline std::vector<int> burnt_pancake_plan(std::vector<int> p){
    const int n=detail::size(p.size());std::vector<int> ids;ids.reserve(n);
    for(int x:p){
        const auto a=x<0?-static_cast<std::int64_t>(x):static_cast<std::int64_t>(x);
        if(a<1||a>n) throw std::invalid_argument("signed label range");
        ids.push_back(static_cast<int>(a)-1);
    }
    detail::permutation(ids);std::vector<int> out;
    auto flip=[&](int k){
        std::reverse(p.begin(),p.begin()+k);for(int j=0;j<k;++j) p[j]=-p[j];out.push_back(k);
    };
    for(int k=n;k>0;--k){
        if(p[k-1]==k) continue;
        int j=0;while(p[j]!=k&&p[j]!=-k) ++j;
        if(j) flip(j+1);
        if(p[0]==k) flip(1);
        flip(k);
    }
    return out;
}

// Return exclusive ends of the finest partition whose independently sorted blocks sort p globally.
template<class T> std::vector<int> independent_sort_chunks(const std::vector<T>& p) {
    const int n=detail::size(p.size());if(!n) return {};
    std::vector<T> low(p);for(int i=n-1;i>0;--i) low[i-1]=std::min(low[i-1],low[i]);
    T high=p.front();std::vector<int> end;
    for(int i=0;i<n;++i){high=std::max(high,p[i]);if(i+1==n||!(low[i+1]<high)) end.push_back(i+1);}
    return end;
}

struct ColorBlocks {std::uint64_t cost;std::vector<int> order;};
inline ColorBlocks group_color_blocks(const std::vector<int>& p,int c) {
    detail::size(p.size());if(c<0||c>20) throw std::invalid_argument("supported color count: 0..20");
    std::vector<std::vector<std::uint64_t>> before(c,std::vector<std::uint64_t>(c));
    std::vector<std::uint64_t> seen(c);
    for(int x:p){
        if(x<0||x>=c) throw std::invalid_argument("color outside [0,C)");
        for(int i=0;i<c;++i) before[i][x]+=seen[i];
        ++seen[x];
    }
    const int split=c/2,lo=1<<split,hi=1<<(c-split),all=1<<c;
    auto table=[&](int offset,int size){
        std::vector<std::vector<std::uint64_t>> a(c,std::vector<std::uint64_t>(size));
        for(int x=0;x<c;++x) for(unsigned s=1;s<static_cast<unsigned>(size);++s)
            a[x][s]=a[x][s&(s-1)]+before[x][offset+std::countr_zero(s)];
        return a;
    };
    auto small=table(0,lo),big=table(split,hi);
    std::vector<std::uint64_t> dp(all,std::numeric_limits<std::uint64_t>::max());dp[0]=0;
    std::vector<int> last(all,-1);
    for(int s=1;s<all;++s) for(unsigned rest=s;rest;rest&=rest-1){
        const int x=std::countr_zero(rest),t=s^(1<<x);
        const auto v=dp[t]+small[x][t&(lo-1)]+big[x][t>>split];
        if(v<dp[s]){dp[s]=v;last[s]=x;}
    }
    std::vector<int> order;
    for(int s=all-1;s;s^=1<<last[s]) order.push_back(last[s]);
    std::reverse(order.begin(),order.end());return {dp.back(),std::move(order)};
}

template<class T> std::optional<std::vector<T>> strict_wiggle(std::vector<T> p){
    const int n=detail::size(p.size());std::sort(p.begin(),p.end());
    int low=(n+1)/2,high=n;
    auto out=p;
    for(int i=0;i<n;++i) out[i]= (i%2==0) ? p[--low] : p[--high];
    for(int i=1;i<n;i+=2)
        if(!(out[i-1]<out[i])||(i+1<n&&!(out[i+1]<out[i]))) return {};
    return out;
}

// In order k=N,...,1 rotate the first k entries to the right t[k-1] times.
inline std::vector<int> descending_prefix_rotations(const std::vector<int>& p){
    detail::permutation(p);const int n=static_cast<int>(p.size());std::vector<int> pos(n),bit(n+1),out(n);
    for(int i=0;i<n;++i){pos[p[i]]=i;bit[i+1]=(i+1)&-(i+1);}
    auto count=[&](int end){int s=0;for(int i=end;i>0;i-=i&-i)s+=bit[i];return s;};
    int start=0;
    for(int k=n;k>0;--k){
        int j=pos[k-1];const int idx=(count(j)-count(start)+k)%k;out[k-1]=k-1-idx;
        for(int i=j+1;i<=n;i+=i&-i)--bit[i];
        start=j+1; // boundary in the original array, not necessarily a live position
    }
    return out;
}

template<class T> Interval lexicographic_one_reversal(const std::vector<T>& a){
    const int n=detail::size(a.size());if(n<2) return {0,0};
    int low=n-1,left=-1;
    for(int i=n-2;i>=0;--i){if(a[low]<a[i]) left=i; if(a[i]<a[low]) low=i;}
    if(left<0) return {0,0};
    int best=left;
    for(int r=left+1;r<n;++r){
        if(a[best]<a[r]) continue;
        if(a[r]<a[best]) {best=r;continue;}
        for(int j=left;j<=r;++j){
            const auto& x=a[left+(r-j)];
            const auto& y=j<=best?a[left+(best-j)]:a[j];
            if(x<y){best=r;break;} if(y<x) break;
        }
    }
    return {left,best+1};
}

template<class T> std::optional<std::vector<Interval>> minimum_disjoint_reversals(const std::vector<T>& a,
                                                                                   const std::vector<T>& b){
    if(a.size()!=b.size()) return {};
    const int n=detail::size(a.size()),inf=n+1;std::vector<int> dp(n+1,inf),prev(n+1,-1);
    std::vector<unsigned char> eq(n+1);dp[0]=0;
    for(int r=0;r<n;++r){
        if(a[r]==b[r]&&dp[r]<inf){dp[r+1]=dp[r];prev[r+1]=r;}
        for(int l=0;l<=r;++l){
            eq[l]=(a[l]==b[r]&&a[r]==b[l]&&(r-l<=1||eq[l+1]));
            if(l<r&&eq[l]&&dp[l]<inf&&dp[l]+1<dp[r+1]){dp[r+1]=dp[l]+1;prev[r+1]=l;}
        }
    }
    if(dp[n]==inf) return {};
    std::vector<Interval> out;
    for(int r=n;r;){const int l=prev[r];if(r-l>1)out.emplace_back(l,r);r=l;}
    std::reverse(out.begin(),out.end());return out;
}

} // namespace eez::daily::arrangement
