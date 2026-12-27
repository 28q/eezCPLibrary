// https://28q.github.io/eezCPLibrary/daily/algorithm/PermutationValueSortingObjectives.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PermutationValueSortingObjectives.hpp
#pragma once
#include "detail/PermutationInput.hpp"
#include <algorithm>
#include <array>
#include <cstdint>
#include <limits>
#include <numeric>
#include <optional>
namespace eez::daily::arrangement {
inline std::uint64_t sum_all_subarray_span_sort_costs(const std::vector<int>& a){
    int n=detail::size(a.size());
    if(n>12000)throw std::length_error("quadratic span-sort cost limit");
    std::vector<int> mn(n);std::uint64_t ans=0;
    for(int i=0;i+1<n;++i){
        mn[i+1]=a[i+1];for(int j=i+2;j<n;++j)mn[j]=std::min(mn[j-1],a[j]);
        int mx=a[i],r=n;
        for(int l=i;l>=0;--l){mx=std::max(mx,a[l]);while(r-1>=i+1&&mn[r-1]<mx)--r;ans+=n-r;}
    }
    return ans;
}
// Positive original values; reflect either side of one pivot about its value.
inline std::int64_t minimum_positive_reflection_sort_tail(const std::vector<int>& a) {
    if(a.empty()||*std::min_element(a.begin(),a.end())<=0)throw std::invalid_argument("positive reflection input");
    detail::size(a.size());std::int64_t g=0,sum=0;
    for(std::size_t i=1;i<a.size();++i){auto d=std::int64_t(a[i])-a[i-1];if(d<0)d=-d;sum+=d;g=std::gcd(g,d);}
    return sum+(g?(a[0]-1)%(2*g)+1:a[0]);
}
struct DotProductMinusMaximumPlan {std::int64_t score{};std::vector<int> permutation;};
inline DotProductMinusMaximumPlan maximize_dot_product_minus_maximum_term(int n) {
    if(n<1||n>500)throw std::invalid_argument("cap-enumeration permutation size");
    DotProductMinusMaximumPlan best{-1,{}};std::vector<int> parent(n+1),p(n);
    auto find=[&](int x){while(parent[x]!=x){parent[x]=parent[parent[x]];x=parent[x];}return x;};
    for(int cap=1;cap<=n*n;++cap){
        std::iota(parent.begin(),parent.end(),0);std::int64_t sum=0;int maximum=0;bool ok=true;
        for(int i=n;i>=1;--i){int x=find(std::min(n,cap/i));if(!x){ok=false;break;}parent[x]=find(x-1);
            sum+=i*x;maximum=std::max(maximum,i*x);p[i-1]=x-1;
        }
        if(ok&&sum-maximum>best.score)best={sum-maximum,p};
    }
    return best;
}
inline std::optional<std::vector<std::array<int,3>>> rightward_difference_sort_plan(const std::vector<int>& a){
    int n=detail::size(a.size());std::vector<std::array<int,3>> out;
    if(std::is_sorted(a.begin(),a.end()))return out;
    if(n<3||a[n-2]>a[n-1]||a[n-1]<0)return std::nullopt;
    for(int i=0;i+2<n;++i)out.push_back({i,n-2,n-1});
    return out;
}
inline int min_segment_integer_multiplications_to_strict_order(const std::vector<int>& a){
    int n=detail::size(a.size());if(!n)return 0;
    if(*std::min_element(a.begin(),a.end())<=0)throw std::invalid_argument("positive multiplicative sorting input");
    int suffix=0;for(int i=1;i<n;++i)suffix+=a[i-1]>=a[i];
    int best=suffix,prefix=0;
    for(int split=1;split<=n;++split){
        if(split<n)suffix-=a[split-1]>=a[split];
        if(split>=2)prefix+=a[split-2]<=a[split-1];
        best=std::min(best,1+prefix+suffix);
    }
    return best;
}
// adjacent swap C, deletion C+1; C>1. Returns a monetary cost.
inline std::uint64_t minimum_binary_sort_swap_or_delete_cost(const std::vector<int>& a,
        std::uint64_t swap_cost=1000000000000ULL){
    int n=detail::size(a.size());if(swap_cost<=1||swap_cost>=std::numeric_limits<std::uint64_t>::max()/std::uint64_t(n+1))throw std::invalid_argument("binary sort costs");
    for(int x:a)if(x<0||x>1)throw std::invalid_argument("binary values");
    std::uint64_t c=swap_cost+1,best=std::uint64_t(n)*c;int zeros=int(std::count(a.begin(),a.end(),0)),ones=0;
    for(int i=0;i<=n;++i){
        best=std::min(best,std::uint64_t(ones+zeros)*c);
        if(i>0&&i<n&&a[i-1]==1&&a[i]==0)best=std::min(best,std::uint64_t(ones+zeros-2)*c+swap_cost);
        if(i<n){ones+=a[i];zeros-=!a[i];}
    }
    return best;
}
}
