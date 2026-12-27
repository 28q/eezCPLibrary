// https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationImplicitOrderQueries.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationImplicitOrderQueries.hpp
#pragma once
#include "detail/PermutationInput.hpp"
#include <algorithm>
#include <array>
#include <bit>
#include <cstdint>
#include <limits>
#include <numeric>
namespace eez::daily::arrangement {
// Long permutation starting from identity, advanced by an unsigned 64-bit lexicographic rank.
class LexPermutationAdvanceRangeSum {
    int n_,m_;std::uint64_t rank_=0;std::array<std::uint64_t,21> fac_{};std::vector<int> tail_;
    void rebuild(){
        tail_.clear();std::vector<int> free(m_);std::iota(free.begin(),free.end(),n_-m_);
        auto rank=rank_;for(int i=m_-1;i>=0;--i){auto d=rank/fac_[i];rank%=fac_[i];tail_.push_back(free[d]);free.erase(free.begin()+std::ptrdiff_t(d));}
    }
    static std::int64_t triangular(int n){return std::int64_t(n)*(n-1)/2;}
public:
    explicit LexPermutationAdvanceRangeSum(int n):n_(n),m_(std::min(n,21)){
        if(n<0||n>100000000)throw std::invalid_argument("long permutation size");
        fac_[0]=1;for(int i=1;i<=20;++i)fac_[i]=fac_[i-1]*i;rebuild();
    }
    std::uint64_t rank()const{return rank_;}
    void advance(std::uint64_t delta){
        if(delta>std::numeric_limits<std::uint64_t>::max()-rank_||(n_<=20&&rank_+delta>=fac_[n_]))throw std::out_of_range("lexicographic rank");
        rank_+=delta;rebuild();
    }
    int at(int i)const{if(i<0||i>=n_)throw std::out_of_range("permutation position");return i<n_-m_?i:tail_[i-(n_-m_)];}
    std::int64_t sum(int l,int r)const{
        if(l<0||l>r||r>n_)throw std::out_of_range("permutation range");
        int end=std::min(r,n_-m_);std::int64_t s=l<end?triangular(end)-triangular(l):0;
        for(int i=std::max(l,n_-m_);i<r;++i)s+=at(i);
        return s;
    }
};
class XorIndexRangeSum {
    int n_,mask_=0;std::vector<std::int64_t> tree_;
    std::int64_t query(int node,int lo,int hi,int l,int r)const{
        if(l<=lo&&hi<=r)return tree_[node];
        if(r<=lo||hi<=l)return 0;
        int mid=(lo+hi)/2,flip=bool(mask_&(mid-lo));
        return query(2*node+flip,lo,mid,l,r)+query(2*node+(flip^1),mid,hi,l,r);
    }
public:
    explicit XorIndexRangeSum(const std::vector<int>& a):n_(detail::size(a.size())){
        if(n_<=0||!std::has_single_bit(unsigned(n_))||n_>(1<<26))throw std::invalid_argument("XOR range size");
        tree_.resize(2*n_);std::copy(a.begin(),a.end(),tree_.begin()+n_);
        for(int i=n_-1;i;--i)tree_[i]=tree_[2*i]+tree_[2*i+1];
    }
    void reverse_blocks(int bits){if(bits<0||bits>std::countr_zero(unsigned(n_)))throw std::out_of_range("reverse bits");mask_^=(1<<bits)-1;}
    void swap_halves(int bit){if(bit<0||bit>=std::countr_zero(unsigned(n_)))throw std::out_of_range("swap bit");mask_^=1<<bit;}
    int mask()const{return mask_;}
    void set(int i,int x){if(i<0||i>=n_)throw std::out_of_range("XOR range index");i=(i^mask_)+n_;tree_[i]=x;for(i/=2;i;i/=2)tree_[i]=tree_[i*2]+tree_[i*2+1];}
    std::int64_t sum(int l,int r)const{if(l<0||l>r||r>n_)throw std::out_of_range("XOR sum range");return l==r?0:query(1,0,n_,l,r);}
};
inline std::vector<int> maximum_prefix_difference_weighted_inversion_permutation(const std::vector<int>& weights) {
    int n=detail::size(weights.size());std::vector<std::int64_t> s(n);std::vector<int> pos(n),p(n);
    for(int i=1;i<n;++i)s[i]=s[i-1]+weights[i-1];
    std::iota(pos.begin(),pos.end(),0);
    std::sort(pos.begin(),pos.end(),[&](int i,int j){return s[i]!=s[j]?s[i]>s[j]:i<j;});
    for(int i=0;i<n;++i)p[pos[i]]=i;
    return p;
}
inline std::vector<int> even_window_balanced_permutation(int n,int k){
    if(n<1||k<2||k>n||k%2)throw std::invalid_argument("even window size");
    detail::size(n);std::vector<int> p(n);int next=0;
    for(int r=0;r<k;++r){int m=(n-1-r)/k+1;for(int i=0;i<m;++i)p[r+i*k]=next+(r%2?m-1-i:i);next+=m;}
    return p;
}
inline std::vector<int> arrange_nondecreasing_neighbor_gaps(std::vector<int> a){
    int n=detail::size(a.size());if(n<=1)return a;
    std::sort(a.begin(),a.end());std::vector<int> b;b.reserve(n);int l=(n-1)/2,r=l+1;b.push_back(a[l--]);
    while(l>=0||r<n){if(r<n)b.push_back(a[r++]);if(l>=0)b.push_back(a[l--]);}return b;
}
// 1-based rank and label, for 1..n sorted by v_2 then magnitude.
inline std::uint64_t kth_label_by_two_adic_order(std::uint64_t n,std::uint64_t k){
    if(!k||k>n)throw std::out_of_range("two-adic order rank");
    std::uint64_t f=1;
    for(;;){auto odds=n/2+n%2;if(k<=odds)return f*(2*(k-1)+1);k-=odds;n/=2;f*=2;}
}
}
