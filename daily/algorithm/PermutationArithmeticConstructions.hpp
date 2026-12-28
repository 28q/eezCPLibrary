// https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationArithmeticConstructions.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationArithmeticConstructions.hpp
#pragma once
#include "detail/PermutationInput.hpp"
#include <algorithm>
#include <bit>
#include <cstdint>
#include <numeric>
#include <optional>
namespace eez::daily::arrangement {
// These constructions with arithmetic predicates return labels 1..N unless noted.
inline std::vector<int> permutation_many_prime_prefix_averages(int n) {
    if(n<1||n>2000000)throw std::invalid_argument("N outside 1..2000000");
    if(n<=5){std::vector<int> p(n);std::iota(p.begin(),p.end(),1);return p;}
    std::vector<bool> prime(n+1,true);prime[0]=prime[1]=false;
    for(int x=2;x<=n/x;++x)if(prime[x])for(int y=x*x;y<=n;y+=x)prime[y]=false;
    int c=n/3+1;while(!prime[c])++c;
    std::vector<int> p{c};int k=std::min(c-1,n-c);
    for(int d=1;d<=k;++d){p.push_back(c-d);p.push_back(c+d);}
    for(int x=1;x<c-k;++x)p.push_back(x);
    for(int x=c+k+1;x<=n;++x)p.push_back(x);
    return p;
}
struct ArithmeticPermutationCost {std::uint64_t cost{};std::vector<int> permutation;};
inline ArithmeticPermutationCost minimum_fixed_window_minima_sum(int n,int k) {
    if(n<1||k<1||k>n||n>100000000)throw std::invalid_argument("invalid N,K");
    int w=n-k+1,q=(w+k-1)/k;ArithmeticPermutationCost r;
    r.permutation.resize(n);
    for(int i=1;i<=q;++i)r.permutation[i*k-1]=i;
    int next=q+1;for(int& x:r.permutation)if(!x)x=next++;
    r.cost=std::uint64_t(q)*(q-1)/2*k+std::uint64_t(q)*(w-(q-1)*k);
    return r;
}
inline std::optional<std::vector<int>> permutation_composite_neighbor_sums(int n) {
    if(n<1||n>100000000)throw std::invalid_argument("invalid N");
    if(n==1)return std::vector<int>{1};
    if(n<5)return std::nullopt;
    std::vector<int> p;for(int x=2;x<=n;x+=2)if(x!=4)p.push_back(x);p.push_back(4);p.push_back(5);
    for(int x=1;x<=n;x+=2)if(x!=5)p.push_back(x);
    return p;
}
inline std::optional<std::vector<int>> permutation_equal_directional_typewriter_resets(int n) {
    if(n<1||n>100000000)throw std::invalid_argument("invalid N");
    if(n%2==0)return std::nullopt;
    std::vector<int> p(n);p[0]=0;for(int i=1;i<n;i+=2){p[i+1]=i;p[i]=i+1;}return p; // 0-based
}
inline std::uint64_t divisor_swap_position_of_one(std::uint64_t n) {
    if(!n)throw std::invalid_argument("N must be positive");
    return std::bit_floor(n); // 1-based
}
inline std::vector<int> divisor_swap_shuffle(int n) {
    if(n<1||n>20000000)throw std::invalid_argument("N outside 1..20000000");
    std::vector<int> p(n),spf(n+1),primes;std::iota(p.begin(),p.end(),1);
    for(int i=2;i<=n;++i){if(!spf[i]){spf[i]=i;primes.push_back(i);}
        for(int x:primes){if(x>spf[i]||x>n/i)break;spf[i*x]=x;}
        std::swap(p[i-1],p[i/spf[i]-1]);
    }return p;
}
inline std::vector<int> divisibility_antichain_neighbor_permutation(int n) {
    if(n<1||n>100000000)throw std::invalid_argument("invalid N");
    std::vector<int> p;for(int l=1,r=n;l<=r;++l,--r){p.push_back(l);if(l!=r)p.push_back(r);}return p;
}
inline Swap minimum_standard_permutation_subarrays_one_swap(const std::vector<int>& p) {
    detail::permutation(p);int n=detail::size(p.size());if(n<3)return {0,0};
    int a=-1,b=-1,z=-1;for(int i=0;i<n;++i){if(p[i]==0)a=i;if(p[i]==1)b=i;if(p[i]==n-1)z=i;}
    if(a>b)std::swap(a,b);
    if(z<a)return {z,a};
    if(z>b)return {z,b};
    return {z,z};
}
inline ArithmeticPermutationCost minimize_maximum_fixed_window_extrema_sum(int n,int k) {
    if(n<1||k<1||k>n||n>100000000)throw std::invalid_argument("invalid N,K");
    ArithmeticPermutationCost r;r.cost=k==1?2ULL*n:std::uint64_t(n)+1;
    for(int l=1,h=n;l<=h;++l,--h){r.permutation.push_back(h);if(l!=h)r.permutation.push_back(l);}return r;
}
inline ArithmeticPermutationCost maximize_index_value_lcm_sum(int n) {
    if(n<1||n>1000000)throw std::invalid_argument("N outside 1..1000000");
    ArithmeticPermutationCost r;r.permutation.resize(n);if(n%2)r.permutation[0]=1;
    for(int i=n%2;i<n;i+=2){r.permutation[i]=i+2;r.permutation[i+1]=i+1;}
    for(int i=0;i<n;++i)r.cost+=std::uint64_t(i+1)/std::gcd(i+1,r.permutation[i])*r.permutation[i];
    return r;
}
inline std::optional<std::vector<int>> circular_leader_walk_step_permutation(int n,const std::vector<int>& leaders) {
    if(n<1||n>100000000)throw std::invalid_argument("invalid N");
    std::vector<int> p(n),owner(n+1,-1);
    for(int x:leaders)if(x<0||x>=n)throw std::invalid_argument("invalid leader");
    for(int i=1;i<int(leaders.size());++i){int u=leaders[i-1],v=leaders[i],d=v-u;if(d<=0)d+=n;
        if((p[u]&&p[u]!=d)||(owner[d]>=0&&owner[d]!=u))return std::nullopt;
        p[u]=d;owner[d]=u;
    }int d=1;for(int& x:p)if(!x){while(owner[d]>=0)++d;x=d++;}return p;
}
inline std::vector<int> assign_permutation_for_distinct_differences(const std::vector<int>& a) {
    int n=detail::size(a.size());std::vector<int> order(n),p(n);std::iota(order.begin(),order.end(),0);
    std::sort(order.begin(),order.end(),[&](int i,int j){return a[i]<a[j];});
    for(int i=0;i<n;++i)p[order[i]]=n-i;
    return p;
}
// Maximize the smallest absolute difference between neighboring labels.
inline ArithmeticPermutationCost maximize_minimum_neighbor_gap(int n) {
    if(n<1||n>100000000)throw std::invalid_argument("invalid N");
    ArithmeticPermutationCost r;r.cost=std::uint64_t(n/2);
    int l=(n+1)/2,h=n;
    while(l>=1){r.permutation.push_back(l--);if(h>(n+1)/2)r.permutation.push_back(h--);}
    return r;
}
} // namespace eez::daily::arrangement
