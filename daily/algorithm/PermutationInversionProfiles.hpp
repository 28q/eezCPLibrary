// https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationInversionProfiles.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationInversionProfiles.hpp
#pragma once
#include "PermutationAdvancedProcessQueries.hpp"
#include <deque>
#include <queue>

namespace eez::daily::arrangement {
// For every k=0..modulus-1, inversions after A[i]=(A[i]+k)%modulus.
inline std::vector<std::uint64_t> inversion_profile_by_value_shifts(const std::vector<int>& a,int modulus){
    using I=std::int64_t;using U=std::uint64_t;
    int n=detail::size(a.size());if(modulus<=0||modulus>100000000)throw std::invalid_argument("value shift modulus");
    std::vector<I> count(modulus),positions(modulus);
    FenwickTree<int> bit(modulus);I current=0;
    for(int i=0;i<n;++i){int x=a[i];if(x<0||x>=modulus)throw std::invalid_argument("value shift residue");current+=i-bit.prefix_sum(x+1);bit.add(x,1);++count[x];positions[x]+=i;}
    std::vector<U> out(modulus);for(int k=0;k<modulus;++k){out[k]=U(current);int v=modulus-1-k;current+=2*positions[v]-count[v]*(n-1);}
    return out;
}

// Sort exactly one window of prescribed length, count distinct resulting permutations.
inline int count_distinct_fixed_window_sorts(const std::vector<int>& p,int k){
    detail::permutation(p);int n=int(p.size());if(k<=0||k>n)throw std::invalid_argument("sort window width");
    std::deque<int> low,high;int answer=0;bool seen_sorted=false;int desc=0;
    for(int r=0;r<n;++r){
        int l=r-k+1;
        while(!low.empty()&&p[low.back()]>p[r])low.pop_back();
        while(!high.empty()&&p[high.back()]<p[r])high.pop_back();
        low.push_back(r);high.push_back(r);
        if(r&&p[r-1]>p[r])++desc;
        if(l>0&&p[l-1]>p[l])--desc;
        while(!low.empty()&&low.front()<l-1)low.pop_front();
        while(!high.empty()&&high.front()<l)high.pop_front();
        if(l<0)continue;
        if(!desc){if(!seen_sorted){seen_sorted=true;++answer;}}
        else if(l==0||low.front()!=l-1||high.front()!=r)++answer;
    }
    return answer;
}

// Independently choose to use or skip each prescribed exchange. Sum inversions
// over all 2^Q operation schedules. Mod 1e9+7; works with duplicate values.
inline std::uint32_t summed_inversions_after_optional_swaps(const std::vector<int>& a,
        const std::vector<Swap>& swaps,int limit=3000){
    using namespace counting_detail;
    constexpr M mod=1000000007,half=(mod+1)/2;
    int n=detail::size(a.size());if(n>limit||n>10000)throw std::length_error("optional swap probability matrix limit");
    std::vector<M> f(std::size_t(n)*n);
    auto at=[&](int i,int j)->M&{return f[std::size_t(i)*n+j];};
    for(int i=0;i<n;++i)for(int j=0;j<n;++j)at(i,j)=a[i]>a[j];
    for(auto [x,y]:swaps){
        if(x<0||x>=n||y<0||y>=n)throw std::out_of_range("optional swap endpoints");
        if(x==y)continue;
        for(int i=0;i<n;++i)if(i!=x&&i!=y){
            M z=mul(add(at(x,i),at(y,i),mod),half,mod);at(x,i)=at(y,i)=z;
            z=mul(add(at(i,x),at(i,y),mod),half,mod);at(i,x)=at(i,y)=z;
        }
        at(x,y)=at(y,x)=mul(add(at(x,y),at(y,x),mod),half,mod);
    }
    M sum=0;for(int i=0;i<n;++i)for(int j=i+1;j<n;++j)sum=add(sum,at(i,j),mod);
    return mul(sum,wide_pow(2,static_cast<unsigned>(detail::size(swaps.size())),mod),mod);
}

// Sum inversions over permutations of 1..N satisfying P[i]<=upper[i].
inline std::uint32_t summed_inversions_under_upper_bounds(const std::vector<int>& upper){
    using namespace counting_detail;
    constexpr M mod=1000000007,half=(mod+1)/2;
    int n=detail::size(upper.size());if(n>=int(mod))throw std::length_error("upper bound inversion modulus");
    std::vector<int> counts(n+2);
    for(int x:upper){if(x<0||x>n)throw std::invalid_argument("permutation upper bound");++counts[x];}
    if(counts[0])return 0;
    M ways=1;std::vector<int> available(n+1);
    for(int i=n;i>=1;--i){counts[i]+=counts[i+1];int c=counts[i]-(n-i);if(c<=0)return 0;available[i]=c;ways=mul(ways,c,mod);}
    std::vector<M> inverse(n+1,1),p(n+1,1),ip(n+1,1);
    for(int i=2;i<=n;++i)inverse[i]=sub(0,mul(mod/i,inverse[mod%i],mod),mod);
    std::vector<int> start(n+1),end(n+1);int s=1;
    for(int x=1;x<=n;++x){
        int c=available[x];if(c==1){for(int j=s;j<x;++j)end[j]=x;s=x;}
        else {p[x]=mul(p[x-1],mul(c-1,inverse[c],mod),mod);ip[x]=mul(ip[x-1],mul(c,inverse[c-1],mod),mod);}
        start[x]=s;
    }
    for(int j=s;j<=n;++j)end[j]=n+1;
    FenwickTree<U> count(n+1),prod(n+1),inverse_prod(n+1);M twice=0;
    for(int b:upper){
        // For prior bound a>b: probability 1-survival/2. For a<=b:
        // probability survival/2 (equal bounds imply probability 1/2).
        U higher=count.prefix_sum(n+1)-count.prefix_sum(b+1);
        M subtract_part=mul(ip[b],prod.prefix_sum(end[b])-prod.prefix_sum(b+1),mod);
        M add_part=mul(p[b],inverse_prod.prefix_sum(b+1)-inverse_prod.prefix_sum(start[b]),mod);
        twice=add(twice,sub(add(mul(2,higher,mod),add_part,mod),subtract_part,mod),mod);
        count.add(b,1);prod.add(b,p[b]);inverse_prod.add(b,ip[b]);
    }
    return mul(ways,mul(twice,half,mod),mod);
}

// Maximize the number of distinct eligible index pairs used for inversion-only swaps.
inline std::vector<Swap> maximum_single_use_distant_inversion_swaps(const std::vector<int>& p,int gap,int limit=5000){
    detail::permutation(p);int n=int(p.size());if(gap<=0)throw std::invalid_argument("positive distant gap");
    if(n>limit)throw std::length_error("single-use swap quadratic limit");
    auto q=move_detail::inverse(p);std::vector<Swap> out;std::vector<int> chosen;
    for(int x=0;x<n;++x){
        chosen.clear();for(int i=0;i<x;++i)if(q[i]-q[x]>=gap)chosen.push_back(i);
        int j=x;for(auto it=chosen.rbegin();it!=chosen.rend();++it){int i=*it;out.emplace_back(q[j],q[i]);std::swap(q[i],q[j]);j=i;}
    }
    return out;
}

// Count first exchanges that can belong to a minimum arbitrary-swap sort plan.
inline std::uint64_t count_optimal_first_arbitrary_swaps(const std::vector<int>& p){
    detail::permutation(p);int n=int(p.size());std::vector<unsigned char> seen(n);std::uint64_t count=0;
    for(int i=0;i<n;++i)if(!seen[i]){std::uint64_t len=0;for(int j=i;!seen[j];j=p[j]){seen[j]=1;++len;}count+=len*(len-1)/2;}
    return count;
}

// For nondecreasing positive bounds, count arrays with odd inversion count.
inline std::uint32_t count_odd_inversion_arrays(std::vector<int> upper){
    using namespace weighted_count_detail;
    if(!std::is_sorted(upper.begin(),upper.end())||(!upper.empty()&&upper.front()<=0))
        throw std::invalid_argument("nondecreasing positive bounds");
    if(upper.empty())return 0;
    M old=1,last=M(std::uint64_t(upper[0])%prime),total=last;
    for(int i=1;i<int(upper.size());++i){
        M x=add(mul(upper[i]-upper[i-1],last),mul(upper[i-1],old));
        old=last;last=x;total=mul(total,upper[i]);
    }
    return mul(sub(total,last),(prime+1)/2);
}
} // namespace eez::daily::arrangement
