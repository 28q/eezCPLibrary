// https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationClassicConstructs.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationClassicConstructs.hpp
#pragma once
#include "PermutationSearchAndRankCounts.hpp"
#include <set>
#include <optional>
#include <array>
#include <limits>
namespace eez::daily::arrangement {
inline std::vector<int> array_after_forward_bubble_rounds(const std::vector<int>& a,std::uint64_t rounds){
    int n=detail::size(a.size());std::vector<int> id(n),rank(n),code(n),out(n);
    std::iota(id.begin(),id.end(),0);std::stable_sort(id.begin(),id.end(),[&](int i,int j){return a[i]<a[j];});
    for(int i=0;i<n;++i)rank[id[i]]=i;
    auto v=eez::daily::inversion_profile(rank).greater_before;
    int k=int(std::min(rounds,std::uint64_t(n)));
    for(int i=0;i+k<n;++i)if(v[i+k]>std::size_t(k))code[i]=int(v[i+k])-k;
    eez::daily::FenwickTree<int> bit(std::vector<int>(n,1));
    for(int i=n-1;i>=0;--i){int x=int(bit.lower_bound(i+1-code[i]));out[i]=a[id[x]];bit.add(x,-1);}
    return out;
}
inline std::optional<std::vector<int>> third_permutation_avoiding_two_labels(const std::vector<int>& a,const std::vector<int>& b){
    detail::permutation(a);detail::permutation(b);int n=int(a.size());if(b.size()!=a.size())throw std::invalid_argument("third permutation sizes");
    auto good=[&](int i,int x){return x!=a[i]&&x!=b[i];};
    std::vector<int> c(n),free(n);std::iota(c.begin(),c.end(),0);free=c;
    if(n<=6){do{bool ok=true;for(int i=0;i<n;++i)ok&=good(i,c[i]);if(ok)return c;}while(std::next_permutation(c.begin(),c.end()));return std::nullopt;}
    for(int i=0;i<n;++i){int j=0;while(j<int(free.size())&&!good(i,free[j]))++j;
        if(j<int(free.size())){c[i]=free[j];free[j]=free.back();free.pop_back();}
        else{
            int x=free.back();free.pop_back();int t=0;while(t<i&&(!good(i,c[t])||!good(t,x)))++t;
            if(t==i)throw std::logic_error("third permutation matching invariant");
            c[i]=c[t];c[t]=x;
        }
    }
    return c;
}
// 1..N permutation p with i+p[i] prime; returned values are 1-based.
inline std::vector<int> permutation_prime_position_sums(int n){
    if(n<1||n>3000000)throw std::invalid_argument("prime sum permutation size");
    std::vector<char> prime(2*n+2,1);prime[0]=prime[1]=0;
    for(int i=2;i<=2*n/i;++i)if(prime[i])for(int j=i*i;j<=2*n;j+=i)prime[j]=0;
    std::vector<int> p(n);for(int r=n;r>0;){int s=r+1;while(!prime[s])++s;int l=s-r;for(int i=l;i<=r;++i)p[i-1]=s-i;r=l-1;}
    return p;
}
inline std::optional<std::vector<int>> lex_min_permutation_without_unit_gaps(int n){
    if(n<0||n>3000000)throw std::invalid_argument("beautiful permutation size");
    std::set<int> free;for(int i=0;i<n;++i)free.insert(free.end(),i);std::vector<int> p;
    while(free.size()>5){auto it=free.begin();while(!p.empty()&&std::abs(*it-p.back())==1)++it;p.push_back(*it);free.erase(it);}
    std::vector<int> tail(free.begin(),free.end());
    do{bool ok=p.empty()||tail.empty()||std::abs(p.back()-tail.front())!=1;for(std::size_t i=1;i<tail.size();++i)ok&=std::abs(tail[i]-tail[i-1])!=1;
        if(ok){p.insert(p.end(),tail.begin(),tail.end());return p;}}while(std::next_permutation(tail.begin(),tail.end()));
    return std::nullopt;
}
inline std::uint32_t count_permutations_without_unit_neighbor_gaps(int n){
    using namespace counting_detail;constexpr M p=1000000007;
    if(n<0||n>4000)throw std::invalid_argument("beautiful count size");
    expectation_detail::PrimeBinomial c(n,p);M ans=c.fac[n];std::vector<M> powers(n+1,1);for(int i=1;i<=n;++i)powers[i]=mul(powers[i-1],2,p);
    for(int k=1;k<n;++k){M x=0;for(int r=1;r<=std::min(k,n-k);++r)x=add(x,mul(powers[r],mul(c.choose(k-1,r-1),c.choose(n-k,r),p),p),p);
        x=mul(x,c.fac[n-k],p);ans=k%2?sub(ans,x,p):add(ans,x,p);}
    return ans;
}
inline std::uint32_t permutation_positive_return_rounds_mod(const std::vector<int>& a,std::uint32_t mod=1000000007){
    using namespace counting_detail;require_mod(mod);detail::permutation(a);int n=int(a.size());std::vector<int> spf(n+1),exp(n+1);std::vector<char>seen(n);
    for(int i=2;i<=n;++i)if(!spf[i])for(int j=i;j<=n;j+=i)if(!spf[j])spf[j]=i;
    for(int i=0;i<n;++i)if(!seen[i]){int len=0;for(int j=i;!seen[j];j=a[j]){seen[j]=1;++len;}while(len>1){int p=spf[len],c=0;do{len/=p;++c;}while(len%p==0);exp[p]=std::max(exp[p],c);}}
    M ans=1%mod;for(int i=2;i<=n;++i)if(exp[i])ans=mul(ans,wide_pow(i,unsigned(exp[i]),mod),mod);
    return ans;
}
inline std::optional<std::uint64_t> permutation_lex_rank_uint64(const std::vector<int>& p){
    using U=std::uint64_t;auto d=permutation_rank_detail::digits(p);int n=int(d.size());U rank=0;
    for(int i=0;i<n;++i){int radix=n-i;if(rank>(std::numeric_limits<U>::max()-d[i])/radix)return std::nullopt;rank=rank*radix+d[i];}
    return rank;
}
inline std::optional<std::vector<int>> permutation_from_lex_rank_uint64(int n,std::uint64_t rank){
    if(n<0||n>100000000)throw std::invalid_argument("lex unrank size");
    std::vector<int> d(n);
    for(int i=n-1;i>=0;--i){d[i]=int(rank%std::uint64_t(n-i));rank/=n-i;}
    if(rank)return std::nullopt;
    return permutation_rank_detail::from_digits(d);
}
inline std::optional<std::vector<int>> permutation_with_lis_lds_lengths(int n,int l,int d){
    if(n<1||n>100000000||l<1||d<1||l>n||d>n||l+d-1>n||std::int64_t(l)*d<n)return std::nullopt;
    std::vector<int> p;int left=n-d-(l-1),start=0;
    for(int i=0;i<l;++i){int size=d;if(i){int more=std::min(left,d-1);size=more+1;left-=more;}
        for(int j=size-1;j>=0;--j)p.push_back(start+j);
        start+=size;
    }
    return p;
}
inline std::optional<std::vector<int>> permutation_with_longest_monotone_length(int n,int k){
    if(n<1||k<1||k>n||std::int64_t(k)*k<n)return std::nullopt;
    return permutation_with_lis_lds_lengths(n,(n-1)/k+1,k);
}
inline std::optional<std::vector<int>> permutation_with_exact_manhattan_displacement(int n,std::uint64_t k){
    if(n<1||n>100000000||(k&1)||k>std::uint64_t(n/2)*std::uint64_t(n-n/2)*2)return std::nullopt;
    std::vector<int> p(n);std::iota(p.begin(),p.end(),0);k/=2;
    for(int i=0,j=n-1;i<j&&k;++i,--j){int d=int(std::min(k,std::uint64_t(j-i)));std::swap(p[i],p[i+d]);k-=d;}
    return p;
}
inline std::int64_t maximum_divisibility_signed_permutation_weight(std::uint64_t n,std::uint64_t x,std::uint64_t y){
    if(!x||!y||n>1000000000)throw std::invalid_argument("divisibility weight input");
    auto a=x/std::gcd(x,y);auto both=a>n/y?0:n/(a*y),pos=n/x-both,neg=n/y-both;
    return std::int64_t(pos*(2*n-pos+1)/2)-std::int64_t(neg*(neg+1)/2);
}
inline std::optional<std::vector<std::array<int,3>>> construct_modular_sum_permutation_triple(int n){
    if(n<1||n>100000000||n%2==0)return std::nullopt;
    std::vector<std::array<int,3>> a(n);for(int i=0;i<n;++i)a[i]={i,i,2*i%n};return a;
}
inline std::optional<std::vector<int>> nonzero_neighbor_sum_permutation_array(int n){
    if(n<1||n>100000000||n==1||n==3||n==5)return std::nullopt;
    if(n==2)return std::vector<int>{1,1};
    std::vector<int> p=n%2?std::vector<int>{-5,8,1,-3,-4,-2,5}:std::vector<int>{1,2,-2,-1};
    while(int(p.size())<n){int a=p[p.size()-2],b=p.back();p.push_back(-b);p.push_back(a-b);}
    return p;
}
struct ModuloPermutationReplacementPlan {std::vector<int> permutation;std::vector<std::pair<int,int>> operations;}; // values 1..N, position and modulus
inline std::optional<ModuloPermutationReplacementPlan> minimum_modulo_permutation_replacements(std::vector<int> a){
    int n=detail::size(a.size());std::vector<char>seen(n+1);std::vector<int> missing,extra;
    for(int i=0;i<n;++i){int x=a[i];if(x<=0)throw std::invalid_argument("positive modulo replacement values");if(x<=n&&!seen[x])seen[x]=1;else extra.push_back(i);}
    for(int i=1;i<=n;++i)if(!seen[i])missing.push_back(i);
    std::sort(extra.begin(),extra.end(),[&](int i,int j){return a[i]<a[j];});ModuloPermutationReplacementPlan r;
    for(int i=0;i<int(extra.size());++i){int j=extra[i],x=missing[i];if(std::int64_t(a[j])<=2LL*x)return std::nullopt;r.operations.emplace_back(j,a[j]-x);a[j]=x;}
    r.permutation=std::move(a);return r;
}
}
