#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PrefixMinSuffixMaxCollapse.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/PrefixMinSuffixMaxCollapse.hpp.html
#include <algorithm>
#include <cstddef>
#include <optional>
#include <span>
#include <vector>

namespace eez::daily {
struct EndExtremeCollapse{bool prefix;std::size_t length;};
// Contract a prefix to its minimum OR a suffix to its maximum, reducing length.
inline std::optional<std::vector<EndExtremeCollapse>> prefix_min_suffix_max_collapse(
        std::span<const int> p,int target){
    const auto n=p.size();if(!n)return std::nullopt;
    std::vector<EndExtremeCollapse> a;
    if(n==1)return p[0]==target?std::optional{a}:std::nullopt;
    const auto [mi,ma]=std::minmax_element(p.begin(),p.end());
    if(*mi==target){a.push_back({true,n});return a;}if(*ma==target){a.push_back({false,n});return a;}
    int low=p[0];
    for(std::size_t i=0;i<n;++i){
        low=std::min(low,p[i]);if(p[i]!=target || low!=target)continue;
        if(*std::max_element(p.begin()+i+1,p.end())>=target){
            a.push_back({false,n-i-1});a.push_back({true,i+2});
        }else{a.push_back({true,i+1});a.push_back({false,n-i});}
        return a;
    }
    int high=p[n-1];
    for(std::size_t i=n;i--;){
        high=std::max(high,p[i]);if(p[i]!=target || high!=target)continue;
        if(*std::min_element(p.begin(),p.begin()+i)<=target){
            a.push_back({true,i});a.push_back({false,n-i+1});
        }else{a.push_back({false,n-i});a.push_back({true,i+1});}
        return a;
    }
    return std::nullopt;
}
}  // namespace eez::daily
