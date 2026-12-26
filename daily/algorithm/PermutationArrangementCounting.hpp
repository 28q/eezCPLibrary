// https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationArrangementCounting.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationArrangementCounting.hpp
#pragma once
#include "detail/PermutationInput.hpp"
#include "InversionCount.hpp"
#include "../data-structure/FenwickTree.hpp"
#include <algorithm>
#include <array>
#include <bit>
#include <cstdint>
#include <cstdlib>
#include <limits>
#include <numeric>
#include <vector>

namespace eez::daily::arrangement {
namespace counting_detail {
using U=std::uint64_t;using M=std::uint32_t;
inline void require_mod(M mod){if(!mod)throw std::invalid_argument("positive modulus required");}
inline M add(M a,M b,M mod){return M((U(a)+b)%mod);}
inline M sub(M a,M b,M mod){return M((U(a)+mod-b)%mod);}
inline M mul(U a,U b,M mod){return M((a%mod)*(b%mod)%mod);}
inline U wide_mul(U a,U b,U mod) {
    // Used with mod<=2^33; even two reduced residues fit safely when added.
    if(!a||b<=std::numeric_limits<U>::max()/a)return a*b%mod;
    U ret=0;
    while(b){if(b&1U)ret=(ret+a)%mod;a=(a+a)%mod;b>>=1;}
    return ret;
}
inline U wide_pow(U a,unsigned n,U mod) {
    U ret=1%mod;a%=mod;
    for(;n;n>>=1,a=wide_mul(a,a,mod))if(n&1U)ret=wide_mul(ret,a,mod);
    return ret;
}
inline std::vector<M> factorials(int n,M mod) {
    std::vector<M> f(n+1,1%mod);
    for(int i=1;i<=n;++i) f[i]=mul(f[i-1],i,mod);
    return f;
}
inline M rook_inclusion_exclusion(const std::vector<M>& rook,int n,M mod) {
    auto fac=factorials(n,mod);M ans=0;
    for(int k=0;k<=n&&k<int(rook.size());++k) {
        M x=mul(rook[k],fac[n-k],mod);
        ans=(k&1)?sub(ans,x,mod):add(ans,x,mod);
    }
    return ans;
}
} // namespace counting_detail

// Count M-ary arrays A for which A is lexicographically smaller than (A[p_i]).
inline std::uint32_t count_lex_smaller_than_permutation_image(const std::vector<int>& p,
        std::uint64_t alphabet,std::uint32_t mod=998244353) {
    using namespace counting_detail;require_mod(mod);detail::permutation(p);
    int n=int(p.size()),cycles=0;std::vector<unsigned char> seen(n);
    for(int i=0;i<n;++i) if(!seen[i]) {++cycles;for(int j=i;!seen[j];j=p[j])seen[j]=1;}
    U mm=U(mod)*2;
    U a=wide_pow(alphabet,unsigned(n),mm),b=wide_pow(alphabet,unsigned(cycles),mm);
    return M(((a+mm-b)%mm)/2);
}

// Count distinct outcomes of a single round of disjoint arbitrary transpositions;
// result[k] counts exactly k chosen transpositions.
inline std::vector<std::uint32_t> count_disjoint_swap_round_outcomes(int n,int max_swaps,
        std::uint32_t mod=998244353,std::uint64_t budget=50000000) {
    using namespace counting_detail;require_mod(mod);
    if(n<0||n>100000000||max_swaps<0)throw std::invalid_argument("disjoint swaps bounds");
    int k=std::min(n/2,max_swaps);
    if(U(n+1)*U(k+1)>budget)throw std::length_error("disjoint round DP budget");
    std::vector<M> prev2(k+1),prev(k+1),cur(k+1);
    prev2[0]=prev[0]=1%mod;
    for(int i=2;i<=n;++i) {
        cur[0]=1%mod;
        for(int j=1;j<=k;++j)cur[j]=add(prev[j],mul(i-1,prev2[j-1],mod),mod);
        prev2.swap(prev);prev.swap(cur);
    }
    return prev;
}

// Exact number modulo mod of shortest adjacent-swap sorting schedules.
inline std::uint32_t count_shortest_adjacent_sort_schedules(std::vector<int> p,
        std::uint32_t mod=998244353) {
    using namespace counting_detail;require_mod(mod);detail::permutation(p);int n=int(p.size());
    if(n>9)throw std::length_error("adjacent sorting schedules N>9");
    std::vector<int> f(n+1,1);for(int i=1;i<=n;++i)f[i]=f[i-1]*i;
    std::vector<M> memo(f[n]);std::vector<unsigned char> seen(f[n]);
    auto rank=[&](){int r=0;for(int i=0;i<n;++i){int c=0;for(int j=i+1;j<n;++j)c+=p[j]<p[i];r+=f[n-1-i]*c;}return r;};
    auto dfs=[&](auto&& self)->M {
        int r=rank();
        if(seen[r])return memo[r];
        seen[r]=1;
        if(r==0)return memo[r]=1%mod;
        M ans=0;
        for(int i=0;i+1<n;++i)if(p[i]>p[i+1]){std::swap(p[i],p[i+1]);ans=add(ans,self(self),mod);std::swap(p[i],p[i+1]);}
        return memo[r]=ans;
    };
    return dfs(dfs);
}

// Sum of sum_i |p[i+1]-p[i]| over all sequences of exactly steps arbitrary swaps.
inline std::uint32_t summed_neighbor_differences_after_swaps(const std::vector<int>& p,std::uint64_t steps,
        std::uint32_t mod=998244353) {
    using namespace counting_detail;require_mod(mod);detail::permutation(p);int n=int(p.size());
    if(n<2)return 0;
    auto norm=[&](std::int64_t x){auto r=x%std::int64_t(mod);return M(r<0?r+mod:r);};
    auto pairs=std::int64_t(n)*(n-1)/2,stay=std::int64_t(n-2)*(n-3)/2+1;
    using Mat=std::array<std::array<M,3>,3>;
    Mat t{};t[0][0]=norm(stay-2);t[1][0]=1%mod;t[1][1]=norm(stay+n-4);
    t[2][1]=2%mod;t[2][2]=norm(pairs);
    auto multiply=[&](const Mat& a,const Mat& b){Mat c{};for(int i=0;i<3;++i)for(int k=0;k<3;++k)for(int j=0;j<3;++j)c[i][j]=add(c[i][j],mul(a[i][k],b[k][j],mod),mod);return c;};
    Mat power{};for(int i=0;i<3;++i)power[i][i]=1%mod;
    for(;steps;steps>>=1,t=multiply(t,t))if(steps&1U)power=multiply(power,t);
    std::vector<M> incident(n);M total=0;
    for(int x=0;x<n;++x) {
        U d=U(x)*(x+1)/2+U(n-1-x)*(n-x)/2;
        incident[x]=M(d%mod);total=add(total,incident[x],mod);
    }
    std::array<M,3> sums{};
    for(int i=0;i+1<n;++i){
        sums[0]=add(sums[0],M(std::abs(p[i]-p[i+1])%std::int64_t(mod)),mod);
        sums[1]=add(sums[1],add(incident[p[i]],incident[p[i+1]],mod),mod);
    }
    sums[2]=mul(n-1,total,mod);M ans=0;
    for(int i=0;i<3;++i)ans=add(ans,mul(power[i][0],sums[i],mod),mod);
    return ans;
}

// Count permutations r with r[i]!=p[i] and r[i]!=q[i] for every position.
inline std::uint32_t count_permutations_avoiding_two_permutations(const std::vector<int>& p,const std::vector<int>& q,
        std::uint32_t mod=1000000007,int quadratic_limit=6000) {
    using namespace counting_detail;require_mod(mod);
    if(p.size()!=q.size())throw std::invalid_argument("permutation lengths");
    detail::permutation(p);detail::permutation(q);int n=int(p.size());
    if(n>quadratic_limit)throw std::length_error("two forbidden permutations size limit");
    std::vector<int> pos(n);for(int i=0;i<n;++i)pos[p[i]]=i;
    std::vector<unsigned char> seen(n);std::vector<M> rook{M(1%mod)};
    auto path_poly=[&](int m) {
        std::vector<M> a{M(1%mod)},b{M(1%mod),M(1%mod)};
        if(!m)return a;
        for(int j=2;j<=m;++j) {
            std::vector<M> c=b;c.resize(std::max(c.size(),a.size()+1));
            for(std::size_t k=0;k<a.size();++k)c[k+1]=add(c[k+1],a[k],mod);
            a.swap(b);b.swap(c);
        }
        return b;
    };
    for(int i=0;i<n;++i) if(!seen[i]) {
        int k=0;for(int j=i;!seen[j];j=pos[q[j]]){seen[j]=1;++k;}
        std::vector<M> poly;
        if(k==1)poly={M(1%mod),M(1%mod)};
        else {
            poly=path_poly(2*k-1);auto a=path_poly(2*k-3);
            for(std::size_t j=0;j<a.size();++j)poly[j+1]=add(poly[j+1],a[j],mod);
        }
        std::vector<M> next(rook.size()+poly.size()-1);
        for(std::size_t a=0;a<rook.size();++a)for(std::size_t b=0;b<poly.size();++b)
            next[a+b]=add(next[a+b],mul(rook[a],poly[b],mod),mod);
        rook.swap(next);
    }
    return rook_inclusion_exclusion(rook,n,mod);
}

// Number of permutations with sum_i |i-p_i| == displacement, N<=100.
inline std::uint32_t count_permutations_absolute_displacement(int n,int displacement,std::uint32_t mod=1000000007) {
    using namespace counting_detail;require_mod(mod);
    if(n<0||n>100||displacement<0)throw std::invalid_argument("displacement bounds");
    if(displacement%2||displacement>n*n/2)return 0;
    int k=displacement/2;
    std::vector<std::vector<M>> dp(n+1,std::vector<M>(k+1)),next=dp;dp[0][0]=1%mod;
    for(int i=0;i<n;++i) {
        for(auto& row:next)std::fill(row.begin(),row.end(),0);
        for(int open=0;open<=std::min(i,n-i);++open)for(int sum=0;sum<=k;++sum) if(dp[open][sum]) {
            M v=dp[open][sum];
            auto push=[&](int no,int ways) {
                if(no>=0&&no<=n-i-1&&sum+no<=k)
                    next[no][sum+no]=add(next[no][sum+no],mul(v,ways,mod),mod);
            };
            push(open,2*open+1);push(open+1,1);if(open)push(open-1,open*open);
        }
        dp.swap(next);
    }
    return dp[0][k];
}

// Count p with |p[i]-i|>=x, using a banded forbidden-cell rook polynomial.
inline std::uint32_t count_band_avoiding_permutations(int n,int x,std::uint32_t mod=998244353) {
    using namespace counting_detail;require_mod(mod);
    if(n<0||n>200||x<1||x>5)throw std::invalid_argument("band DP N<=200,1<=X<=5");
    int w=2*x-1;unsigned masks=1U<<w;
    std::vector<M> dp(std::size_t(n+1)*masks),next=dp;dp[0]=1%mod;
    for(int i=0;i<n;++i) {
        std::fill(next.begin(),next.end(),0);
        unsigned valid=0;
        for(int b=0;b<w;++b){int col=i-x+1+b;if(col>=0&&col<n)valid|=1U<<b;}
        for(int k=0;k<=i;++k)for(unsigned mask=0;mask<masks;++mask) {
            M v=dp[std::size_t(k)*masks+mask];if(!v)continue;
            auto& skip=next[std::size_t(k)*masks+(mask>>1)];skip=add(skip,v,mod);
            for(unsigned bits=valid&~mask;bits;bits&=bits-1) {
                unsigned bit=bits&(-bits), nm=(mask|bit)>>1;
                auto& choose=next[std::size_t(k+1)*masks+nm];choose=add(choose,v,mod);
            }
        }
        dp.swap(next);
    }
    std::vector<M> rook(n+1);
    for(int k=0;k<=n;++k)for(unsigned mask=0;mask<masks;++mask)rook[k]=add(rook[k],dp[std::size_t(k)*masks+mask],mod);
    return rook_inclusion_exclusion(rook,n,mod);
}

// Similarity = #i for which the two adjacent comparison signs agree; N<=100.
inline std::uint32_t count_permutation_pairs_comparison_agreement(int n,int k,std::uint32_t mod=998244353) {
    using namespace counting_detail;require_mod(mod);
    if(n<0||n>100||k<0)throw std::invalid_argument("comparison pair bounds");
    if(!n)return M(k==0?1%mod:0);
    if(k>=n)return 0;
    std::vector<M> dp(k+1);dp[0]=1%mod;
    for(int len=1;len<n;++len) {
        int side=len+1;std::size_t plane=std::size_t(side)*side,oldplane=std::size_t(len)*len;
        std::vector<M> next(std::size_t(k+1)*plane),pre(plane);
        for(int g=0;g<=std::min(k,len-1);++g) {
            std::fill(pre.begin(),pre.end(),0);
            for(int a=0;a<len;++a)for(int b=0;b<len;++b) {
                M v=dp[std::size_t(g)*oldplane+std::size_t(a)*len+b];
                pre[std::size_t(a+1)*side+b+1]=add(v,
                    sub(add(pre[std::size_t(a)*side+b+1],pre[std::size_t(a+1)*side+b],mod),
                        pre[std::size_t(a)*side+b],mod),mod);
            }
            M total=pre.back();
            for(int a=0;a<=len;++a)for(int b=0;b<=len;++b) {
                std::size_t t=std::size_t(a)*side+b;
                M lo=pre[t],hi=add(sub(sub(total,pre[std::size_t(a)*side+len],mod),
                         pre[std::size_t(len)*side+b],mod),lo,mod);
                M same=add(lo,hi,mod);
                auto& different=next[std::size_t(g)*plane+t];different=add(different,sub(total,same,mod),mod);
                if(g<k){auto& agree=next[std::size_t(g+1)*plane+t];agree=add(agree,same,mod);}
            }
        }
        dp.swap(next);
    }
    M ans=0;for(std::size_t i=std::size_t(k)*n*n;i<dp.size();++i)ans=add(ans,dp[i],mod);
    return ans;
}

// Sum inversion counts of all arrays obtained by reversing each nonempty interval once.
inline std::uint32_t summed_inversions_of_all_single_reversals(const std::vector<int>& a,
        std::uint32_t mod=998244353) {
    using namespace counting_detail;require_mod(mod);int n=detail::size(a.size());
    auto values=a;std::sort(values.begin(),values.end());values.erase(std::unique(values.begin(),values.end()),values.end());
    FenwickTree<U> fw(values.size());
    M ans=mul(eez::daily::inversion_count(a),U(n)*(n+1)/2,mod);U weights=0;
    for(int j=0;j<n;++j) {
        auto pos=std::size_t(std::lower_bound(values.begin(),values.end(),a[j])-values.begin());
        U less=fw.prefix_sum(pos),greater=weights-fw.prefix_sum(pos+1);
        ans=add(ans,mul(sub(M(less%mod),M(greater%mod),mod),n-j,mod),mod);
        fw.add(pos,U(j+1));weights+=U(j+1);
    }
    return ans;
}
} // namespace eez::daily::arrangement
