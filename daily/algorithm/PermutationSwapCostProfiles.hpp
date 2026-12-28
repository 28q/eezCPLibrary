// https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationSwapCostProfiles.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationSwapCostProfiles.hpp
#pragma once
#include "detail/PermutationInput.hpp"
#include "InversionCount.hpp"
#include "../data-structure/FenwickTree.hpp"
#include <algorithm>
#include <cstdint>
#include <limits>
#include <map>
#include <numeric>
namespace eez::daily::arrangement {
// Nonnegative, nondecreasing price per physical adjacent edge.
inline std::uint64_t minimum_increasing_edge_price_adjacent_sort(
        const std::vector<int>& a,const std::vector<std::uint32_t>& prices){
    int n=detail::size(a.size());if(prices.size()!=std::size_t(std::max(0,n-1))||!std::is_sorted(prices.begin(),prices.end()))throw std::invalid_argument("edge prices");
    auto profile=eez::daily::inversion_profile(a);std::vector<std::uint64_t> s(n+1);for(int i=0;i+1<n;++i)s[i+1]=s[i]+prices[i];
    std::uint64_t total=0;for(int i=0;i<n;++i){auto cost=s[i]-s[i-profile.greater_before[i]];
        if(cost>std::numeric_limits<std::uint64_t>::max()-total)throw std::overflow_error("adjacent sorting price");
        total+=cost;}
    return total;
}
inline std::uint64_t infinite_identity_swap_inversions(const std::vector<std::pair<std::uint64_t,std::uint64_t>>& swaps){
    using U=std::uint64_t;std::vector<U> v;for(auto[a,b]:swaps){if(!a||!b)throw std::invalid_argument("infinite indices 1-based");v.push_back(a);v.push_back(b);}
    std::sort(v.begin(),v.end());v.erase(std::unique(v.begin(),v.end()),v.end());int n=detail::size(v.size());std::vector<int> p(n);std::iota(p.begin(),p.end(),0);
    for(auto[a,b]:swaps){int i=int(std::lower_bound(v.begin(),v.end(),a)-v.begin()),j=int(std::lower_bound(v.begin(),v.end(),b)-v.begin());std::swap(p[i],p[j]);}
    U ans=eez::daily::inversion_count(p);for(int i=0;i<n;++i){int l=std::min(i,p[i]),r=std::max(i,p[i]);U add=v[r]-v[l]-U(r-l);
        if(add>std::numeric_limits<U>::max()-ans)throw std::overflow_error("infinite inversion count overflow");
        ans+=add;}
    return ans;
}
inline std::int64_t maximum_subarray_sum_after_bounded_arbitrary_swaps(const std::vector<int>& a,int k){
    int n=detail::size(a.size());if(!n||n>600||k<0)throw std::invalid_argument("swap max-subarray input");
    std::vector<int> pos(n);std::iota(pos.begin(),pos.end(),0);std::sort(pos.begin(),pos.end(),[&](int i,int j){return a[i]<a[j];});
    std::int64_t best=std::numeric_limits<std::int64_t>::min();
    for(int l=0;l<n;++l){std::int64_t sum=0;for(int r=l+1;r<=n;++r){sum+=a[r-1];auto s=sum;int x=0,y=n-1;
        for(int z=0;z<std::min({k,r-l,n-r+l});++z){while(x<n&&(pos[x]<l||pos[x]>=r))++x;while(y>=0&&pos[y]>=l&&pos[y]<r)--y;
            if(x==n||y<0||a[pos[y]]<=a[pos[x]])break;
            s+=std::int64_t(a[pos[y--]])-a[pos[x++]];}
        best=std::max(best,s);
    }}
    return best;
}
struct SignedInversionPlan {std::uint64_t inversions{};std::vector<std::int64_t> signed_values;};
inline SignedInversionPlan minimum_signed_inversions_with_equal_magnitudes(const std::vector<int>& a){
    int n=detail::size(a.size());if(n>5000)throw std::invalid_argument("signed inversion quadratic limit");
    std::vector<std::int64_t> mag(n);std::vector<int> before(n),after(n);std::map<std::int64_t,std::vector<int>> groups;
    for(int i=0;i<n;++i){mag[i]=a[i];if(mag[i]<0)mag[i]=-mag[i];groups[mag[i]].push_back(i);}
    for(int i=0;i<n;++i)for(int j=i+1;j<n;++j){if(mag[i]>mag[j])++after[i];if(mag[i]<mag[j])++before[j];}
    SignedInversionPlan out;out.signed_values=mag;
    for(auto&[v,g]:groups){
        if(!v)continue;
        int m=int(g.size());constexpr int inf=1000000000;std::vector<int> dp(m+1,inf),next(m+1,inf);dp[0]=0;std::vector<std::vector<char>> take(m+1,std::vector<char>(m+1));
        for(int i=0;i<m;++i){std::fill(next.begin(),next.end(),inf);for(int pos=0;pos<=i;++pos){
            int neg=dp[pos]+before[g[i]]+pos;if(neg<next[pos]){next[pos]=neg;take[i+1][pos]=0;}
            int plus=dp[pos]+after[g[i]];if(plus<next[pos+1]){next[pos+1]=plus;take[i+1][pos+1]=1;}
        }dp.swap(next);}
        int pos=int(std::min_element(dp.begin(),dp.end())-dp.begin());out.inversions+=dp[pos];
        for(int i=m;i>0;--i){if(take[i][pos])--pos;else out.signed_values[g[i-1]]=-v;}
    }
    return out;
}
// Retain nonempty prefix [0,l+1) and suffix [r,N), l<r; count pairs whose
// resulting list has <=budget inversions. r=l+1 (empty excision) is allowed.
inline std::uint64_t count_middle_excisions_under_inversion_budget(const std::vector<int>& a,std::uint64_t budget){
    using U=std::uint64_t;int n=detail::size(a.size());if(n<2)return 0;
    std::vector<int> v=a;std::sort(v.begin(),v.end());v.erase(std::unique(v.begin(),v.end()),v.end());std::vector<int> p(n);for(int i=0;i<n;++i)p[i]=int(std::lower_bound(v.begin(),v.end(),a[i])-v.begin());
    eez::daily::FenwickTree<int> pre(v.size()),suf(v.size());for(int x:p)suf.add(x,1);
    U inv=eez::daily::inversion_count(p),ans=0;int r=0;
    auto remove_suffix=[&](int l){int x=p[r++];U delta=U(l-pre.prefix_sum(x+1))+U(suf.prefix_sum(x));inv-=delta;suf.add(x,-1);};
    for(int l=0;l+1<n;++l){
        if(r==l){remove_suffix(l);}
        int x=p[l];inv+=U(l-pre.prefix_sum(x+1))+U(suf.prefix_sum(x));pre.add(x,1);
        while(r<n&&inv>budget)remove_suffix(l+1);
        if(r==n)break;
        ans+=n-r;
    }
    return ans;
}
}
