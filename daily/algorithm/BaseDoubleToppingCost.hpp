#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BaseDoubleToppingCost.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/BaseDoubleToppingCost.hpp.html
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <numeric>
#include <optional>
#include <set>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct DessertSelection{std::uint64_t cost;std::size_t base;std::vector<std::uint8_t> copies;};
inline std::optional<DessertSelection> base_double_topping_cost(std::span<const std::uint32_t> bases,std::span<const std::uint32_t> extras,std::uint64_t target){
    using U=std::uint64_t;if(extras.size()>22)throw std::length_error("at most 22 toppings");if(bases.empty())return std::nullopt;
    auto enumerate=[&](std::size_t l,std::size_t h){std::vector<std::pair<U,std::uint32_t>> s{{0,0}};std::uint32_t stride=1;for(auto i=l;i<h;++i){auto n=s.size();s.reserve(n*3);for(std::size_t j=0;j<n;++j){auto [v,c]=s[j];s.emplace_back(v+extras[i],c+stride);s.emplace_back(v+2*U(extras[i]),c+2*stride);}stride*=3;}return s;};
    auto mid=extras.size()/2;auto left=enumerate(0,mid),right=enumerate(mid,extras.size());std::sort(right.begin(),right.end());std::uint32_t lc=0,rc=0;DessertSelection out{bases[0],0,std::vector<std::uint8_t>(extras.size())};
    auto diff=[&](U x){return x<=target?target-x:x-target;};for(std::size_t i=0;i<bases.size();++i)for(auto [ls,lcode]:left){U fixed=ls+bases[i],goal=target>fixed?target-fixed:0;
        auto it=std::lower_bound(right.begin(),right.end(),std::pair<U,std::uint32_t>{goal,0});auto try_it=[&](auto q){U sum=fixed+q->first;if(diff(sum)<diff(out.cost)||(diff(sum)==diff(out.cost)&&sum<out.cost)){out.cost=sum;out.base=i;lc=lcode;rc=q->second;}};
        if(it!=right.end())try_it(it);
        if(it!=right.begin())try_it(--it);}
    for(std::size_t i=0;i<extras.size();++i){auto&code=i<mid?lc:rc;out.copies[i]=std::uint8_t(code%3);code/=3;}return out;
}
} // namespace eez::daily
