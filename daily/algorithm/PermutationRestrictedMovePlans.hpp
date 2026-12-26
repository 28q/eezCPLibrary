// https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationRestrictedMovePlans.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationRestrictedMovePlans.hpp
#pragma once
#include "detail/PermutationInput.hpp"
#include "InversionCount.hpp"
#include "../data-structure/FenwickTree.hpp"
#include <algorithm>
#include <array>
#include <cstdint>
#include <deque>
#include <map>
#include <numeric>
#include <optional>
#include <vector>

namespace eez::daily::arrangement {
namespace move_detail {
inline std::vector<int> inverse(const std::vector<int>& p) {
    int n=static_cast<int>(p.size()); std::vector<int> pos(n);
    for(int i=0;i<n;++i) pos[p[i]]=i;
    return pos;
}
template<class T>
inline std::optional<std::vector<int>> stable_occurrence_map(const std::vector<T>& a,const std::vector<T>& b) {
    if(a.size()!=b.size()) return std::nullopt;
    int n=detail::size(a.size());
    std::vector<int> x(n), y(n), p(n);
    std::iota(x.begin(),x.end(),0); std::iota(y.begin(),y.end(),0);
    std::sort(x.begin(),x.end(),[&](int i,int j){return a[i]!=a[j]?a[i]<a[j]:i<j;});
    std::sort(y.begin(),y.end(),[&](int i,int j){return b[i]!=b[j]?b[i]<b[j]:i<j;});
    for(int i=0;i<n;++i) {if(a[x[i]]!=b[y[i]]) return std::nullopt; p[x[i]]=y[i];}
    return p;
}
} // namespace move_detail

// Each operation sorts a nonempty proper subarray in ascending order.
inline std::optional<std::vector<Interval>> minimum_proper_subarray_sorts(std::vector<int> p) {
    detail::permutation(p); int n=int(p.size());
    std::vector<Interval> moves;
    if(std::is_sorted(p.begin(),p.end())) return moves;
    if(n<3) return std::nullopt;
    auto sortpart=[&](int l,int r){std::sort(p.begin()+l,p.begin()+r); moves.emplace_back(l,r);};
    if(p.front()==0) sortpart(1,n);
    else if(p.back()==n-1) sortpart(0,n-1);
    else if(p.back()!=0) {sortpart(0,n-1);sortpart(1,n);}
    else if(p.front()!=n-1) {sortpart(1,n);sortpart(0,n-1);}
    else {sortpart(0,n-1);sortpart(1,n);sortpart(0,n-1);}
    return moves;
}

// Each query names a VALUE, swaps with its right neighbor (left if at right edge).
inline std::vector<int> run_named_neighbor_swaps(std::vector<int> p,const std::vector<int>& queries) {
    detail::permutation(p); int n=int(p.size()); auto pos=move_detail::inverse(p);
    for(int x:queries) {
        if(x<0||x>=n) throw std::invalid_argument("query value");
        if(n==1) continue;
        int i=pos[x],j=i+1<n?i+1:i-1, y=p[j];
        std::swap(p[i],p[j]); pos[x]=j;pos[y]=i;
    }
    return p;
}

// Each triple i,j,k has distinct indices: swap A[i],A[j] and B[i],B[k].
inline std::optional<std::vector<std::array<int,3>>> simultaneous_center_swap_plan(
        const std::vector<int>& a,const std::vector<int>& b) {
    if(a.size()!=b.size()) return std::nullopt;
    int n=detail::size(a.size());
    if(a==b) return std::vector<std::array<int,3>>{};
    if(n<3) return std::nullopt;
    auto alignment=move_detail::stable_occurrence_map(a,b);
    if(!alignment) return std::nullopt;
    auto p=std::move(*alignment); std::vector<unsigned char> seen(n); int parity=0;
    for(int i=0;i<n;++i) if(!seen[i]) {
        int len=0;
        for(int j=i;!seen[j];j=p[j]) {seen[j]=1;++len;}
        parity^=(len-1)&1;
    }
    if(parity) {
        std::vector<int> idx(n); std::iota(idx.begin(),idx.end(),0);
        std::sort(idx.begin(),idx.end(),[&](int i,int j){return a[i]<a[j];});
        bool changed=false;
        for(int i=1;i<n;++i) if(a[idx[i]]==a[idx[i-1]]) {
            std::swap(p[idx[i]],p[idx[i-1]]); changed=true;break;
        }
        if(!changed) return std::nullopt;
    }
    auto inv=move_detail::inverse(p);
    std::vector<std::array<int,3>> ops;
    auto swapmap=[&](int i,int j) {
        int x=p[i],y=p[j];std::swap(p[i],p[j]);inv[x]=j;inv[y]=i;
    };
    auto step=[&](int i,int j,int k) {
        ops.push_back({i,j,k});swapmap(i,j);swapmap(inv[i],inv[k]);
    };
    for(int i=0;i<n;++i) while(p[i]!=i&&p[p[i]]!=i) {
        int j=p[i],k=p[j]; step(i,j,k);
    }
    std::vector<int> twos;
    for(int i=0;i<n;++i) if(i<p[i]) twos.push_back(i);
    for(std::size_t t=0;t<twos.size();t+=2) {
        int i=twos[t],j=p[i],k=twos[t+1]; step(i,j,k);
        int x=p[i],y=p[x]; step(i,x,y);
    }
    return ops;
}

struct PairedAdjacentMove {
    int first, second; // original positions of the pair
    int swaps; // move second just after first in the remaining active list
};
struct PairedAdjacentPlan {std::uint64_t swaps=0;std::vector<PairedAdjacentMove> moves;};
// Every label must occur exactly twice.
inline std::optional<PairedAdjacentPlan> minimum_pair_adjacent_swaps(const std::vector<int>& a) {
    int n=detail::size(a.size());
    std::map<int,std::vector<int>> occurrences;
    for(int i=0;i<n;++i) occurrences[a[i]].push_back(i);
    std::vector<int> mate(n,-1);
    for(auto& entry:occurrences) {
        auto& v=entry.second;
        if(v.size()!=2) return std::nullopt;
        mate[v[0]]=v[1];mate[v[1]]=v[0];
    }
    FenwickTree<int> remaining(std::vector<int>(n,1));
    PairedAdjacentPlan ans;
    for(int i=0;i<n;++i) if(mate[i]>i) {
        int j=mate[i],cost=remaining.sum(i+1,j);
        ans.swaps+=std::uint64_t(cost);ans.moves.push_back({i,j,cost});
        remaining.add(i,-1);remaining.add(j,-1);
    }
    return ans;
}

struct PermutationOccurrenceAlignment {
    std::uint64_t swaps;
    std::vector<int> destination; // original position -> target position
};
// (x,y) -> (y+h,x-h) at adjacent positions. Intermediate values are integers.
inline std::optional<PermutationOccurrenceAlignment> minimum_drifting_adjacent_swaps(
        const std::vector<int>& a,const std::vector<int>& b,int h=1) {
    if(a.size()!=b.size()) return std::nullopt;
    int n=detail::size(a.size()); std::vector<std::int64_t> x(n),y(n);
    for(int i=0;i<n;++i) {x[i]=std::int64_t(a[i])+std::int64_t(h)*i;y[i]=std::int64_t(b[i])+std::int64_t(h)*i;}
    auto p=move_detail::stable_occurrence_map(x,y);
    if(!p) return std::nullopt;
    auto cost=eez::daily::inversion_count(*p);
    return PermutationOccurrenceAlignment{cost,std::move(*p)};
}

struct ReversalInversionMinimum {std::uint64_t inversions;Interval interval;};
// At most one reversal, duplicates allowed.
inline ReversalInversionMinimum minimum_inversions_after_reversal(const std::vector<int>& a,int quadratic_limit=20000) {
    int n=detail::size(a.size());
    if(n>quadratic_limit) throw std::length_error("reversal inversion size limit");
    auto inv=eez::daily::inversion_count(a);
    std::vector<std::int64_t> dp(n+1);std::int64_t best=0;Interval move{0,0};
    for(int l=n-1;l>=0;--l) {
        std::int64_t diagonal=0;dp[l+1]=0;
        for(int r=l+2;r<=n;++r) {
            auto old=dp[r]; int sign=(a[l]>a[r-1])-(a[l]<a[r-1]);
            dp[r]+=dp[r-1]-diagonal+sign;diagonal=old;
            if(dp[r]>best){best=dp[r];move={l,r};}
        }
    }
    return {inv-std::uint64_t(best),move};
}

struct ReinsertionInversionMinimum {std::uint64_t inversions;int from,to;};
// Remove one item and insert it at final index to (at most once). If only_right,
// require to>=from (equivalent to a unit left rotation of one interval).
inline ReinsertionInversionMinimum minimum_inversions_after_reinsertion(
        const std::vector<int>& a,bool only_right=false,int quadratic_limit=20000) {
    int n=detail::size(a.size());
    if(n>quadratic_limit) throw std::length_error("reinsertion inversion size limit");
    const auto inv=eez::daily::inversion_count(a);
    int best=0,from=-1,to=-1;
    for(int i=0;i<n;++i) {
        int gain=0;
        for(int j=i+1;j<n;++j) {
            gain+=(a[i]>a[j])-(a[i]<a[j]);
            if(gain>best){best=gain;from=i;to=j;}
        }
        if(!only_right) {
            gain=0;
            for(int j=i-1;j>=0;--j) {
                gain+=(a[j]>a[i])-(a[j]<a[i]);
                if(gain>best){best=gain;from=i;to=j;}
            }
        }
    }
    return {inv-std::uint64_t(best),from,to};
}

struct UnlockAdjacentSortPlan {std::uint64_t swaps;std::vector<int> unlock;};
// Both endpoints must be unlocked before an adjacent swap. Each listed index
// is unlocked at unit cost once. k is an upper bound on unlock operations.
inline std::optional<UnlockAdjacentSortPlan> minimum_unlock_adjacent_sort(
        const std::vector<int>& p,const std::vector<bool>& locked,int k) {
    detail::permutation(p);
    int n=int(p.size());
    if(p.size()!=locked.size()||k<0) throw std::invalid_argument("locks/budget");
    int prefix=-1;std::vector<unsigned char> need(n);
    for(int i=0;i+1<n;++i) {
        prefix=std::max(prefix,p[i]);
        if(prefix>i) need[i]=need[i+1]=1;
    }
    std::vector<int> unlocked;
    for(int i=0;i<n;++i) if(locked[i]&&need[i]) unlocked.push_back(i);
    if(unlocked.size()>std::size_t(k)) return std::nullopt;
    return UnlockAdjacentSortPlan{eez::daily::inversion_count(p),std::move(unlocked)};
}

// Front and back words are literal, the middle is arbitrary. Return the
// minimum adjacent swap count and stable source->destination alignment.
inline std::optional<PermutationOccurrenceAlignment> minimum_prefix_suffix_pack(
        const std::vector<int>& a,const std::vector<int>& front,const std::vector<int>& back) {
    if(front.size()>a.size()||back.size()>a.size()-front.size()) return std::nullopt;
    int n=detail::size(a.size());
    std::map<int,std::deque<int>> avail;
    for(int i=0;i<n;++i) avail[a[i]].push_back(i);
    std::vector<int> p(n,-1);int l=0,r=n;
    for(int x:front) {
        auto& queue=avail[x]; if(queue.empty()) return std::nullopt;
        p[queue.front()]=l++;queue.pop_front();
    }
    for(auto it=back.rbegin();it!=back.rend();++it) {
        auto& queue=avail[*it]; if(queue.empty()) return std::nullopt;
        p[queue.back()]=--r;queue.pop_back();
    }
    for(int& v:p) if(v<0) v=l++;
    auto cost=eez::daily::inversion_count(p);
    return PermutationOccurrenceAlignment{cost,std::move(p)};
}

struct AndPermutationSorting {int k;std::vector<Swap> swaps;};
// Each swap must satisfy (current values x&y)==k; maximize feasible k.
// By convention a sorted input returns k=0.
inline AndPermutationSorting maximum_and_swap_sort(std::vector<int> p) {
    detail::permutation(p);int n=int(p.size());int k=-1;
    for(int i=0;i<n;++i) if(p[i]!=i) k&=p[i];
    if(k<0) return {0,{}};
    auto pos=move_detail::inverse(p);std::vector<Swap> ops;
    auto exchange=[&](int i,int j) {
        int x=p[i],y=p[j];std::swap(p[i],p[j]);pos[x]=j;pos[y]=i;ops.emplace_back(i,j);
    };
    for(int i=0;i<n;++i) if(p[i]!=i) {
        int j=pos[i],h=pos[k];
        if(i==h||j==h) exchange(i,j);
        else {exchange(i,h);exchange(i,j);exchange(j,h);}
    }
    return {k,std::move(ops)};
}

inline std::uint64_t count_distinct_single_swap_results(const std::vector<int>& a) {
    auto n=std::uint64_t(detail::size(a.size()));
    std::map<int,std::uint64_t> count;
    for(int x:a) ++count[x];
    if(n<2) return 0;
    auto ans=n*(n-1)/2;bool repeated=false;
    for(auto [x,c]:count) { (void)x; ans-=c*(c-1)/2;repeated|=c>=2; }
    return ans+std::uint64_t(repeated);
}
struct ArbitrarySwapBudgetOrder {std::vector<int> permutation;std::vector<Swap> swaps;};
inline ArbitrarySwapBudgetOrder least_permutation_by_bounded_arbitrary_swaps(std::vector<int> p,std::uint64_t k) {
    detail::permutation(p);auto pos=move_detail::inverse(p);int n=int(p.size());std::vector<Swap> ops;
    for(int i=0;i<n&&k;++i) if(p[i]!=i) {
        int j=pos[i],v=p[i];std::swap(p[i],p[j]);pos[i]=i;pos[v]=j;ops.emplace_back(i,j);--k;
    }
    return {std::move(p),std::move(ops)};
}
} // namespace eez::daily::arrangement
