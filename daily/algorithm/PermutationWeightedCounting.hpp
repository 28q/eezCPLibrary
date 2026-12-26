// https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationWeightedCounting.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationWeightedCounting.hpp
#pragma once
#include "PermutationArrangementCounting.hpp"
#include "PermutationRestrictedMovePlans.hpp"
#include <algorithm>
#include <array>
#include <bit>
#include <cmath>
#include <cstdint>
#include <map>
#include <numeric>
#include <vector>

namespace eez::daily::arrangement {

// Count original permutations producing the supplied partial observation after
// one complete left-to-right bubble sweep. -1 = unknown.
inline std::uint32_t count_partial_bubble_sweep_preimages(std::vector<int> q,
        std::uint32_t mod=998244353,int limit=5000) {
    using namespace counting_detail;require_mod(mod);int n=detail::size(q.size());
    if(n>limit)throw std::length_error("bubble preimages quadratic limit");
    if(!n)return 1%mod;
    if(q.back()!=-1&&q.back()!=n-1)return 0;
    q.back()=n-1;std::vector<int> pos(n,-1),pref(n+1);int holes=0;
    for(int i=0;i<n;++i){
        if(q[i]>=0){if(q[i]>=n)throw std::invalid_argument("bubble observed label");if(pos[q[i]]>=0)return 0;pos[q[i]]=i;}
        else if(q[i]!=-1)throw std::invalid_argument("bubble unknown marker");
        pref[i+1]=pref[i]+(q[i]<0);
    }
    holes=pref.back();std::vector<M> dp(n),next(n);dp[n-1]=1%mod;
    for(int v=n-2;v>=0;--v) {
        std::fill(next.begin(),next.end(),0);
        if(pos[v]>=0){
            int j=pos[v];for(int i=0;i<n;++i)if(dp[i]){
                int t=std::min(i,j);next[t]=add(next[t],mul(j<i?2:1,dp[i],mod),mod);
            }
        } else {
            M suffix=0;
            for(int i=n-1;i>=0;--i) {
                if(q[i]<0)next[i]=add(next[i],mul(2,suffix,mod),mod);
                if(dp[i]&&holes>=pref[i])next[i]=add(next[i],mul(holes-pref[i],dp[i],mod),mod);
                suffix=add(suffix,dp[i],mod);
            }
            --holes;
        }
        dp.swap(next);
    }
    M ans=0;for(M x:dp)ans=add(ans,x,mod);return ans;
}

// Count distinct vectors of fixed adjacent pair minima obtainable from
// completions of a partial 0-based permutation (-1 denotes a hole).
inline std::uint32_t count_partial_pair_minimum_projections(const std::vector<int>& a,
        std::uint32_t mod=1000000007,int limit=300) {
    using namespace counting_detail;require_mod(mod);
    int len=detail::size(a.size());if(len%2)throw std::invalid_argument("pair projection length");
    int n=len/2;if(n>limit)throw std::length_error("pair projection DP size");
    std::vector<int> type(len,0);std::vector<unsigned char> seen(len);int blanks=0;
    for(int x:a)if(x!=-1){if(x<0||x>=len)throw std::invalid_argument("partial pair label");if(seen[x])return 0;seen[x]=1;}
    for(int i=0;i<len;i+=2){
        int x=a[i],y=a[i+1];if(x<0&&y<0)++blanks;
        else if(x<0||y<0)type[std::max(x,y)]=1;
        else type[x]=type[y]=2;
    }
    std::size_t side=std::size_t(n)+1;std::vector<M> dp(side*side),next(dp.size());
    auto id=[&](int stock,int waiting){return std::size_t(stock)*side+waiting;};
    dp[0]=1%mod;int free_count=0,fixed_count=0;
    for(int v=len-1;v>=0;--v)if(type[v]!=2){
        std::fill(next.begin(),next.end(),0);
        for(int s=0;s<=n;++s)for(int w=0;w<=n;++w)if(dp[id(s,w)]){
            M value=dp[id(s,w)];int num=free_count-fixed_count+w-s;
            if(num<0||num%2||num/2>blanks)continue;
            int remaining=blanks-num/2;
            auto put=[&](int stock,int waiting,unsigned mult){if(stock>=0&&stock<=n&&waiting>=0&&waiting<=n){
                auto& x=next[id(stock,waiting)];x=add(x,mul(value,mult,mod),mod);}};
            if(type[v]==0){put(s+1,w,1);if(w)put(s,w-1,w);if(s&&remaining)put(s-1,w,remaining);}
            else {put(s,w+1,1);if(s)put(s-1,w,1);}
        }
        if(type[v]==0)++free_count;else ++fixed_count;
        dp.swap(next);
    }
    return dp[0];
}

// Sum of distance-weighted inversions after every sequence of K literal
// nonempty interval reversal choices, including singleton no-op intervals.
inline std::uint32_t summed_distance_weighted_inversions_after_reversals(const std::vector<int>& p,
        std::uint64_t steps,std::uint32_t mod=998244353) {
    using namespace counting_detail;require_mod(mod);detail::permutation(p);int n=int(p.size());
    U m=U(mod)*2;
    auto residue=[&](std::int64_t x){x%=std::int64_t(m);if(x<0)x+=m;return U(x);};
    auto pow=[&](U a,U k){U ret=1%m;a%=m;for(;k;k>>=1,a=wide_mul(a,a,m))if(k&1U)ret=wide_mul(ret,a,m);return ret;};
    U total=U(n)*(n+1)/2,all=pow(total,steps),constant=0,variable=0;
    for(int i=0;i<n;++i){
        constant=(constant+residue(2LL*i*i-std::int64_t(n-1)*p[i]))%m;
        U factor=total-U(i+1)*(n-i);
        U coeff=residue((2LL*i-n+1)*p[i]);
        variable=(variable+wide_mul(coeff,pow(factor,steps),m))%m;
    }
    return M(((wide_mul(constant,all,m)+m-variable)%m)/2);
}

// Exactly M choices of a decimal digit column, stable-sort ascending each time.
// K<=18, values in [0,10^K). Count choices producing b, not distinct outputs.
inline std::uint32_t count_stable_digit_sort_schedules(const std::vector<std::uint64_t>& a,
        const std::vector<std::uint64_t>& b,int k,std::uint64_t steps,std::uint32_t mod=998244353) {
    using namespace counting_detail;require_mod(mod);
    if(k<1||k>18)throw std::invalid_argument("decimal digit count");
    U bound=1;for(int i=0;i<k;++i)bound*=10;
    for(auto x:a)if(x>=bound)throw std::invalid_argument("decimal digit range");
    for(auto x:b)if(x>=bound)throw std::invalid_argument("decimal digit range");
    auto alignment=move_detail::stable_occurrence_map(a,b);if(!alignment)return 0;
    auto pos=move_detail::inverse(*alignment);unsigned states=1U<<k,all=states-1;
    std::vector<unsigned> bad(states);std::vector<unsigned char> unresolved(states);
    for(int i=1;i<int(b.size());++i) {
        unsigned diff=0,descending=0;U x=b[i-1],y=b[i];
        for(int j=0;j<k;++j){unsigned dx=x%10,dy=y%10;x/=10;y/=10;if(dx!=dy)diff|=1U<<j;if(dx>dy)descending|=1U<<j;}
        bad[diff]|=descending;if(pos[i-1]>pos[i])unresolved[diff]=1;
    }
    for(int j=0;j<k;++j)for(unsigned s=0;s<states;++s)if(s&(1U<<j)){
        bad[s]|=bad[s^(1U<<j)];unresolved[s]|=unresolved[s^(1U<<j)];
    }
    std::vector<M> dp(states),orders(k+1);dp[0]=1%mod;
    for(unsigned s=0;s<states;++s)if(dp[s]){
        unsigned rest=all^s;if(!unresolved[rest])orders[std::popcount(s)]=add(orders[std::popcount(s)],dp[s],mod);
        for(unsigned eligible=rest&~bad[rest];eligible;eligible&=eligible-1){
            unsigned t=s|(eligible&(-eligible));dp[t]=add(dp[t],dp[s],mod);
        }
    }
    // Stirling second kind S(steps,j) counts words with a specified recency
    // order of exactly j symbols: partition the word positions by symbol.
    using Matrix=std::vector<std::vector<M>>;int d=k+1;
    auto product=[&](const Matrix& x,const Matrix& y){
        Matrix z(d,std::vector<M>(d));for(int i=0;i<d;++i)for(int h=0;h<d;++h)if(x[i][h])
            for(int j=0;j<d;++j)if(y[h][j])z[i][j]=add(z[i][j],mul(x[i][h],y[h][j],mod),mod);
        return z;
    };
    Matrix base(d,std::vector<M>(d)),power(d,std::vector<M>(d));
    for(int i=0;i<d;++i){power[i][i]=1%mod;base[i][i]=M(U(i)%mod);if(i)base[i][i-1]=1%mod;}
    for(;steps;steps>>=1,base=product(base,base))if(steps&1U)power=product(base,power);
    M ans=0;for(int j=0;j<d;++j)ans=add(ans,mul(power[j][0],orders[j],mod),mod);return ans;
}

namespace weighted_count_detail {
inline constexpr std::uint32_t prime=998244353;
using M=std::uint32_t;using U=std::uint64_t;
inline M add(M a,M b){M x=a+b;return x>=prime?x-prime:x;}
inline M sub(M a,M b){return a>=b?a-b:a+prime-b;}
inline M mul(U a,U b){return M(a*b%prime);}
inline M power(M a,U k){M x=1;for(;k;k>>=1,a=mul(a,a))if(k&1U)x=mul(x,a);return x;}
struct Binomial {
    std::vector<M> fac,ifac,pow2;
    explicit Binomial(int n):fac(n+1,1),ifac(n+1,1),pow2(n+1,1){
        for(int i=1;i<=n;++i){fac[i]=mul(fac[i-1],i);pow2[i]=add(pow2[i-1],pow2[i-1]);}
        ifac[n]=power(fac[n],prime-2);
        for(int i=n;i>0;--i)ifac[i-1]=mul(ifac[i],i);
    }
    M choose(int n,int k)const{
        return n<0||k<0||k>n?0:mul(mul(fac[n],ifac[k]),ifac[n-k]);}
};
} // namespace weighted_count_detail

// Sum ordinary inversion counts after sorting the chosen positions for all
// 2^N subsets (including empty subset); modulo 998244353.
inline std::uint32_t summed_inversions_after_all_subsequence_sorts(const std::vector<int>& p,int limit=200000) {
    using namespace weighted_count_detail;detail::permutation(p);int n=int(p.size());
    if(n>limit||n>=int(prime))throw std::length_error("subsequence inversion query limit");
    if(n<2)return 0;
    struct Query {int k,c;};std::vector<Query> queries;Binomial bin(n);U total_inv=0;
    FenwickTree<int> bit(n);
    for(int i=0;i<n;++i){
        int smaller=bit.prefix_sum(p[i]),b=i-smaller,c=p[i]-smaller;total_inv+=b;
        if(b&&c)queries.push_back({b+c,c});
        bit.add(p[i],1);
    }
    int block=int(std::sqrt(double(n)))+1;
    std::sort(queries.begin(),queries.end(),[&](Query a,Query b){
        int x=a.k/block,y=b.k/block;if(x!=y)return x<y;
        return (x&1)?a.c>b.c:a.c<b.c;
    });
    constexpr M half=(prime+1)/2;int k=0,s=0;M prefix=1,reduction=0;
    for(auto q:queries){
        while(k<q.k){prefix=sub(add(prefix,prefix),bin.choose(k,s));++k;}
        while(k>q.k){--k;prefix=mul(add(prefix,bin.choose(k,s)),half);}
        while(s<q.c-1){++s;prefix=add(prefix,bin.choose(k,s));}
        while(s>q.c-1){prefix=sub(prefix,bin.choose(k,s));--s;}
        // Sum 2 min(X,Y) over all choices of greater-left and smaller-right subsets.
        M score=add(mul(q.c,bin.pow2[k]),mul(M((std::int64_t(k)-2LL*q.c+prime)%prime),prefix));
        score=sub(score,mul(k,bin.choose(k-1,q.c-1)));
        reduction=add(reduction,mul(score,bin.pow2[n-k-1]));
    }
    M initial=mul(total_inv%prime,bin.pow2[n]);
    return sub(sub(initial,mul(total_inv%prime,bin.pow2[n-2])),reduction);
}

// 1<=i<=j<=N: gcd(i,j)>1 AND gcd(P_i,P_j)>1 (input labels are 0-based).
inline std::uint64_t count_index_value_non_coprime_pairs(const std::vector<int>& p,int limit=200000) {
    detail::permutation(p);int n=int(p.size());if(n>limit)throw std::length_error("two-dimensional divisor count limit");
    if(!n)return 0;
    std::vector<int> mu(n+1,1),prime(n+1,1);mu[0]=0;
    for(int i=2;i<=n;++i)if(prime[i]){
        for(int j=i;j<=n;j+=i){prime[j]=0;mu[j]=-mu[j];}
        if(std::int64_t(i)*i<=n)for(int j=i*i;j<=n;j+=i*i)mu[j]=0;
    }
    std::vector<std::vector<int>> divisors(n+1);
    for(int d=2;d<=n;++d)if(mu[d])for(int x=d;x<=n;x+=d)divisors[x].push_back(d);
    std::vector<int> cnt(n+1),touched;std::int64_t ans=0;
    for(int d=2;d<=n;++d)if(mu[d]){
        std::int64_t row=0;touched.clear();
        for(int i=d;i<=n;i+=d)for(int e:divisors[p[i-1]+1]){
            if(!cnt[e])touched.push_back(e);
            row+=std::int64_t(mu[e])*(++cnt[e]);
        }
        ans+=mu[d]*row;
        for(int e:touched)cnt[e]=0;
    }
    if(ans<0)throw std::logic_error("negative divisor count");
    return std::uint64_t(ans);
}

// Sum over all N! labeled orders of nonnegative decimal integer blocks.
// Modulus fixed to 998244353, O(N D) where D<=20 is number of digit lengths.
inline std::uint32_t sum_decimal_concatenations_over_all_orders(const std::vector<std::uint64_t>& a,int limit=1000000) {
    using namespace weighted_count_detail;int n=detail::size(a.size());
    if(n>limit||n>=int(prime))throw std::length_error("decimal concatenation length");
    if(!n)return 0;
    std::map<M,std::pair<int,M>> groups;
    for(U x:a){M w=10;for(U y=x;y>=10;y/=10)w=mul(w,10);
        auto& g=groups[w];++g.first;g.second=add(g.second,M(x%prime));}
    std::vector<M> D{1};
    for(auto [w,g]:groups){(void)g;D.push_back(0);for(int j=int(D.size())-1;j>0;--j)D[j]=add(D[j],mul(w,D[j-1]));}
    int d=int(groups.size());std::vector<M> H(d);
    for(auto [w,g]:groups){
        M q=1;for(int j=0;j<d;++j){if(j)q=sub(D[j],mul(w,q));H[j]=add(H[j],mul(mul(g.first,w),q));}
    }
    std::vector<M> inv(n+1,1),e(n+1),factorial(n+1,1);e[0]=1;
    for(int i=2;i<=n;++i)inv[i]=sub(0,mul(prime/i,inv[prime%i]));
    for(int i=1;i<=n;++i){
        factorial[i]=mul(factorial[i-1],i);
        M sum=0;int t=i-1;
        for(int j=0;j<d&&j<=t;++j)sum=add(sum,mul(H[j],e[t-j]));
        for(int j=1;j<=d&&j<=t;++j)sum=sub(sum,mul(D[j],mul(i-j,e[i-j])));
        e[i]=mul(sum,inv[i]);
    }
    M ans=0;
    for(auto [w,g]:groups){
        M q=1,coefficient=0;
        for(int k=0;k<n;++k){
            if(k)q=sub(e[k],mul(w,q));
            coefficient=add(coefficient,mul(q,mul(factorial[k],factorial[n-1-k])));
        }
        ans=add(ans,mul(g.second,coefficient));
    }
    return ans;
}

// Number of labeled rearrangements where both sides of EVERY nontrivial
// split have the same bitwise AND.
inline std::uint32_t count_balanced_and_split_reorders(const std::vector<std::uint64_t>& a,
        std::uint32_t mod=1000000007) {
    using namespace counting_detail;require_mod(mod);int n=detail::size(a.size());if(n<2)return 1%mod;
    U all=~U(0);for(U x:a)all&=x;U count=std::count(a.begin(),a.end(),all);
    if(count<2)return 0;
    M ans=mul(count,count-1,mod);for(int i=2;i<=n-2;++i)ans=mul(ans,i,mod);return ans;
}
} // namespace eez::daily::arrangement
