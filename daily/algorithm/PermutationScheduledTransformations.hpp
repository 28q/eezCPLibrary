// https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationScheduledTransformations.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationScheduledTransformations.hpp
#pragma once
#include "detail/PermutationInput.hpp"
#include "InversionCount.hpp"
#include "../data-structure/SegmentTree.hpp"
#include <algorithm>
#include <cstdint>
#include <numeric>
#include <iterator>
#include <optional>
#include <vector>

namespace eez::daily::arrangement {
// Query a token's final position if the half-open interval [l,r) of a fixed
// arbitrary-transposition schedule is omitted. Tokens start at their labels.
class OmittedSwapIntervalIndex {
    using Event=std::pair<int,int>;
    int n_,q_;
    std::vector<std::vector<Event>> prefix_,suffix_;
public:
    OmittedSwapIntervalIndex(int n,const std::vector<Swap>& swaps)
        : n_(n),q_(detail::size(swaps.size())) {
        if(n<0||n>100000000) throw std::length_error("swap index N");
        prefix_.resize(n);suffix_.resize(n);std::vector<int> state(n);std::iota(state.begin(),state.end(),0);
        for(int i=0;i<n;++i){prefix_[i].emplace_back(0,i);suffix_[i].emplace_back(q_,i);}
        for(int t=0;t<q_;++t) {
            auto [i,j]=swaps[t];if(i<0||j<0||i>=n||j>=n)throw std::out_of_range("scheduled swap index");
            if(i==j)continue;
            std::swap(state[i],state[j]);prefix_[state[i]].emplace_back(t+1,i);prefix_[state[j]].emplace_back(t+1,j);
        }
        std::iota(state.begin(),state.end(),0);
        for(int t=q_-1;t>=0;--t) {
            auto [i,j]=swaps[t];if(i==j)continue;
            std::swap(state[i],state[j]);suffix_[i].emplace_back(t,state[i]);suffix_[j].emplace_back(t,state[j]);
        }
        for(auto& v:suffix_)std::reverse(v.begin(),v.end());
    }
    int position(int token,int l,int r) const {
        if(token<0||token>=n_||l<0||l>r||r>q_)throw std::out_of_range("omission query");
        const auto& pre=prefix_[token];
        auto i=std::upper_bound(pre.begin(),pre.end(),Event{l,n_});
        int at=std::prev(i)->second;
        const auto& suf=suffix_[at];
        auto j=std::lower_bound(suf.begin(),suf.end(),Event{r,-1});
        return j->second;
    }
};

// For each stride k=1..N, repeated free cyclic left rotations by k.
// Return the minimum inversion count for stride k at result[k-1].
inline std::vector<std::uint64_t> minimum_rotation_inversions_all_strides(const std::vector<int>& a) {
    int n=detail::size(a.size());if(!n)return {};
    auto sorted=a;std::sort(sorted.begin(),sorted.end());
    std::vector<std::uint64_t> cost(n),by_divisor(n+1),out(n);
    std::int64_t inv=static_cast<std::int64_t>(eez::daily::inversion_count(a));
    for(int i=0;i<n;++i) {
        cost[i]=std::uint64_t(inv);
        int smaller=int(std::lower_bound(sorted.begin(),sorted.end(),a[i])-sorted.begin());
        int greater=int(sorted.end()-std::upper_bound(sorted.begin(),sorted.end(),a[i]));
        inv+=greater-smaller;
    }
    for(int d=1;d<=n;++d) if(n%d==0) {
        auto best=cost[0];for(int s=d;s<n;s+=d)best=std::min(best,cost[s]);by_divisor[d]=best;
    }
    for(int k=1;k<=n;++k)out[k-1]=by_divisor[std::gcd(n,k)];
    return out;
}

struct CyclicMatchMaximum {int matches,left_shift;};
inline CyclicMatchMaximum maximum_cyclic_permutation_matches(const std::vector<int>& p,const std::vector<int>& q) {
    if(p.size()!=q.size())throw std::invalid_argument("rotation lengths");
    detail::permutation(p);detail::permutation(q);int n=int(p.size());
    if(!n)return {0,0};
    std::vector<int> pos(n),count(n);
    for(int i=0;i<n;++i)pos[p[i]]=i;
    for(int i=0;i<n;++i)++count[(pos[q[i]]-i+n)%n];
    int shift=int(std::max_element(count.begin(),count.end())-count.begin());
    return {count[shift],shift};
}

// List all pairs (i,j),i<j, lexicographically, apply swaps on [l,r) of that list.
inline std::vector<int> apply_lexicographic_pair_swap_interval(std::vector<int> a,std::uint64_t l,std::uint64_t r) {
    int n=detail::size(a.size());std::uint64_t total=std::uint64_t(n)*(n?n-1:0)/2;
    if(l>r||r>total)throw std::out_of_range("lex pair interval");
    if(l==r)return a;
    std::uint64_t start=0;int full_l=-1,full_r=-1;
    auto flush=[&]() {
        if(full_l<0)return;
        int k=full_r-full_l;
        std::rotate(a.begin()+full_l,a.end()-k,a.end());
        std::reverse(a.begin()+full_l,a.begin()+full_l+k);
        full_l=full_r=-1;
    };
    for(int i=0;i+1<n;++i) {
        auto end=start+std::uint64_t(n-i-1);
        auto lo=std::max(l,start),hi=std::min(r,end);
        if(lo<hi) {
            if(lo==start&&hi==end) {
                if(full_l<0)full_l=i;
                full_r=i+1;
            } else {
                flush();
                for(int j=i+1+int(lo-start);j<i+1+int(hi-start);++j)std::swap(a[i],a[j]);
            }
        }
        start=end;if(start>=r)break;
    }
    flush();return a;
}

// Sweep each given prefix left to right with adjacent compare-exchanges once.
// Prefix lengths must be nondecreasing. Return the inversion count after each.
inline std::vector<std::uint64_t> nondecreasing_prefix_bubble_inversions(
        const std::vector<int>& p,const std::vector<int>& lengths) {
    detail::permutation(p);int n=int(p.size()),m=detail::size(lengths.size());
    auto prof=eez::daily::inversion_profile(p);auto inv=prof.total;
    std::vector<int> expire(m+1);std::vector<std::uint64_t> out;out.reserve(m);
    int active=0,added=0;
    for(int t=0;t<m;++t) {
        int k=lengths[t];
        if(k<added||k>n)throw std::invalid_argument("prefix lengths");
        active-=expire[t];
        while(added<k) {
            auto d=prof.greater_before[added++];
            if(d) {
                ++active;
                if(d<=std::size_t(m-t))++expire[t+d];
            }
        }
        inv-=std::uint64_t(active);out.push_back(inv);
    }
    return out;
}

// O(1) queries, swapping positions and replacing the whole permutation by its inverse.
class InverseSwapPermutation {
    std::vector<int> p_,inv_;bool inverse_=false;
public:
    explicit InverseSwapPermutation(std::vector<int> p):p_(std::move(p)),inv_(p_.size()) {
        detail::permutation(p_);for(int i=0;i<int(p_.size());++i)inv_[p_[i]]=i;
    }
    void invert(){inverse_=!inverse_;}
    int value_at(int i) const {return current().at(std::size_t(i));}
    int position_of(int x) const {return (inverse_?p_:inv_).at(std::size_t(x));}
    void swap_positions(int i,int j) {
        auto& a=inverse_?inv_:p_;auto& b=inverse_?p_:inv_;
        int x=a.at(std::size_t(i)),y=a.at(std::size_t(j));std::swap(a[i],a[j]);b[x]=j;b[y]=i;
    }
    const std::vector<int>& current() const {return inverse_?inv_:p_;}
};

// Each query swaps the positions of the minimum and maximum value in [l,r).
class IntervalExtremaSwapPermutation {
    using X=std::pair<int,int>;
    struct Op {X operator()(X a,X b)const{return {std::min(a.first,b.first),std::max(a.second,b.second)};}};
    std::vector<int> p_,pos_;
    eez::daily::SegmentTree<X,Op> tree_;
    static std::vector<X> data(const std::vector<int>& p) {
        detail::permutation(p);std::vector<X> v;v.reserve(p.size());for(int x:p)v.emplace_back(x,x);return v;
    }
public:
    explicit IntervalExtremaSwapPermutation(std::vector<int> p)
        :p_(std::move(p)),pos_(p_.size()),tree_(data(p_),{int(p_.size()),-1},Op{}) {
        for(int i=0;i<int(p_.size());++i)pos_[p_[i]]=i;
    }
    std::optional<Swap> swap_extrema(int l,int r) {
        if(l<0||r<l||r>int(p_.size()))throw std::out_of_range("extrema interval");
        if(r-l<2)return std::nullopt;
        auto [x,y]=tree_.fold(l,r);int i=pos_[x],j=pos_[y];
        std::swap(p_[i],p_[j]);pos_[x]=j;pos_[y]=i;
        tree_.set(i,{y,y});tree_.set(j,{x,x});return Swap{i,j};
    }
    const std::vector<int>& current() const {return p_;}
};
} // namespace eez::daily::arrangement
