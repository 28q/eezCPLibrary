// https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationStatisticalCounts.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationStatisticalCounts.hpp
#pragma once
#include "PermutationArrangementCounting.hpp"
#include "PermutationWeightedCounting.hpp"
#include <map>

namespace eez::daily::arrangement {
// Minimum operations sorting each permutation of length 3N using prefix/suffix
// sorts of exactly 2N elements. Sum minima over all permutations.
// The modulus must be a prime greater than 3N.
inline std::uint32_t sum_shortest_equal_prefix_suffix_sorts(int n,std::uint32_t mod){
    using namespace counting_detail;
    if(n<=0||n>1000000||U(mod)<=3*U(n))throw std::invalid_argument("prefix suffix sum bounds/prime");
    auto fac=factorials(3*n,mod);std::vector<M> ifac(3*n+1);ifac[3*n]=M(wide_pow(fac[3*n],mod-2,mod));
    for(int i=3*n;i>0;--i)ifac[i-1]=mul(ifac[i],i,mod);
    auto choose=[&](int a,int b){return mul(mul(fac[a],ifac[b],mod),ifac[a-b],mod);};
    M both=0;for(int a=0;a<=n;++a){M x=choose(n,a);both=add(both,mul(mul(x,x,mod),choose(n+a,n),mod),mod);}
    both=mul(both,mul(mul(fac[n],fac[n],mod),fac[n],mod),mod);
    M one_direction=mul(mul(fac[2*n],fac[2*n],mod),ifac[n],mod);
    return add(add(sub(sub(mul(3,fac[3*n],mod),mul(2,fac[2*n],mod),mod),mul(2,one_direction,mod),mod),both,mod),sub(fac[n],1%mod,mod),mod);
}

// Count strictly increasing then strictly decreasing permutations, both sides
// of the unique maximum nonempty, under two specified position/value pairs.
inline std::uint32_t count_bitonic_permutations_with_two_entries(int n,int i,int j,int x,int y){
    using namespace counting_detail;constexpr M mod=1000000007;
    if(n<0||n>1000000||i<0||i>=n||j<0||j>=n||x<0||x>=n||y<0||y>=n||i==j||x==y)throw std::invalid_argument("bitonic fixed entries");
    if(n<3)return 0;
    auto fac=factorials(n,mod);std::vector<M> ifac(n+1);ifac[n]=M(wide_pow(fac[n],mod-2,mod));for(int k=n;k>0;--k)ifac[k-1]=mul(ifac[k],k,mod);
    auto choose=[&](int a,int b){return b<0||b>a?M(0):mul(mul(fac[a],ifac[b],mod),ifac[a-b],mod);};
    M result=0;
    for(int sx=0;sx<(x==n-1?1:2);++sx)for(int sy=0;sy<(y==n-1?1:2);++sy){
        std::map<int,int> constraints{{0,0}};
        auto put=[&](int prefix,int count){if(count<0||count>prefix)return false;auto [it,ok]=constraints.emplace(prefix,count);return ok||it->second==count;};
        auto fix=[&](int index,int value,bool left){
            if(value==n-1)return index>0&&index<n-1&&put(n-1,index);
            int less=left?index:value-(n-1-index);
            return put(value,less)&&put(value+1,less+left);
        };
        if(!fix(i,x,sx==0)||!fix(j,y,sy==0))continue;
        int prev=0,sum=0;M ans=1;bool all_empty=true,all_full=true;
        for(auto [pos,c]:constraints){ans=mul(ans,choose(pos-prev,c-sum),mod);prev=pos;sum=c;all_empty&=c==0;all_full&=c==pos;}
        if(!ans)continue;
        if(prev<n-1)ans=mul(ans,wide_pow(2,unsigned(n-1-prev),mod),mod);
        if(all_empty)ans=sub(ans,1,mod);
        if(all_full)ans=sub(ans,1,mod);
        result=add(result,ans,mod);
    }
    return result;
}

// Uniform random unordered pair of indices, compare-exchange if inverted.
// Count failed/no-op attempts as operations; exact expectation modulo 998244353.
inline std::uint32_t expected_random_binary_sort_attempts(const std::vector<int>& a){
    using namespace weighted_count_detail;int n=detail::size(a.size());if(n>=int(prime))throw std::length_error("binary expectation modulus");
    int z=0;for(int x:a){if(x!=0&&x!=1)throw std::invalid_argument("binary sorting value");z+=x==0;}
    int wrong=std::accumulate(a.begin(),a.begin()+z,0);if(!wrong)return 0;
    std::vector<M> inverse(wrong+1,1);M sum=1;
    for(int i=2;i<=wrong;++i){inverse[i]=sub(0,mul(prime/i,inverse[prime%i]));sum=add(sum,mul(inverse[i],inverse[i]));}
    return mul((U(n)*(n-1)/2)%prime,sum);
}

// Count distinct permutations reachable from identity in exactly j arbitrary
// transpositions, for all j=0..K. K<=200, n may be large.
inline std::vector<std::uint32_t> count_exact_transposition_outcomes(int n,int k,std::uint32_t mod=1000000007){
    using namespace counting_detail;
    if(n<0||n>1000000000||k<0||k>200||mod<=std::uint32_t(2*k))throw std::invalid_argument("transposition distribution bounds/prime");
    std::vector<M> ans(k+1);ans[0]=1%mod;if(n<2)return ans;
    int max_support=std::min(n,2*k);
    std::vector<M> choose(max_support+1,1),inverse(max_support+1,1);
    for(int s=1;s<=max_support;++s){if(s>1)inverse[s]=sub(0,mul(mod/s,inverse[mod%s],mod),mod);choose[s]=mul(mul(choose[s-1],n-s+1,mod),inverse[s],mod);}
    std::vector<std::vector<M>> dp(max_support+1,std::vector<M>(k+1));dp[0][0]=1;
    for(int s=2;s<=max_support;++s)for(int d=1;d<=k;++d){dp[s][d]=mul(s-1,add(dp[s-1][d-1],dp[s-2][d-1],mod),mod);ans[d]=add(ans[d],mul(choose[s],dp[s][d],mod),mod);}
    for(int d=2;d<=k;++d)ans[d]=add(ans[d],ans[d-2],mod);
    return ans;
}

// Uniformly fill the distinct missing labels of a partial permutation.
// Expected inversion count modulo 998244353.
inline std::optional<std::uint32_t> expected_partial_permutation_inversions(const std::vector<int>& a){
    using namespace weighted_count_detail;int n=detail::size(a.size());if(n>=int(prime))throw std::length_error("partial expectation modulus");
    std::vector<unsigned char> used(n);int holes=0;
    for(int x:a)if(x==-1)++holes;else{if(x<0||x>=n||used[x])return std::nullopt;used[x]=1;}
    M expected=mul((U(holes)*(holes?U(holes-1):0)/2)%prime,(prime+1)/2);
    M inv_h=holes?power(M(holes),prime-2):0;std::vector<int> missing(n+1);for(int i=0;i<n;++i)missing[i+1]=missing[i]+!used[i];
    FenwickTree<int> bit(n);int left_holes=0,known=0;
    for(int x:a){
        if(x==-1){++left_holes;continue;}
        expected=add(expected,M(known-bit.prefix_sum(x+1)));
        M mixed=add(mul(left_holes,holes-missing[x]),mul(holes-left_holes,missing[x]));
        expected=add(expected,mul(inv_h,mixed));++known;bit.add(x,1);
    }
    return expected;
}
} // namespace eez::daily::arrangement
