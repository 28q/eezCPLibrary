#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ExposedCylinderSyrup.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ExposedCylinderSyrup.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <numeric>
#include <optional>
#include <queue>
#include <span>
#include <stdexcept>
#include <tuple>
#include <utility>
#include <vector>

namespace eez::daily {
struct SyrupStackSelection{std::uint64_t area_over_pi=0;std::vector<std::size_t> items;};
inline std::optional<SyrupStackSelection> exposed_cylinder_syrup(std::span<const std::pair<std::uint32_t,std::uint32_t>> a,std::size_t k){
    if(a.size()>1000000)throw std::length_error("too many cylinders");
    for(auto [r,h]:a)if(r>1000000||h>1000000)throw std::out_of_range("dimensions <=1000000");
    if(k>a.size())return std::nullopt;
    if(!k)return SyrupStackSelection{};
    using U=std::uint64_t;std::vector<std::size_t> ix(a.size());std::iota(ix.begin(),ix.end(),std::size_t(0));std::sort(ix.begin(),ix.end(),[&](auto i,auto j){return std::tie(a[i].first,i)<std::tie(a[j].first,j);});
    auto side=[&](auto j){return U(2)*a[j].first*a[j].second;};std::priority_queue<U,std::vector<U>,std::greater<U>> q;U sum=0,best=0;std::size_t top=k-1;
    for(std::size_t z=0;z<ix.size();++z){auto j=ix[z],v=side(j);if(q.size()==k-1){auto area=U(a[j].first)*a[j].first+v+sum;if(area>best){best=area;top=z;}}
        q.push(v);sum+=v;if(q.size()>=k){sum-=q.top();q.pop();}}
    SyrupStackSelection out{best,{ix[top]}};ix.resize(top);std::sort(ix.begin(),ix.end(),[&](auto i,auto j){return side(i)>side(j);});
    for(std::size_t j=0;j<k-1;++j)out.items.push_back(ix[j]);
    return out;
}
} // namespace eez::daily
