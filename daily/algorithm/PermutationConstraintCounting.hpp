// https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationConstraintCounting.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationConstraintCounting.hpp
#pragma once
#include "PermutationArrangementCounting.hpp"
#include <algorithm>
#include <array>
#include <bit>
#include <cstdint>
#include <limits>
#include <numeric>
#include <vector>

namespace eez::daily::arrangement {
struct PrefixThresholdBound {
    int length, below, minimum, maximum; // number of labels < below among first length
};

namespace constraint_count_detail {
inline std::uint64_t prefix_threshold_counts(int n,
        const std::vector<PrefixThresholdBound>& bounds,std::uint32_t mod) {
    if(n<0||n>20)throw std::length_error("prefix subset counting N>20");
    std::vector<std::vector<PrefixThresholdBound>> by(n+1);
    for(auto b:bounds) {
        if(b.length<0||b.length>n||b.below<0||b.below>n||
           b.minimum<0||b.maximum<b.minimum||b.maximum>b.length)
            throw std::invalid_argument("prefix threshold constraint");
        by[b.length].push_back(b);
    }
    unsigned all=1U<<n;std::vector<std::uint64_t> dp(all);dp[0]=mod?1%mod:1;
    for(unsigned s=0;s<all;++s) {
        if(!dp[s])continue;
        int k=std::popcount(s);
        for(auto b:by[k]) {
            int count=std::popcount(s&((1U<<b.below)-1U));
            if(count<b.minimum||count>b.maximum){dp[s]=0;break;}
        }
        if(dp[s]) for(unsigned rest=(all-1)^s;rest;rest&=rest-1) {
            unsigned t=s|(rest&(-rest));dp[t]+=dp[s];if(mod)dp[t]%=mod;
        }
    }
    return dp.back();
}
} // namespace constraint_count_detail
inline std::uint32_t count_prefix_threshold_permutations(int n,
        const std::vector<PrefixThresholdBound>& bounds,std::uint32_t mod=998244353) {
    counting_detail::require_mod(mod);
    return static_cast<std::uint32_t>(constraint_count_detail::prefix_threshold_counts(n,bounds,mod));
}
inline std::uint64_t count_prefix_threshold_permutations_exact(int n,const std::vector<PrefixThresholdBound>& bounds) {
    return constraint_count_detail::prefix_threshold_counts(n,bounds,0);
}

// flags[k-1] says whether values 0,...,k-1 occupy a contiguous interval.
inline std::uint32_t count_contiguous_smallest_flags(const std::vector<int>& flags,
        std::uint32_t mod=998244353,int quadratic_limit=10000) {
    using namespace counting_detail;require_mod(mod);int n=detail::size(flags.size());
    if(n>quadratic_limit)throw std::length_error("contiguous flags quadratic limit");
    for(int x:flags)if(x!=0&&x!=1)throw std::invalid_argument("binary flag required");
    if(!n)return 1%mod;
    if(!flags.front()||!flags.back())return 0;
    std::vector<int> gaps;int last=0,maxgap=0;
    for(int i=1;i<n;++i)if(flags[i]){gaps.push_back(i-last);maxgap=std::max(maxgap,i-last);last=i;}
    auto fac=factorials(maxgap+1,mod);std::vector<M> primitive(maxgap+1);
    for(int d=1;d<=maxgap;++d) {
        primitive[d]=fac[d+1];
        for(int j=1;j<d;++j)primitive[d]=sub(primitive[d],mul(primitive[j],fac[d-j+1],mod),mod);
    }
    M ans=1%mod;for(int d:gaps)ans=mul(ans,primitive[d],mod);return ans;
}

// -1 denotes an unassigned position; every assigned value must be within distance d.
inline std::uint32_t count_banded_partial_permutations(const std::vector<int>& partial,int d,
        std::uint32_t mod=998244353,std::uint64_t work_limit=200000000) {
    using namespace counting_detail;require_mod(mod);int n=detail::size(partial.size());
    if(d<0)throw std::invalid_argument("negative distance");
    if(!n)return 1%mod;
    d=std::min(d,n-1);
    std::vector<int> seen(n,-1);
    for(int i=0;i<n;++i)if(partial[i]!=-1) {
        int x=partial[i];if(x<0||x>=n)throw std::invalid_argument("invalid assigned value");
        if(std::abs(i-x)>d||seen[x]>=0)return 0;
        seen[x]=i;
    }
    if(d==n-1){int k=std::count(partial.begin(),partial.end(),-1);M ans=1%mod;
        for(int i=1;i<=k;++i)ans=mul(ans,i,mod);
        return ans;
    }
    if(d>10)throw std::length_error("banded assignment width limit");
    int w=2*d+1;unsigned states=1U<<w;
    if(U(n)*w*states>work_limit)throw std::length_error("banded assignment work limit");
    std::vector<M> dp(states),next(states);unsigned initial=0;
    for(int b=0;b<w;++b)if(b-d<0||b-d>=n)initial|=1U<<b;
    dp[initial]=1%mod;
    for(int i=0;i<n;++i) {
        std::fill(next.begin(),next.end(),0);
        unsigned allowed=0;
        for(int b=0;b<w;++b) {
            int x=i-d+b;
            if(x>=0&&x<n&&(partial[i]==-1?(seen[x]<0):(x==partial[i])))allowed|=1U<<b;
        }
        unsigned high=(i+d+1>=n)?(1U<<(w-1)):0;
        for(unsigned mask=0;mask<states;++mask)if(dp[mask])
            for(unsigned free=allowed&~mask;free;free&=free-1) {
                unsigned filled=mask|(free&(-free));
                if(!(filled&1U))continue;
                unsigned to=(filled>>1)|high;next[to]=add(next[to],dp[mask],mod);
            }
        dp.swap(next);
    }
    return dp.back();
}

// exact[len] gives the inversion count in a prefix of that length (-1 = unconstrained).
inline std::uint32_t count_prefix_inversion_checkpoints(const std::vector<int>& exact,
        std::uint32_t mod=998244353,std::uint64_t work_limit=100000000) {
    using namespace counting_detail;require_mod(mod);
    if(exact.empty())throw std::invalid_argument("supply N+1 checkpoints");
    int n=detail::size(exact.size()-1);
    if(exact[0]!=-1&&exact[0]!=0)return 0;
    int last=0;
    for(int i=1;i<=n;++i) {
        if(exact[i]<-1)throw std::invalid_argument("negative inversion checkpoint");
        if(exact[i]>=0) {
            if(U(exact[i])>U(i)*(i-1)/2)return 0;
            last=i;
        }
    }
    if(!last) {M ans=1%mod;for(int i=1;i<=n;++i)ans=mul(ans,i,mod);return ans;}
    int cap=exact[last];if(cap==std::numeric_limits<int>::max())throw std::length_error("prefix inversion cap");
    if(U(last)*(U(cap)+1)>work_limit)throw std::length_error("prefix inversions DP budget");
    std::vector<M> dp(std::size_t(cap)+1),next(dp.size());dp[0]=1%mod;
    for(int i=1;i<=last;++i) {
        M s=0;for(int j=0;j<=cap;++j) {
            s=add(s,dp[j],mod);if(j>=i)s=sub(s,dp[j-i],mod);
            next[j]=(exact[i]<0||j==exact[i])?s:0;
        }
        dp.swap(next);
    }
    M ans=dp[cap];for(int i=last+1;i<=n;++i)ans=mul(ans,i,mod);
    return ans;
}

// Number of initial permutations yielding q by a minimum-length sequence of
// adjacent swaps whose final greater-predecessor count is <= k for every label.
inline std::uint32_t inversion_cap_sort_preimages(const std::vector<int>& q,int k,std::uint32_t mod=998244353) {
    using namespace counting_detail;require_mod(mod);detail::permutation(q);int n=int(q.size());
    if(k<0)throw std::invalid_argument("negative predecessor cap");
    FenwickTree<int> bit(n);M ans=1%mod;
    for(int i=0;i<n;++i) {
        int v=q[i],before=i-bit.prefix_sum(v+1);if(before>k)return 0;
        if(before==k)ans=mul(ans,n-v-k,mod);
        bit.add(v,1);
    }
    return ans;
}

// Counts permutations with exactly left and right record maxima seen from the two ends.
inline std::uint32_t count_two_sided_record_maxima(int n,int left,int right,
        std::uint32_t mod=998244353,std::uint64_t work_limit=100000000) {
    using namespace counting_detail;require_mod(mod);
    if(n<0||left<0||right<0)throw std::invalid_argument("record count bounds");
    if(!n)return left==0&&right==0?1%mod:0;
    if(!left||!right||left>n||right>n||U(left)+right>U(n)+1)return 0;
    U cells=(U(left)+1)*(U(right)+1);
    if(cells>work_limit/U(n)||cells>std::numeric_limits<std::size_t>::max())throw std::length_error("record DP budget");
    std::vector<M> dp(static_cast<std::size_t>(cells)),next(dp.size());
    auto id=[&](int l,int r){return std::size_t(l)*(std::size_t(right)+1)+r;};
    dp[id(1,1)]=1%mod;
    for(int i=2;i<=n;++i) {
        for(int l=1;l<=left;++l)for(int r=1;r<=right;++r)
            next[id(l,r)]=add(add(dp[id(l-1,r)],dp[id(l,r-1)],mod),mul(i-2,dp[id(l,r)],mod),mod);
        dp.swap(next);
    }
    return dp[id(left,right)];
}

struct ShuffleExpectationResidues {std::uint32_t numerator,denominator;};
// Exact rational identity modulo mod, no modular division or assumption on mod.
inline ShuffleExpectationResidues inversion_expectation_after_window_shuffle(
        const std::vector<int>& p,int k,std::uint32_t mod=998244353) {
    using namespace counting_detail;require_mod(mod);detail::permutation(p);int n=int(p.size());
    if(k<=0||k>n)throw std::invalid_argument("shuffle window length");
    FenwickTree<int> bit(n);U inv=0,inside=0;M sum=0;
    for(int i=0;i<n;++i){
        inside+=U(i-bit.prefix_sum(p[i]+1));bit.add(p[i],1);
    }
    inv=inside;bit=FenwickTree<int>(n);inside=0;
    for(int i=0;i<n;++i) {
        if(i>=k){int x=p[i-k];bit.add(x,-1);inside-=U(bit.prefix_sum(x));}
        inside+=U(std::min(i,k-1)-bit.prefix_sum(p[i]+1));bit.add(p[i],1);
        if(i+1>=k)sum=add(sum,M(inside%mod),mod);
    }
    U w=n-k+1;
    return {add(sub(mul(mul(4,w,mod),inv,mod),mul(4,sum,mod),mod),mul(w,U(k)*(k-1),mod),mod),mul(4,w,mod)};
}

// Every reflection reverses both halves of a nontrivial split. An adjacent swap
// update preserves the two aggregate statistics needed for all reflection walks.
class SplitReversalInversionIndex {
    using M=std::uint32_t;using U=std::uint64_t;
    std::vector<int> p_;M mod_,inv_=0,sum_=0,maximum_=0,n_=0;
    M residue(std::int64_t x) const {
        x%=std::int64_t(mod_);if(x<0)x+=mod_;return M(x);
    }
public:
    explicit SplitReversalInversionIndex(std::vector<int> p,M mod=998244353):p_(std::move(p)),mod_(mod) {
        using namespace counting_detail;require_mod(mod);detail::permutation(p_);
        int n=int(p_.size());if(n<2)throw std::invalid_argument("split requires N>=2");
        n_=M(U(n)%mod_);maximum_=M((U(n)*(n-1)/2)%mod_);
        FenwickTree<int> bit(n);U inv=0;
        for(int i=0;i<n;++i){inv+=U(i-bit.prefix_sum(p_[i]+1));bit.add(p_[i],1);}
        inv_=M(inv%mod_);M cur=inv_;
        for(int x:p_){sum_=add(sum_,cur,mod_);cur=add(cur,residue(std::int64_t(n)-1-2LL*x),mod_);}
    }
    void swap_adjacent(int i) {
        using namespace counting_detail;int n=int(p_.size());
        if(i<0||i>=n-1)throw std::out_of_range("adjacent swap");
        int x=p_[i],y=p_[i+1],sign=x<y?1:-1;
        inv_=add(inv_,residue(sign),mod_);
        sum_=add(sum_,residue(std::int64_t(sign)*(n-2LL*std::abs(x-y))),mod_);
        std::swap(p_[i],p_[i+1]);
    }
    M total(U steps) const {
        using namespace counting_detail;
        bool odd=steps&1U;int n=int(p_.size());
        using Pair=std::pair<M,M>; // coefficient at shift zero and at each nonzero shift
        auto product=[&](Pair a,Pair b) {
            M bb=mul(a.second,b.second,mod_);
            return Pair{add(mul(a.first,b.first,mod_),mul(n-1,bb,mod_),mod_),
                add(add(mul(a.first,b.second,mod_),mul(a.second,b.first,mod_),mod_),mul(n-2,bb,mod_),mod_)};
        };
        Pair a={1%mod_,0},b={0,1%mod_};
        for(;steps;steps>>=1,b=product(b,b))if(steps&1U)a=product(a,b);
        M base=odd?sub(maximum_,inv_,mod_):inv_;
        M all=odd?sub(mul(n_,maximum_,mod_),sum_,mod_):sum_;
        return add(mul(a.second,all,mod_),mul(sub(a.first,a.second,mod_),base,mod_),mod_);
    }
    const std::vector<int>& current() const{return p_;}
};
} // namespace eez::daily::arrangement
