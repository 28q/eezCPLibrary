#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RepeatedMinimumMultipliers.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/RepeatedMinimumMultipliers.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <queue>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
inline std::vector<std::uint32_t> repeated_minimum_multipliers(std::span<const std::uint32_t>a,std::uint64_t k,std::uint32_t m){
    using U=std::uint64_t;using P=std::pair<U,std::size_t>;constexpr U p=1000000007;if(a.empty()){if(k)throw std::invalid_argument("nonempty sequence");return {};}
    std::vector<std::uint32_t> out(a.begin(),a.end());for(auto&x:out)x%=p;auto it=std::min_element(a.begin(),a.end());
    if(!k||m==1||!*it)return out;
    if(!m){out[std::size_t(it-a.begin())]=0;return out;}
    auto top=*std::max_element(a.begin(),a.end());std::priority_queue<P,std::vector<P>,std::greater<P>> h;for(std::size_t i=0;i<a.size();++i)h.emplace(a[i],i);
    while(k&&h.top().first*m<=top){auto [v,i]=h.top();h.pop();h.emplace(v*m,i);--k;}
    U scale=1;for(U exp=k/a.size(),b=m%p;exp;exp>>=1,b=b*b%p)if(exp&1)scale=scale*b%p;
    auto extra=k%a.size();while(!h.empty()){auto [v,i]=h.top();h.pop();auto s=scale;if(extra){s=s*(m%p)%p;--extra;}out[i]=std::uint32_t((v%p)*s%p);}return out;
}
} // namespace eez::daily
